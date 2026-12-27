# REVERB REGUETON Y DEMBOW — RAYSKIP TV

Cross-platform JUCE VST3 starter project for macOS Apple Silicon (including MacBook Air M1) and Windows 64-bit. It is an audio-effect plugin for vocal tracks in FL Studio and Cubase.

## What is implemented in this first functional build

- Four independent artist selectors: EQ, compressor, reverb and delay.
- Each selector has its own artist-inspired parameter bank. Changing one module does not change the other module selections.
- Independent bypass switches for EQ, compressor, reverb and delay.
- Additional limiter and doubler switches, plus output gain.
- Plugin state is saved by the host (FL Studio/Cubase) through JUCE's AudioProcessorValueTreeState.
- VST3 format via JUCE/CMake.

The artist names are creative preset labels. The settings are original starting points inspired by broad vocal-production aesthetics; they are not claims about the artists' private chains or exact studio settings. They will need adjustment to the singer, microphone, recording, beat and tempo.

## Build prerequisites

- CMake 3.22 or newer
- Git
- Xcode Command Line Tools on macOS, or Visual Studio 2022 with C++ desktop tools on Windows
- Internet connection on the first configure/build if `RRD_FETCH_JUCE=ON` (CMake fetches JUCE 8.0.6)

## Build on MacBook Air M1

Open Terminal and run:

```bash
cd /path/to/ReverbReggaetonDembow
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES=arm64
cmake --build build --config Release --target ReverbReggaetonDembow_VST3
```

JUCE's post-build copy option copies the VST3 bundle to the standard user VST3 location when supported. If needed, copy the resulting `.vst3` bundle from `build/ReverbReggaetonDembow_artefacts/Release/VST3/` to:

`~/Library/Audio/Plug-Ins/VST3/`

## Build on Windows 64-bit

Use the x64 Native Tools Command Prompt for Visual Studio 2022:

```powershell
cd path\to\ReverbReggaetonDembow
cmake -S . -B build -A x64
cmake --build build --config Release --target ReverbReggaetonDembow_VST3
```

The VST3 bundle is generated under `build\ReverbReggaetonDembow_artefacts\Release\VST3\`.

## Load in FL Studio / Cubase

1. Install/copy the VST3 bundle into the system VST3 folder.
2. Rescan plugins in FL Studio or Cubase.
3. Insert **Reverb Regueton y Dembow** on a vocal audio track.
4. Select an artist independently in each of the four modules.
5. Save your complete combination as a DAW preset.

## Important engineering notes

This is the first functional DSP prototype, not yet a release-ready commercial plugin. The interface currently exposes the four independent artist selectors and bypasses; deeper parameter editing, tempo-synced delay, oversampled true-peak limiting, preset-file management, automation polish, and QA across DAWs should be added before distribution. Always test at conservative levels and compare bypassed/processed loudness fairly.

## Build helper scripts

- macOS: run `./BUILD_MAC.command` from Terminal (after installing Xcode Command Line Tools, CMake and Git).
- Windows: run `BUILD_WINDOWS.bat` from a Visual Studio 2022 x64 developer environment (after installing CMake and Git).

The source package does not contain a precompiled `.vst3` binary. The binary must be built on the target operating system. This workspace could not download JUCE during validation because outbound network/DNS access to GitHub was unavailable, so compilation has not yet been verified here.
