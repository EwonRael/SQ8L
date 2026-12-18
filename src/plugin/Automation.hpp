#pragma once

#include <algorithm>
#include <cstdint>

namespace sq8l {

enum class AutomationGroup : uint32_t { Filter, Amplifier, Oscillators, Envelopes, Lfos, Voice };

struct AutomationParameter {
    int field;
    const char* symbol;
    const char* name;
    AutomationGroup group;
    int min;
    int max;
    // Release time shares a byte with the alternate release mode.
    int mask = 0;

    int value(int raw) const { return std::clamp(mask ? raw & mask : raw, min, max); }
    int store(int raw, int value) const { return mask ? (raw & ~mask) | value : value; }
};

// Array position is the host parameter ID. Keep existing entries in place
// and append new ones, even when they belong to an earlier section.
inline constexpr AutomationParameter kAutomation[] = {
    {237, "filter_cutoff", "Filter Cutoff", AutomationGroup::Filter, 0, 127},
    {238, "filter_resonance", "Filter Resonance", AutomationGroup::Filter, 0, 31},
    {239, "filter_keytrack", "Filter Key Tracking", AutomationGroup::Filter, -63, 63},
    {242, "filter_mod_1", "Filter Mod 1 Depth", AutomationGroup::Filter, -127, 127},
    {244, "filter_mod_2", "Filter Mod 2 Depth", AutomationGroup::Filter, -127, 127},
    {273, "amp_level", "Amp Level (DCA 4)", AutomationGroup::Amplifier, 0, 63},
    {274, "amp_pan", "Amp Pan", AutomationGroup::Amplifier, -63, 63},
    {279, "amp_saturation", "Amp Saturation", AutomationGroup::Amplifier, -1, 15},
    {276, "amp_mod", "Amp Mod Depth", AutomationGroup::Amplifier, -63, 63},
    {278, "pan_mod", "Pan Mod Depth", AutomationGroup::Amplifier, -127, 127},
    {11, "osc1_level", "Osc 1 Level", AutomationGroup::Oscillators, 0, 63},
    {12, "osc1_on", "Osc 1 Output", AutomationGroup::Oscillators, 0, 1},
    {0, "osc1_octave", "Osc 1 Octave", AutomationGroup::Oscillators, -3, 5},
    {1, "osc1_semitone", "Osc 1 Semitone", AutomationGroup::Oscillators, -12, 12},
    {2, "osc1_fine", "Osc 1 Fine Tune", AutomationGroup::Oscillators, -31, 31},
    {5, "osc1_pitch_mod_1", "Osc 1 Pitch Mod 1", AutomationGroup::Oscillators, -63, 63},
    {7, "osc1_pitch_mod_2", "Osc 1 Pitch Mod 2", AutomationGroup::Oscillators, -63, 63},
    {14, "osc1_amp_mod_1", "Osc 1 Amp Mod 1", AutomationGroup::Oscillators, -63, 63},
    {16, "osc1_amp_mod_2", "Osc 1 Amp Mod 2", AutomationGroup::Oscillators, -63, 63},
    {30, "osc2_level", "Osc 2 Level", AutomationGroup::Oscillators, 0, 63},
    {31, "osc2_on", "Osc 2 Output", AutomationGroup::Oscillators, 0, 1},
    {19, "osc2_octave", "Osc 2 Octave", AutomationGroup::Oscillators, -3, 5},
    {20, "osc2_semitone", "Osc 2 Semitone", AutomationGroup::Oscillators, -12, 12},
    {21, "osc2_fine", "Osc 2 Fine Tune", AutomationGroup::Oscillators, -31, 31},
    {24, "osc2_pitch_mod_1", "Osc 2 Pitch Mod 1", AutomationGroup::Oscillators, -63, 63},
    {26, "osc2_pitch_mod_2", "Osc 2 Pitch Mod 2", AutomationGroup::Oscillators, -63, 63},
    {33, "osc2_amp_mod_1", "Osc 2 Amp Mod 1", AutomationGroup::Oscillators, -63, 63},
    {35, "osc2_amp_mod_2", "Osc 2 Amp Mod 2", AutomationGroup::Oscillators, -63, 63},
    {49, "osc3_level", "Osc 3 Level", AutomationGroup::Oscillators, 0, 63},
    {50, "osc3_on", "Osc 3 Output", AutomationGroup::Oscillators, 0, 1},
    {38, "osc3_octave", "Osc 3 Octave", AutomationGroup::Oscillators, -3, 5},
    {39, "osc3_semitone", "Osc 3 Semitone", AutomationGroup::Oscillators, -12, 12},
    {40, "osc3_fine", "Osc 3 Fine Tune", AutomationGroup::Oscillators, -31, 31},
    {43, "osc3_pitch_mod_1", "Osc 3 Pitch Mod 1", AutomationGroup::Oscillators, -63, 63},
    {45, "osc3_pitch_mod_2", "Osc 3 Pitch Mod 2", AutomationGroup::Oscillators, -63, 63},
    {52, "osc3_amp_mod_1", "Osc 3 Amp Mod 1", AutomationGroup::Oscillators, -63, 63},
    {54, "osc3_amp_mod_2", "Osc 3 Amp Mod 2", AutomationGroup::Oscillators, -63, 63},
    {64, "env1_attack", "Env 1 Attack", AutomationGroup::Envelopes, 0, 63},
    {65, "env1_decay", "Env 1 Decay", AutomationGroup::Envelopes, 0, 63},
    {66, "env1_decay_2", "Env 1 Second Decay", AutomationGroup::Envelopes, 0, 63},
    {60, "env1_sustain", "Env 1 Sustain", AutomationGroup::Envelopes, -63, 63},
    {67, "env1_release", "Env 1 Release", AutomationGroup::Envelopes, 0, 63, 0x3f},
    {58, "env1_peak", "Env 1 Attack Level", AutomationGroup::Envelopes, -63, 63},
    {59, "env1_decay_level", "Env 1 Decay Level", AutomationGroup::Envelopes, -63, 63},
    {83, "env2_attack", "Env 2 Attack", AutomationGroup::Envelopes, 0, 63},
    {84, "env2_decay", "Env 2 Decay", AutomationGroup::Envelopes, 0, 63},
    {85, "env2_decay_2", "Env 2 Second Decay", AutomationGroup::Envelopes, 0, 63},
    {79, "env2_sustain", "Env 2 Sustain", AutomationGroup::Envelopes, -63, 63},
    {86, "env2_release", "Env 2 Release", AutomationGroup::Envelopes, 0, 63, 0x3f},
    {77, "env2_peak", "Env 2 Attack Level", AutomationGroup::Envelopes, -63, 63},
    {78, "env2_decay_level", "Env 2 Decay Level", AutomationGroup::Envelopes, -63, 63},
    {102, "env3_attack", "Env 3 Attack", AutomationGroup::Envelopes, 0, 63},
    {103, "env3_decay", "Env 3 Decay", AutomationGroup::Envelopes, 0, 63},
    {104, "env3_decay_2", "Env 3 Second Decay", AutomationGroup::Envelopes, 0, 63},
    {98, "env3_sustain", "Env 3 Sustain", AutomationGroup::Envelopes, -63, 63},
    {105, "env3_release", "Env 3 Release", AutomationGroup::Envelopes, 0, 63, 0x3f},
    {96, "env3_peak", "Env 3 Attack Level", AutomationGroup::Envelopes, -63, 63},
    {97, "env3_decay_level", "Env 3 Decay Level", AutomationGroup::Envelopes, -63, 63},
    {121, "env4_attack", "Env 4 Attack", AutomationGroup::Envelopes, 0, 63},
    {122, "env4_decay", "Env 4 Decay", AutomationGroup::Envelopes, 0, 63},
    {123, "env4_decay_2", "Env 4 Second Decay", AutomationGroup::Envelopes, 0, 63},
    {117, "env4_sustain", "Env 4 Sustain", AutomationGroup::Envelopes, -63, 63},
    {124, "env4_release", "Env 4 Release", AutomationGroup::Envelopes, 0, 63, 0x3f},
    {115, "env4_peak", "Env 4 Attack Level", AutomationGroup::Envelopes, -63, 63},
    {116, "env4_decay_level", "Env 4 Decay Level", AutomationGroup::Envelopes, -63, 63},
    {133, "lfo1_rate", "LFO 1 Rate", AutomationGroup::Lfos, 0, 127},
    {137, "lfo1_start", "LFO 1 Start Level", AutomationGroup::Lfos, 0, 63},
    {141, "lfo1_level", "LFO 1 End Level", AutomationGroup::Lfos, 0, 63},
    {138, "lfo1_delay", "LFO 1 Delay", AutomationGroup::Lfos, 0, 63},
    {143, "lfo1_amp_mod", "LFO 1 Amp Mod Depth", AutomationGroup::Lfos, -63, 63},
    {145, "lfo1_rate_mod", "LFO 1 Rate Mod Depth", AutomationGroup::Lfos, -127, 127},
    {153, "lfo2_rate", "LFO 2 Rate", AutomationGroup::Lfos, 0, 127},
    {157, "lfo2_start", "LFO 2 Start Level", AutomationGroup::Lfos, 0, 63},
    {161, "lfo2_level", "LFO 2 End Level", AutomationGroup::Lfos, 0, 63},
    {158, "lfo2_delay", "LFO 2 Delay", AutomationGroup::Lfos, 0, 63},
    {163, "lfo2_amp_mod", "LFO 2 Amp Mod Depth", AutomationGroup::Lfos, -63, 63},
    {165, "lfo2_rate_mod", "LFO 2 Rate Mod Depth", AutomationGroup::Lfos, -127, 127},
    {173, "lfo3_rate", "LFO 3 Rate", AutomationGroup::Lfos, 0, 127},
    {177, "lfo3_start", "LFO 3 Start Level", AutomationGroup::Lfos, 0, 63},
    {181, "lfo3_level", "LFO 3 End Level", AutomationGroup::Lfos, 0, 63},
    {178, "lfo3_delay", "LFO 3 Delay", AutomationGroup::Lfos, 0, 63},
    {183, "lfo3_amp_mod", "LFO 3 Amp Mod Depth", AutomationGroup::Lfos, -63, 63},
    {185, "lfo3_rate_mod", "LFO 3 Rate Mod Depth", AutomationGroup::Lfos, -127, 127},
    {193, "lfo4_rate", "LFO 4 Rate", AutomationGroup::Lfos, 0, 127},
    {197, "lfo4_start", "LFO 4 Start Level", AutomationGroup::Lfos, 0, 63},
    {201, "lfo4_level", "LFO 4 End Level", AutomationGroup::Lfos, 0, 63},
    {198, "lfo4_delay", "LFO 4 Delay", AutomationGroup::Lfos, 0, 63},
    {203, "lfo4_amp_mod", "LFO 4 Amp Mod Depth", AutomationGroup::Lfos, -63, 63},
    {205, "lfo4_rate_mod", "LFO 4 Rate Mod Depth", AutomationGroup::Lfos, -127, 127},
    {327, "glide_time", "Glide Time", AutomationGroup::Voice, 0, 63},
};

inline constexpr uint32_t kAutomationCount = sizeof(kAutomation) / sizeof(kAutomation[0]);

inline int automationIndex(int field) {
    for (uint32_t i = 0; i < kAutomationCount; ++i)
        if (kAutomation[i].field == field) return static_cast<int>(i);
    return -1;
}

}  // namespace sq8l
