# Development roadmap

## Milestone 0 — Repository foundation
- [x] C++17 project structure
- [x] SDL3 application shell
- [x] miniaudio output prototype
- [ ] Build verification on Windows and macOS
- [ ] Android and iOS native project targets

## Milestone 1 — Audio engine
- [ ] Device ownership, start/stop, hot-plug, and sample-rate negotiation
- [ ] Lock-free command/parameter handoff
- [ ] Audio graph: tracks, buses, gain, pan, mute, solo, metering
- [ ] Audio file playback and disk streaming
- [ ] WAV recording and non-destructive takes
- [ ] Offline bounce/render

## Milestone 2 — Session and timeline
- [ ] Versioned portable project format
- [ ] Tracks, clips, regions, fades, trim, split, and move
- [ ] Tempo map and time signatures
- [ ] Undo/redo command history
- [ ] Autosave and crash recovery

## Milestone 3 — MIDI
- [ ] MIDI event model and piano roll
- [ ] Standard MIDI File import/export
- [ ] MIDI recording, quantization, editing, and controller lanes
- [ ] External MIDI input/output and clock sync
- [ ] Instrument track abstraction

## Milestone 4 — Mixing and plug-ins
- [ ] Mixer and routing matrix
- [ ] Automation lanes
- [ ] Built-in EQ, dynamics, delay, reverb, and modulation
- [ ] Plug-in host adapters by platform and format
- [ ] Presets and plug-in state persistence

## Milestone 5 — Cross-platform delivery
- [ ] Android packaging and low-latency audio validation
- [ ] iOS packaging, audio session configuration, and AUv3 strategy
- [ ] Windows installer and audio backend validation
- [ ] macOS app bundle, CoreAudio, and AU/VST3 strategy
- [ ] Cross-device project compatibility test suite

## Authentication and cloud services
Local projects must remain usable without an account or network. Optional cloud sync/collaboration can be added later as a separate service. Credentials and refresh tokens must never be embedded in the client or stored in project files.
