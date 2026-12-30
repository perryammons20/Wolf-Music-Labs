#pragma once

#include "Instrument.h"
#include <array>
#include <cstdint>

namespace wml {

// First built-in polyphonic subtractive synth voice bank.
// Designed as a starting point for the instrument rack and piano roll.
class BasicSynth final : public Instrument {
public:
    const char* name() const noexcept override { return "Wolf Basic Synth"; }

    void prepare(double sampleRate, std::uint32_t maxBlockSize,
                 std::uint32_t outputChannels) override;
    void handleMidi(const MidiNoteEvent& event) noexcept override;
    void process(float* output, std::uint32_t frames,
                 std::uint32_t channels) noexcept override;
    void reset() noexcept override;

    void setMasterGain(float gain) noexcept;
    void setAttack(float seconds) noexcept;
    void setRelease(float seconds) noexcept;

private:
    struct Voice {
        bool active = false;
        bool held = false;
        std::uint8_t note = 0;
        float velocity = 0.0f;
        double phase = 0.0;
        float envelope = 0.0f;
        bool releasing = false;
    };

    static constexpr std::size_t kVoiceCount = 32;
    std::array<Voice, kVoiceCount> voices_{};
    double sampleRate_ = 48000.0;
    float masterGain_ = 0.18f;
    float attackSeconds_ = 0.012f;
    float releaseSeconds_ = 0.18f;
};

} // namespace wml
