# Build Windows x64

Requirements: Visual Studio C++ Build Tools, Windows SDK, CMake 3.22+, Ninja, Python 3, JUCE **8.0.12** source, and the extracted official Microsoft.Web.WebView2 NuGet SDK **1.0.4370.26**. Use an x64 Visual Studio developer shell.

```powershell
# From repository root. Replace the two dependency paths.
python native/tools/make_ui.py
cmake -S native -B build/native -G Ninja -DCMAKE_BUILD_TYPE=Release -DMACHINE_DNA_JUCE_PATH=C:/deps/JUCE -DWEBVIEW2_ROOT=C:/deps/webview2
cmake --build build/native --parallel 4
ctest --test-dir build/native --output-on-failure
& build/native/MachineDNAProbe_artefacts/Release/MachineDNAProbe.exe 'build/native/MachineDNA_artefacts/Release/VST3/dvd.machine.vst3'
```

The output is the complete `build/native/MachineDNA_artefacts/Release/VST3/dvd.machine.vst3` directory. The other bundle is Single_artefacts/Release/VST3/dvd.sampler.vst3. Run node native/tools/check_hardware.cjs build/native single and repeat with group. See SAMPLER.md for the current controls. Set `MACHINE_DNA_TESTS=OFF` to omit the check executables.

`UI/index.html, UI/sampler.html, UI/machine.html` is embedded in the binary. Its source is generated from `prototypes/full-device/index.html`; make changes in the generator/prototype, regenerate, then rebuild. `Source/Engine.h` contains voice/DNA/DSP logic, `Plugin.cpp` host parameters/state/sequencing and `Editor.cpp` the native WebView2 bridge. Parameter IDs must remain stable for saved sessions.

## Build provenance

This binary used MSVC 19.50.35730.0, Release x64, JUCE 8.0.12 at commit `6dd608c9716454de47f88052479b9843de174d7f` (clean checkout), the VST3 SDK bundled in JUCE, and WebView2 SDK 1.0.4370.26 with its static x64 loader. The editor test used WebView2 Runtime 158.0.4370.61. Dependency paths and SDKs are not committed.

The separate probe's optional `--ui` argument opens its editor offscreen for 15 seconds and verifies a browser change of Pad 1 depth to 0.73. The automated test in `tools/check_hardware.cjs` requires Node.js and drives the real WebView2 editor via a temporary loopback debugging port; it is not part of the shipped plugin.

0.4 checks also cover conservative filename classification, a complete matched/random fixture kit, distinct file selection, imported-kit state restore, cancellation, audio rendering during background loading, fixed-velocity variation and deterministic seed reset. Optional arguments to `MachineDNACheck.exe`: repeat `--audit C:/path/to/library` for read-only naming/decoding checks; `--audio-dir C:/output` writes three 13-second original-kit MIDI renders for listening. Those examples use fixed velocity 100, no mutations or master color, and three successive blocks of kick, snare and closed hats: DNA off, default DNA, Living Kit settings.

## Build macOS (Universal: Apple Silicon + Intel, macOS 11+)

Requirements: Xcode Command Line Tools, CMake 3.22+, Ninja, Python 3 and JUCE 8.0.12. WebView2 is not used; the editor runs in the system WKWebView.

```sh
cmake -S native -B build/mac -G Ninja -DCMAKE_BUILD_TYPE=Release -DMACHINE_DNA_JUCE_PATH=/path/to/JUCE
cmake --build build/mac --target Single_VST3 SamplerCheck MachineDNAProbe
build/mac/SamplerCheck
```

`.github/workflows/build.yml` builds Windows and macOS on GitHub for every pull request and uploads both ZIPs. The bundle is ad-hoc signed, not notarized. After copying it to `/Library/Audio/Plug-Ins/VST3`, run `xattr -cr` and `codesign --force --deep --sign -` on it.
