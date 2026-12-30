# Wolf Music Labs

Wolf Music Labs is an offline-first, cross-platform digital audio workstation (DAW).

**Targets:** Android, iOS, Windows, and macOS.  
**Architecture:** shared C++17 engine with platform-specific packaging and device integration.

This is the first engineering foundation, not a finished Logic Pro replacement. The initial milestone creates a reproducible desktop application shell and a real-time audio output prototype. Recording, editing, MIDI sequencing, mixing, plug-ins, and project interchange will be added in stages.

## Current foundation
- C++17 shared audio engine.
- SDL3 application shell for the window and event loop.
- miniaudio output backend for device playback.
- Offline-first product design: local projects do not require an account or network.
- Portable, versioned project format planned as the next subsystem.

## Desktop build
Requirements: CMake 3.24+, a C++17 compiler, and the platform's native build tools.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

The first configure downloads SDL3 and miniaudio through CMake FetchContent, so the initial build requires internet access. The built application is intended to run offline.

Mobile packaging is a separate milestone: Android Studio/NDK and an Android app target are required for Android; Xcode and an iOS app target are required for iOS. The shared engine is being kept platform-neutral so both platforms can reuse it.

## Layout
- `Source/AudioEngine.*` — real-time audio engine foundation.
- `Source/main.cpp` — initial SDL application shell.
- `Source/BasicSynth.*` — first polyphonic MIDI instrument.
- `Source/PluginProcessor.h` — internal DSP plug-in interface.
- `docs/INSTRUMENTS-AND-PLUGINS.md` — instrument/effect catalog and format strategy.
- `docs/ARCHITECTURE.md` — system boundaries and portability decisions.
- `docs/ROADMAP.md` — staged implementation plan.

## Dependency licensing
SDL3 and miniaudio have separate licenses. Their exact versions and license notices must be reviewed and included in distributed builds. Additional plug-in formats and SDKs may impose further obligations.

## Engineering rules
1. Audio callbacks must not allocate, block, access files, or perform UI work.
2. Projects must be portable and versioned.
3. Core editing and playback must work without an account or network.
4. Platform-specific code stays behind narrow interfaces.
5. Features are added with tests and explicit format/version handling.
