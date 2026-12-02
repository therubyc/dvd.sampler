# Machine DNA — Full-device prototype

**Question:** Does Sample → DNA → Mutation A/B → Color feel like one playable drum instrument, while retaining the approved Machine DNA UI?

This is a listening and interaction prototype for the M4L direction, not a finished AMXD or VST3. The current M4L MIDI device remains on `main`. Prototype source is captured on `prototype/full-device`.

## Open and play

Open `index.html` in a recent Chrome or Edge. It is one self-contained file: no server, dependency installation or network connection. Press **PLAY** to start the included two-bar kit pattern, or click a pad. No sound starts on page load.

- 16 pads: each has its own sample, DNA state, settings, two mutation slots, mute and 16 steps. Selecting a pad also plays it. Shift-click mutes it.
- **LOAD SAMPLE** replaces the selected pad's sound locally. WAV/MP3 support depends on the browser. Files are limited to 20 MB, decoded to mono, and truncated to the first 10 seconds.
- Source **Tune, Decay, Start, Level** control the actual internal sample voice. Source Decay is the base amplitude-envelope duration. The DNA Decay control adds variation to this duration per hit, without a Live API mapping adapter.
- DNA Depth, Memory, Decay, Accent and Drift use the existing behavior-engine model with independent voice histories. Memory is the recovery time; Accent follows the input velocity threshold. These are musical starting values, not measurements of analogue circuitry.
- Each mutation slot has **Character** and **Intensity**. A feeds B. **MUTATION ON** compares the stack with the original sample. **PER HIT** adds seeded Character variation to active recipes. **DNA ON** is independent.
- Color processes the voice mix after mutations. It provides cascaded low-pass filters, resonance, a waveshaper, a dry/wet blend, output level and a compressor/limiter. Tape-ish / sampler-ish are rough listening approximations, not hardware emulations. Clean filter disables the drive control.
- Sequence: click a step to toggle it, Shift-click for an accent. Patterns of the other pads continue while editing the selected pad. **CLEAR VOICE** clears only its steps; it does not discard the sample.
- **SEED RESET** stops playback and resets all 16 histories/RNGs. New Play begins from step 1. **■** stops playback and all scheduled voices. Space toggles transport when focus is outside form controls. The small labels on pads show their keyboard keys.
- The three optional listening walkthroughs below the device set a memory-roll experiment, a two-recipe stack, or a color comparison. They keep loaded samples, but change the indicated settings/pattern.

All state stays in memory. Reloading returns to the built-in kit and discards imported samples/settings. No storage, upload, MIDI-port access or host connection is implemented.

## Ten recipe sketches

| Recipe | Prototype operation |
| --- | --- |
| Elastic | Periodic sample-position warp; not a true time-stretch engine |
| Microloop | Repeat a short source window |
| Pitch drop | Integrate a decaying playback-speed sweep into sample positions |
| Punch | Transient boost and tail weighting |
| Bit dust | Sample hold plus amplitude quantization |
| Phase FM | Sinusoidal sample-position modulation; not a full FM synthesizer |
| Ring | Multiply sample amplitude by a sine oscillator |
| Reverse | Reverse sample data, then blend |
| Comb | Feed-forward delayed-sample addition; no feedback network |
| Ratchet | Repeat the beginning of the source within its sample length; not tempo-locked retriggering |

Character controls the recipe-specific shape/frequency/length; Intensity blends original and transformed samples. The wet signal from A becomes the source for B, so each slot is a serial dry/wet stage. The generated kit is original procedural test audio, with no external sample assets. Closed hats choke open-hat voices.

## What was observed

`CHECKS.json` records browser checks of all 16 independent voices, the five approved graphics, all ten recipes producing finite and changed sample data, pad/step control, sample import, running transport and clearing its scheduled queue. Layout was checked at 1280, 740, 360 and 320 px.

`demo.wav` is a two-bar **offline render** of the initial pattern, at 126 BPM. It contains actual output from the prototype signal chain. It is not a recording from Ableton. Rendered data was finite, had nonzero signal and remained below full scale. Real-time transport was exercised with browser audio muted during verification; no artistic listening approval is claimed.

Not validated: subjective sound quality, host/DAW timing, MIDI, native Max performance, production-grade resampling, hardware authenticity or a compiled integrated M4L instrument. Long samples with per-hit buffer transformations can be expensive in this browser sketch. Stereo, sample/pattern preset storage, separate outputs and detailed per-step locks are not implemented.

## Capture / verdict

Technical verdict: the complete path is playable in a browser and all displayed processing sections are connected. Whether the musical behavior and workflow feel right still needs user listening and feedback. No prototype decisions have been merged into the production M4L branch.

The approved icon and display design, and the original independent `Voice` behavior model, are reused. Browser audio glue, simple recipe DSP and this UI shell are exploratory code. A native M4L implementation would move voice playback/envelopes and mutation DSP into Max's audio engine rather than use this browser as the final audio instrument.

Audio reference: [MDN Web Audio API](https://developer.mozilla.org/en-US/docs/Web/API/Web_Audio_API/Using_Web_Audio_API).
