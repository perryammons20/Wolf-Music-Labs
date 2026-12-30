# Instruments and plug-ins

## Product requirement

Wolf Music Labs is intended to ship with usable built-in instruments and effects, plus an extensible plug-in system. The instrument and effect set is a core product requirement, not an optional cloud feature.

## Implemented foundation in this starter

- `Instrument` is the host-facing real-time instrument contract.
- `BasicSynth` is a 32-voice polyphonic MIDI synthesizer with note-on/note-off handling, velocity, attack, release, and master gain.
- `PluginProcessor` is an internal DSP processor contract for effects and instruments.

These are initial building blocks, not a complete instrument library or external plug-in host.

## Planned built-in instrument collection

1. Polyphonic subtractive synthesizer with oscillator shapes, filter, envelopes, LFOs, and modulation matrix.
2. Drum machine and step sequencer with sample slots and pattern chaining.
3. Sampler with multisample zones, velocity layers, looping, pitch, and envelopes.
4. Electric piano and tonewheel organ models.
5. Bass, lead, pad, keys, and pluck synthesizer presets.
6. GM-compatible sound bank / soundfont playback, subject to sound-library licensing.
7. Drum and percussion kits, with user-importable samples.

## Planned built-in effects

- EQ and filters
- Compressor, limiter, gate, and expander
- Reverb and delay
- Chorus, flanger, phaser, and tremolo
- Saturation, distortion, amp and cabinet simulation
- Stereo width, utility gain, pan, and metering
- Pitch correction / pitch shifting as a later DSP milestone

## External plug-in formats

The internal processor interface is deliberately separate from third-party plug-in APIs. Native format adapters must be developed and validated independently:

- **Windows:** VST3; optional CLAP support.
- **macOS:** Audio Units (AU) and VST3; optional CLAP support.
- **iOS:** Audio Unit v3 hosting subject to Apple's app and extension constraints.
- **Android:** a dedicated native plug-in API/SDK strategy; desktop VST3/AU binaries cannot simply be loaded on Android.

Third-party plug-ins are not guaranteed to be available on every platform. The session must preserve plug-in identity and saved state, and show a missing/bypassed plug-in placeholder when a project is opened on a platform that lacks that plug-in.

## Important constraints

- Plug-in SDK terms and distribution rights must be reviewed before shipping.
- User-installed plug-ins must be sandboxed or isolated where practical; a plug-in crash must not corrupt the project file.
- Plug-in scanning and loading happen off the audio thread.
- Audio processing must avoid allocation, locks, and blocking I/O.
- Presets and user samples must be stored locally and work offline.
