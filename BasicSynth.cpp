#include "BasicSynth.h"

#include <algorithm>
#include <cmath>

namespace wml {
namespace {
constexpr double kTwoPi = 6.28318530717958647692;

double midiFrequency(std::uint8_t note) noexcept {
    return 440.0 * std::pow(2.0, (static_cast<int>(note) - 69) / 12.0);
}
}

void BasicSynth::prepare(double sampleRate, std::uint32_t,
                         std::uint32_t) {
    sampleRate_ = sampleRate > 1000.0 ? sampleRate : 48000.0;
    reset();
}

void BasicSynth::handleMidi(const MidiNoteEvent& event) noexcept {
    if (event.type == MidiNoteEvent::Type::AllNotesOff) {
        for (auto& voice : voices_) {
            if (voice.active) {
                voice.held = false;
                voice.releasing = true;
            }
        }
        return;
    }

    if (event.type == MidiNoteEvent::Type::NoteOn && event.velocity > 0) {
        Voice* target = nullptr;
        for (auto& voice : voices_) {
            if (!voice.active) {
                target = &voice;
                break;
            }
        }
        if (target == nullptr) {
            // Simple voice stealing: reuse the quietest envelope.
            target = &*std::min_element(
                voices_.begin(), voices_.end(),
                [](const Voice& a, const Voice& b) {
                    return a.envelope < b.envelope;
                });
        }

        target->active = true;
        target->held = true;
        target->note = event.note;
        target->velocity = static_cast<float>(event.velocity) / 127.0f;
        target->phase = 0.0;
        target->envelope = 0.0f;
        target->releasing = false;
        return;
    }

    // MIDI Note On with velocity zero is equivalent to Note Off.
    if (event.type == MidiNoteEvent::Type::NoteOff ||
        (event.type == MidiNoteEvent::Type::NoteOn && event.velocity == 0)) {
        for (auto& voice : voices_) {
            if (voice.active && voice.note == event.note) {
                voice.held = false;
                voice.releasing = true;
            }
        }
    }
}

void BasicSynth::process(float* output, std::uint32_t frames,
                         std::uint32_t channels) noexcept {
    if (output == nullptr || channels == 0) return;

    for (std::uint32_t frame = 0; frame < frames; ++frame) {
        float mixed = 0.0f;

        for (auto& voice : voices_) {
            if (!voice.active) continue;

            const float attackStep = 1.0f /
                std::max(1.0f, attackSeconds_ * static_cast<float>(sampleRate_));
            const float releaseStep = 1.0f /
                std::max(1.0f, releaseSeconds_ * static_cast<float>(sampleRate_));

            if (voice.releasing) {
                voice.envelope = std::max(0.0f, voice.envelope - releaseStep);
                if (voice.envelope <= 0.00001f) {
                    voice.active = false;
                    continue;
                }
            } else {
                voice.envelope = std::min(1.0f, voice.envelope + attackStep);
            }

            const double hz = midiFrequency(voice.note);
            const double increment = kTwoPi * hz / sampleRate_;
            voice.phase += increment;
            if (voice.phase >= kTwoPi) voice.phase -= kTwoPi;

            // Fundamental plus a quiet second harmonic for a useful starter tone.
            const float wave = static_cast<float>(
                std::sin(voice.phase) + 0.18 * std::sin(voice.phase * 2.0));
            mixed += wave * voice.envelope * voice.velocity;
        }

        const float sample = mixed * masterGain_ * 0.12f;
        for (std::uint32_t channel = 0; channel < channels; ++channel) {
            output[static_cast<std::size_t>(frame) * channels + channel] = sample;
        }
    }
}

void BasicSynth::reset() noexcept {
    for (auto& voice : voices_) voice = Voice{};
}

void BasicSynth::setMasterGain(float gain) noexcept {
    masterGain_ = std::clamp(gain, 0.0f, 1.0f);
}

void BasicSynth::setAttack(float seconds) noexcept {
    attackSeconds_ = std::clamp(seconds, 0.001f, 5.0f);
}

void BasicSynth::setRelease(float seconds) noexcept {
    releaseSeconds_ = std::clamp(seconds, 0.005f, 10.0f);
}

} // namespace wml
