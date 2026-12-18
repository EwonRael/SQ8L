#include "ScalaTuning.h"

#include <cmath>
#include <stdexcept>
#include <utility>

#include "Tunings.h"

namespace sq8l {

void ScalaTuning::load(std::string scl, std::string kbm) {
    if (scl.empty() && kbm.empty()) {
        *this = {};
        return;
    }

    const auto parsedScale = scl.empty() ? Tunings::evenTemperament12NoteScale()
                                         : Tunings::parseSCLData(scl);
    const auto parsedMapping = kbm.empty() ? Tunings::KeyboardMapping()
                                           : Tunings::parseKBMData(kbm);
    if (parsedMapping.firstMidi < 0 || parsedMapping.lastMidi > 127 ||
        parsedMapping.firstMidi > parsedMapping.lastMidi || parsedMapping.middleNote < 0 ||
        parsedMapping.middleNote > 127 || parsedMapping.tuningConstantNote < 0 ||
        parsedMapping.tuningConstantNote > 127)
        throw std::runtime_error("Keyboard mapping contains an invalid MIDI note or range.");

    // Bound the expansion performed by the tuning library for out-of-period degrees.
    for (int degree : parsedMapping.keys) {
        if (degree > 16384)
            throw std::runtime_error("Keyboard mapping contains a scale degree above 16384.");
    }

    const Tunings::Tuning tuning(parsedScale, parsedMapping);
    Tuning next;
    next.enabled = true;
    next.connected = true;
    for (int key = 0; key < 128; ++key) {
        next.ratio[key] = 1.0;
        if (key < parsedMapping.firstMidi || key > parsedMapping.lastMidi) continue;
        if (!tuning.isMidiNoteMapped(key)) {
            next.filtered[key >> 5] |= 1u << (key & 31);
            continue;
        }

        const double equalHz = 440.0 * std::exp2((key - 69) / 12.0);
        const double ratio = tuning.frequencyForMidiNote(key) / equalHz;
        if (!std::isfinite(ratio) || ratio <= 0.0)
            throw std::runtime_error("Tuning contains an invalid frequency.");
        next.ratio[key] = ratio;
    }

    std::string label = scl.empty() ? "Keyboard mapping" : parsedScale.description;
    if (label.empty()) label = "Scala tuning";
    *this = {next, std::move(scl), std::move(kbm), std::move(label), {}, {}};
}

}  // namespace sq8l
