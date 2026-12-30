#pragma once

#include <cstdint>

namespace wml {

// MIDI note messages use the standard 0..127 range.
struct MidiNoteEvent {
    enum class Type : std::uint8_t { NoteOn, NoteOff, AllNotesOff };
    Type type = Type::NoteOn;
    std::uint8_t note = 60;
    std::uint8_t velocity = 100;
};

// Stable host-facing contract for built-in instruments and future plug-ins.
// Audio processing must be real-time safe: no allocation, locks, file I/O,
// logging, or UI calls from process().
class Instrument {
public:
    virtual ~Instrument() = default;
    virtual const char* name() const noexcept = 0;
    virtual void prepare(double sampleRate, std::uint32_t maxBlockSize,
                         std::uint32_t outputChannels) = 0;
    virtual void handleMidi(const MidiNoteEvent& event) noexcept = 0;
    virtual void process(float* output, std::uint32_t frames,
                         std::uint32_t channels) noexcept = 0;
    virtual void reset() noexcept = 0;
};

} // namespace wml
