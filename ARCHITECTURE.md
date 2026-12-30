# Architecture

## Product constraints
- Android, iOS, Windows, and macOS are first-class targets.
- Core editing and playback must work offline.
- Projects must move between platforms without depending on cloud services.
- Audio rendering must be independent of UI frame rate.

## Layers
1. **Application shell:** SDL3 currently supplies the initial window and event loop. Native lifecycle and packaging hooks will be added per operating system.
2. **Audio engine:** portable C++ interfaces and real-time DSP. miniaudio is the initial device-output adapter.
3. **Session model:** versioned platform-neutral data for tracks, clips, regions, automation, tempo, meter, and routing.
4. **MIDI:** event model, transport integration, Standard MIDI File import/export, and platform MIDI I/O adapters.
5. **Media:** local audio assets, waveform cache, recording takes, and project-relative paths.
6. **Plug-ins:** format-specific host adapters; plug-in availability differs by platform and must not be assumed identical.

## Real-time rules
The audio callback may read pre-published parameters and render prepared DSP state. It must not allocate, acquire contended locks, perform file I/O, log, or call UI code. Graph changes will be prepared off the audio thread and swapped at safe boundaries.

## Portability
The session format will be explicitly versioned and use stable IDs, sample-based positions, declared sample rates, and relative media references. Unsupported plug-ins should load as missing/bypassed nodes while preserving saved state.

## Platform strategy
The shared C++ engine is isolated from UI and OS APIs. SDL3 and miniaudio provide the first application/audio prototype. Android and iOS packaging, audio permissions, background behavior, and device latency tuning require native platform projects and real-device validation. Mobile targets are not complete merely because the shared C++ library compiles.
