# Machine DNA 0.3.0 — Windows VST3 development build

Native 16-pad drum instrument with the approved Machine DNA editor. Audio, MIDI, sequencing, DNA and mutations run in C++; the embedded WebView2 editor controls native host parameters. No browser audio engine, local server or Max installation is required.

## Install in Ableton Live

1. Extract `Machine-DNA-v0.3.0-Windows-x64.zip`.
2. Copy the **whole folder** `Machine DNA.vst3` into `C:\Program Files\Common Files\VST3` (Windows may request administrator permission). Do not extract just the inner file with the same extension.
3. In Live, enable VST3 system folders and rescan plug-ins. Load **Machine DNA** as an instrument on a MIDI track.
4. Send MIDI notes **36–51** on any channel, or use the pad buttons. These are one-shot voices; note-offs do not shorten them. Internal PLAY runs the 16-step sequencer. HOST SYNC follows the host transport and tempo.

Windows x64 only. The editor requires Microsoft Edge WebView2 Runtime, normally installed with Windows/Edge: https://developer.microsoft.com/microsoft-edge/webview2/ . Audio processing does not depend on an open editor. The WebView2 loader is statically linked; no sidecar HTML or loader DLL is needed.

## Included

- 16 pads, two variations of an original procedural eight-voice kit, sample import and closed/open hat choke.
- Independent trigger memory, correlated drift, velocity/accent variation, seed/reset and per-pad DNA/mutation switches.
- Ten mutation recipes, two serial slots with character and intensity controls.
- Sample start, pitch, length and level; master filter, drive, coloration and output.
- 571 native parameters for host automation, including steps. Host projects/presets retain parameters and imported samples. The VST3 wrapper additionally exposes MIDI-controller and bypass parameters.

RESET restarts DNA history/random generation; it does not restore all parameter defaults. A saved project restores parameter/sample state, not the exact position in the running random/voice histories.

## Development limitations

This is a playable development build, not a finished production instrument. Imported files are limited to 20 MB and the first ten seconds, downmixed to mono and linearly resampled to 44.1 kHz. Embedded sample state uses 16-bit WAV. Output is dual mono stereo; there are no individual pad outputs, sample streaming or macOS build. Mutation and coloration algorithms are original approximations, not hardware emulations. The five display graphics illustrate controls; they are not signal analyzers. The earlier M4L Live-API mapping adapter is unnecessary in this instrument and is not included.

Verified: native processor checks, loading the actual VST3 in a separate native test host, MIDI-to-audio rendering, parameter/sample state restoration, sequencing without the editor, and real WebView2-to-host parameter changes. See `verification/`. Not yet verified: a complete Ableton Live session, musical listening approval, long-session stress, broad host compatibility or formal Steinberg validator certification.

Source and build instructions: https://github.com/therubyc/machineDNA/tree/native/vst3/native . This private development package includes third-party notices under `licenses/`; JUCE's open-source/commercial licensing terms remain applicable to redistribution. No new license is granted here for the existing Machine DNA project.
