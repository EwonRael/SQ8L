#include "SQ8LPlugin.hpp"

#include "Automation.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <iterator>
#include <limits>
#include <stdexcept>

#include "DistrhoPluginUtils.hpp"

START_NAMESPACE_DISTRHO

namespace {

String toHex(const std::vector<uint8_t>& bytes) {
    static const char digits[] = "0123456789abcdef";
    std::vector<char> s(bytes.size() * 2 + 1);
    for (size_t i = 0; i < bytes.size(); i++) {
        s[2 * i] = digits[bytes[i] >> 4];
        s[2 * i + 1] = digits[bytes[i] & 15];
    }
    s[bytes.size() * 2] = '\0';
    return String(s.data());
}

std::vector<uint8_t> fromHex(const char* s) {
    std::vector<uint8_t> out;
    const auto nib = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        c = static_cast<char>(c | 0x20);
        return c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
    };
    for (size_t i = 0; s[i] && s[i + 1]; i += 2) {
        const int hi = nib(s[i]), lo = nib(s[i + 1]);
        if (hi < 0 || lo < 0) break;
        out.push_back(static_cast<uint8_t>((hi << 4) | lo));
    }
    return out;
}

// Versioned trailer written only when a VST2 instance has a local tuning.
constexpr uint8_t kScalaTrailer[] = {'S', 'Q', '8', 'L', 'S', 'C', 'L', 1};
// Three empty, NUL-terminated Scala fields, encoded as hex.
constexpr const char* kNoScalaState = "000000";

std::vector<uint8_t> scalaBytes(const sq8l::ScalaTuning& scala) {
    std::vector<uint8_t> bytes;
    for (const std::string* field : {&scala.scaleFile, &scala.mappingFile, &scala.scale}) {
        bytes.insert(bytes.end(), field->begin(), field->end());
        bytes.push_back(0);
    }
    bytes.insert(bytes.end(), scala.mapping.begin(), scala.mapping.end());
    return bytes;
}

sq8l::ScalaTuning readScalaBytes(const std::vector<uint8_t>& bytes) {
    auto first = bytes.begin();
    const auto readField = [&] {
        const auto separator = std::find(first, bytes.end(), 0);
        if (separator == bytes.end())
            throw std::runtime_error("Invalid Scala tuning state.");
        std::string field(first, separator);
        first = separator + 1;
        return field;
    };
    auto scaleFile = readField();
    auto mappingFile = readField();
    auto scale = readField();
    if (std::find(first, bytes.end(), 0) != bytes.end())
        throw std::runtime_error("Invalid Scala tuning state.");

    sq8l::ScalaTuning scala;
    scala.load(std::move(scale), std::string(first, bytes.end()));
    scala.scaleFile = std::move(scaleFile);
    scala.mappingFile = std::move(mappingFile);
    return scala;
}

void copyName(char* out, const std::string& s) {
    std::strncpy(out, s.c_str(), 24);
    out[23] = '\0';
}

}  // namespace

SQ8LPlugin::SQ8LPlugin()
    : Plugin(sq8l::kAutomationCount, sq8l::Synth::kNumPrograms, 2),
      shared_(sq8l::SharedLibrary::acquire()),
      synth_(static_cast<float>(getSampleRate() > 0 ? getSampleRate() : 44100.0), shared_.library, shared_.settings,
             this),
      events_(1024) {
    synth_.setSampleRate(static_cast<float>(getSampleRate()));
    const char* format = getPluginFormatName();
    rawVst2State_ = std::strcmp(format, "VST2") == 0;
    if (rawVst2State_ || std::strcmp(format, "VST3") == 0)
        bbtStyle_ = BbtStyle::Vst;
    else if (std::strcmp(format, "CLAP") == 0 || std::strcmp(format, "AudioUnit") == 0)
        bbtStyle_ = BbtStyle::Quarters;
}

// VST2 and VST3 split a bar of int(num * 4 / denom) quarters into num beats, CLAP and AU count
// quarter notes as the beats, and LV2 passes the host's own bar and beat through. These only
// differ for a meter whose denominator is not 4.
double SQ8LPlugin::songQuarters(const TimePosition& position) const {
    const TimePosition::BarBeatTick& t = position.bbt;
    double q = std::numeric_limits<double>::quiet_NaN();
    if (!position.playing || !t.valid || !(t.ticksPerBeat > 0) || !(t.beatsPerBar > 0) || !(t.beatType > 0))
        return q;
    const double beats = (t.beat - 1) + t.tick / t.ticksPerBeat;
    switch (bbtStyle_) {
    case BbtStyle::Vst: {
        const int perBar = static_cast<int>(t.beatsPerBar) * 4 / static_cast<int>(t.beatType);
        if (perBar > 0) q = (t.bar - 1) * perBar + beats * perBar / t.beatsPerBar;
        break;
    }
    case BbtStyle::Quarters:
        q = (t.bar - 1) * static_cast<double>(t.beatsPerBar) + beats;
        break;
    case BbtStyle::Signature:
        q = ((t.bar - 1) * static_cast<double>(t.beatsPerBar) + beats) * 4.0 / t.beatType;
        break;
    }
    return q;
}

SQ8LPlugin::~SQ8LPlugin() { sq8l::SharedLibrary::release(); }

void SQ8LPlugin::vst2SetProgram(int32_t index) {
    if (index < 0 || index >= sq8l::Synth::kNumPrograms) return;
    std::lock_guard<std::recursive_mutex> lock(mutex_);
    synth_.setProgram(index);
}

int32_t SQ8LPlugin::vst2GetProgram() {
    std::lock_guard<std::recursive_mutex> lock(mutex_);
    return synth_.program();
}

void SQ8LPlugin::vst2SetProgramName(const char* name) {
    std::lock_guard<std::recursive_mutex> lock(mutex_);
    synth_.setProgramName(name);
}

void SQ8LPlugin::vst2GetProgramName(char* out) {
    std::lock_guard<std::recursive_mutex> lock(mutex_);
    copyName(out, synth_.programName());
}

bool SQ8LPlugin::vst2GetProgramNameIndexed(int32_t index, char* out) {
    if (index < 0 || index >= sq8l::Synth::kNumPrograms) return false;
    std::lock_guard<std::recursive_mutex> lock(mutex_);
    copyName(out, synth_.programNameIndexed(index));
    return true;
}

void SQ8LPlugin::initParameter(uint32_t index, Parameter& parameter) {
    const auto& p = sq8l::kAutomation[index];
    static const sq8l::Program init = sq8l::makeInitProgram();
    parameter.name = p.name;
    parameter.symbol = p.symbol;
    parameter.groupId = static_cast<uint32_t>(p.group);
    parameter.hints = kParameterIsAutomatable | kParameterIsInteger;
    if (p.min == 0 && p.max == 1) parameter.hints |= kParameterIsBoolean;
    parameter.ranges = ParameterRanges(p.value(sq8l::getParam(init, p.field)), p.min, p.max);
}

void SQ8LPlugin::initPortGroup(uint32_t groupId, PortGroup& group) {
    static constexpr const char* names[] = {"Filter", "Amplifier", "Oscillators", "Envelopes", "LFOs", "Voice"};
    static constexpr const char* symbols[] = {"filter", "amp", "oscillators", "envelopes", "lfos", "voice"};
    group.name = names[groupId];
    group.symbol = symbols[groupId];
}

float SQ8LPlugin::getParameterValue(uint32_t index) const {
    if (index >= sq8l::kAutomationCount) return 0.f;
    std::lock_guard<std::recursive_mutex> lock(mutex_);
    const auto& p = sq8l::kAutomation[index];
    return p.value(sq8l::getParam(synth_.editBuffer().current(), p.field));
}

void SQ8LPlugin::setParameterValue(uint32_t index, float value) {
    if (index >= sq8l::kAutomationCount || !std::isfinite(value)) return;
    std::lock_guard<std::recursive_mutex> lock(mutex_);
    const auto& p = sq8l::kAutomation[index];
    auto& edit = synth_.editBuffer();
    const int raw = edit.param(p.field);
    const int step = static_cast<int>(std::round(std::clamp(value, float(p.min), float(p.max))));
    const int updated = p.store(raw, step);
    if (updated == raw) return;
    edit.setParamValue(p.field, updated);
    automationRefresh_ = true;
}

void SQ8LPlugin::initProgramName(uint32_t index, String& name) {
    name = synth_.programNameIndexed(static_cast<int32_t>(index)).c_str();
}

void SQ8LPlugin::loadProgram(uint32_t index) {
    std::lock_guard<std::recursive_mutex> lock(mutex_);
    synth_.setProgram(static_cast<int32_t>(index));
}

void SQ8LPlugin::initState(uint32_t index, State& state) {
    if (index == 0) {
        state.key = "editbuffer";
        state.defaultValue = "";
        state.label = "Edit buffer";
        state.hints = kStateIsOnlyForDSP;
    } else if (index == 1) {
        state.key = "scalatuning";
        state.defaultValue = kNoScalaState;
        state.label = "Scala tuning";
        state.hints = kStateIsOnlyForDSP;
    }
}

// VST2 uses a single raw chunk. Other formats carry tuning in a separate state
// key. A VST2 instance without local tuning still writes the original layout.
String SQ8LPlugin::getState(const char* key) const {
    std::lock_guard<std::recursive_mutex> lock(mutex_);
    if (std::strcmp(key, "editbuffer") == 0) {
        auto bytes = const_cast<sq8l::Synth&>(synth_).getChunk();
        if (rawVst2State_ && hasScalaTuning()) {
            const auto tuning = scalaBytes(scala_);
            bytes.insert(bytes.end(), std::begin(kScalaTrailer), std::end(kScalaTrailer));
            bytes.insert(bytes.end(), tuning.begin(), tuning.end());
        }
        return toHex(bytes);
    }
    if (std::strcmp(key, "scalatuning") == 0 && !rawVst2State_)
        return hasScalaTuning() ? toHex(scalaBytes(scala_)) : String(kNoScalaState);
    return String();
}

void SQ8LPlugin::setState(const char* key, const char* value) {
    if (std::strcmp(key, "scalatuning") == 0 && !rawVst2State_) {
        sq8l::ScalaTuning restored;
        if (*value) {
            try {
                restored = readScalaBytes(fromHex(value));
            } catch (const std::exception&) {
                return;
            }
        }
        std::lock_guard<std::recursive_mutex> lock(mutex_);
        scala_ = std::move(restored);
    } else if (std::strcmp(key, "editbuffer") == 0) {
        const auto bytes = fromHex(value);
        if (bytes.empty()) return;

        sq8l::ScalaTuning restored;
        size_t patchSize = bytes.size();
        constexpr size_t trailer = sq8l::EditBuffer::kChunkSize;
        constexpr size_t payload = trailer + sizeof(kScalaTrailer);
        if (rawVst2State_ && bytes.size() > payload &&
            std::equal(std::begin(kScalaTrailer), std::end(kScalaTrailer), bytes.begin() + trailer)) {
            try {
                restored = readScalaBytes({bytes.begin() + payload, bytes.end()});
            } catch (const std::exception&) {
                // Keep the patch usable if its tuning data is malformed.
            }
            patchSize = trailer;
        }

        std::lock_guard<std::recursive_mutex> lock(mutex_);
        // A legacy CLAP preset may omit the Scala state altogether. DPF restores
        // editbuffer before scalatuning in CLAP, so start with no local tuning.
        if (synth_.setChunk(bytes.data(), patchSize) == 0 &&
            (rawVst2State_ || std::strcmp(getPluginFormatName(), "CLAP") == 0))
            scala_ = std::move(restored);
    }
}

const std::string& SQ8LPlugin::tuningName() const {
    static const std::string empty;
    if (synth_.mtsEnabled()) return mts_.scaleName();
    return hasScalaTuning() ? scala_.name : empty;
}

std::string SQ8LPlugin::loadScalaTuning(bool mapping, std::string fileName, std::string data) {
    if (data.empty() || data.find('\0') != std::string::npos)
        return "The tuning file is empty or is not text.";
    try {
        sq8l::ScalaTuning next;
        if (mapping) {
            next.load(scala_.scale, std::move(data));
            next.scaleFile = scala_.scaleFile;
            next.mappingFile = std::move(fileName);
        } else {
            next.load(std::move(data), {});
            next.scaleFile = std::move(fileName);
        }
        scala_ = std::move(next);
        synth_.setMtsEnabled(false);
    } catch (const std::exception& e) {
        return e.what();
    }
    return {};
}

void SQ8LPlugin::sampleRateChanged(double sr) {
    std::lock_guard<std::recursive_mutex> lock(mutex_);
    synth_.setSampleRate(static_cast<float>(sr));
}

void SQ8LPlugin::run(const float**, float** outputs, uint32_t frames, const MidiEvent* midi, uint32_t midiCount) {
    std::lock_guard<std::recursive_mutex> lock(mutex_);
    // (port) MTS-ESP: one snapshot per block, before the events are dispatched, so the MIDI
    // and voice paths never call into the client.
    mts_.refresh(synth_.mtsEnabled(), synth_.mtsCorrectPitch());
    scala_.snapshot.correctNativeOffsets = synth_.mtsCorrectPitch();
    synth_.setTuning(!synth_.mtsEnabled() && hasScalaTuning() ? &scala_.snapshot : &mts_.tuning());
    const TimePosition& position = getTimePosition();
    const double quarters = songQuarters(position);
    synth_.master().setTransport(position.bbt.beatsPerMinute, std::isfinite(quarters), quarters);
    events_.clear();
    for (uint32_t i = 0; i < midiCount; i++) {
        const MidiEvent& m = midi[i];
        if (m.size == 0 || m.size > MidiEvent::kDataSize) continue;
        sq8l::RawMidiEvent e{};
        e.deltaFrames = static_cast<int32_t>(m.frame);
        for (uint32_t j = 0; j < 3 && j < m.size; j++) e.data[j] = m.data[j];
        events_.push_back(e);
    }
    if (!events_.empty()) synth_.processEvents(events_.data(), static_cast<int32_t>(events_.size()));
    synth_.process(outputs[0], outputs[1], static_cast<int32_t>(frames), true);
}

Plugin* createPlugin() { return new SQ8LPlugin(); }

END_NAMESPACE_DISTRHO
