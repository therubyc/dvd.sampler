# Machine DNA 0.4.0 — Windows VST3 development build

Native 16-pad drum instrument with the approved Machine DNA editor. Audio, MIDI, sequencing, DNA and mutations run in C++; the embedded WebView2 editor controls native host parameters. No browser audio engine, local server or Max installation is required.

0.4 keeps the Machine DNA knobs, layout and five display drawings, with a predominantly blue chassis inspired by [dvd.design](https://github.com/therubyc/dvd.design), red selection and small voice-colour stripes. The adaptation and reference links are in `design/dvd-modern/` in the repository; this is a new modern adaptation, not a pre-existing modern prompt recovered from that repo.

## Install in Ableton Live

1. Extract `Machine-DNA-v0.4.0-Windows-x64.zip`.
2. Copy the **whole folder** `Machine DNA.vst3` into `C:\Program Files\Common Files\VST3` (Windows may request administrator permission). Do not extract just the inner file with the same extension.
3. In Live, enable VST3 system folders and rescan plug-ins. Load **Machine DNA** as an instrument on a MIDI track.
4. Send MIDI notes **36–51** on any channel, or use the pad buttons. These are one-shot voices; note-offs do not shorten them. Internal PLAY runs the 16-step sequencer. HOST SYNC follows the host transport and tempo.

Windows x64 only. The editor requires Microsoft Edge WebView2 Runtime, normally installed with Windows/Edge: https://developer.microsoft.com/microsoft-edge/webview2/ . Audio processing does not depend on an open editor. The WebView2 loader is statically linked; no sidecar HTML or loader DLL is needed.

## Included

- 16 pads, two variations of an original procedural eight-voice kit, sample import and closed/open hat choke.
- Independent trigger memory, correlated drift, velocity/accent variation, seed/reset and per-pad DNA/mutation switches.
- Ten mutation recipes, two serial slots with character and intensity controls.
- Sample start, pitch, length and level; master filter, drive, coloration and output.
- 572 native parameters for host automation, including steps. Host projects/presets retain parameters and imported samples. The VST3 wrapper additionally exposes MIDI-controller and bypass parameters.

RESET restarts DNA history/random generation; it does not restore all parameter defaults. A saved project restores parameter/sample state, not the exact position in the running random/voice histories.

## Folder to kit

Choose **Match voices** or **Random**, then **FOLDER…**. Selecting a folder immediately fills the pads recursively. **FILL 16** draws another selection from that folder; it replaces successfully matched pads. The two banks retain their BD/SD/CH/OH/CP/TOM/PERC/FX roles. Match mode uses explicit names like BD, Kick, SD, Snare, CHH, OHH, Clap, Tom, Rim, Perc, Crash and Ride; generic numbered files can inherit a category from their nearest named parent folder. Unspecified HH/Hat goes to CH only. FX also accepts cymbals.

Random mode chooses distinct file paths from all supported audio files in the chosen folder, including unnamed/tonal material. Both modes skip known Loop/Loops/Groove/Beat/Break names. This is name matching, not audio classification: a loop without such a name can still be selected, and ambiguous sounds may need manual loading. Different files containing identical audio are not deduplicated. A missing category leaves existing pads intact and is reported in the status line. Two samples per category are needed to fill both banks in Match mode.

Scanning/decoding runs in a background worker; **STOP** cancels remaining work and retains pads already loaded. Searches stop at 200,000 visited files or 50,000 candidates and report the limit. Prefer a specific drum-machine or one-shot subfolder for a coherent kit. The current Seed controls the selection; repeated fills advance a session-local selection counter. The folder location and last mode are stored in the host state; the generated samples are embedded, so playback does not depend on that folder remaining available. Selection-counter position is not saved. Source sample files are read only.

Names and actual decoding were tested against the user's Samples From Mars, Samplemarket and Vintage Drum Machines folders; each produced 16 loaded pads. No third-party samples are included in this repository or release.

## More life from MIDI

DNA now varies continuous internal gain rather than rounding its result back to integer MIDI velocity. Decay variation has a wider, useful range, and drift follows elapsed time. All of these run on the same native trigger path for external MIDI, pad clicks and the sequencer.

**Analog** adds bounded per-hit tuning, attack and tone changes plus gentle voice saturation. It works with per-pad DNA and Depth; 0% removes that additional processing. It adds no background hiss or timing jitter. This is a designed behaviour, not a component-level circuit model.

For an obvious comparison, play repeated notes at velocity 100 and click **LIVING KIT**: all pads get DNA on, Depth 42%, Decay 35%, Drift 25%, Analog 55%. It changes those controls on all pads; samples, patterns and mutation slots remain as set. To compare, toggle the selected pad's DNA checkbox. Old projects retain their parameter values, but the updated DNA algorithm changes their sound. Save a separate project version if the old sound is needed; the 0.3.0 ZIP remains available.

## Development limitations

This is a playable development build, not a finished production instrument. Imported files are limited to 20 MB and the first ten seconds, downmixed to mono and linearly resampled to 44.1 kHz. Embedded sample state uses 16-bit WAV. Output is dual mono stereo; there are no individual pad outputs, sample streaming or macOS build. Mutation and coloration algorithms are original approximations, not hardware emulations. The five display graphics illustrate controls; they are not signal analyzers. The earlier M4L Live-API mapping adapter is unnecessary in this instrument and is not included.

Verified: native processor checks, loading the actual VST3 in a separate native test host, MIDI-to-audio rendering, parameter/sample state restoration, sequencing without the editor, and real WebView2-to-host parameter changes. See `verification/`. Not yet verified: a complete Ableton Live session, musical listening approval, long-session stress, broad host compatibility or formal Steinberg validator certification.

Source and build instructions: https://github.com/therubyc/machineDNA/tree/native/vst3/native . This private development package includes third-party notices under `licenses/`; JUCE's open-source/commercial licensing terms remain applicable to redistribution. No new license is granted here for the existing Machine DNA project.
