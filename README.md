# dvd.sampler + dvd.machine

Two VST3 instruments with a shared sound engine.

| Instrument | Windows x64 | macOS 11+ (Apple Silicon and Intel) |
| --- | --- | --- |
| dvd.sampler | [1.6.0](https://github.com/therubyc/dvd.sampler/releases/download/sampler-1.6.0/dvd.sampler-1.6.0-Windows-x64.zip) | [1.6.0](https://github.com/therubyc/dvd.sampler/releases/download/sampler-1.6.0/dvd.sampler-1.6.0-macOS.zip) |
| dvd.machine | [1.4.2](https://github.com/therubyc/dvd.sampler/releases/download/sampler-1.5.1-machine-1.4.2/dvd.machine-1.4.2-Windows-x64.zip) | not available |

**Windows:** close the DAW, back up any previous plugin outside the plugin directory and copy the entire extracted .vst3 folder into `C:\Program Files\Common Files\VST3`. The editor requires Microsoft Edge WebView2 Runtime.

**macOS:** the plugin is ad-hoc signed, not notarized. Close the DAW, unzip the download and run this in the extracted folder:

```sh
D=/Library/Audio/Plug-Ins/VST3
sudo mkdir -p "$D"
sudo rm -rf "$D/dvd.sampler.vst3"
sudo ditto dvd.sampler.vst3 "$D/dvd.sampler.vst3"
sudo xattr -cr "$D/dvd.sampler.vst3"
sudo codesign --force --deep --sign - "$D/dvd.sampler.vst3"
```

Then restart the DAW and rescan if necessary.

## dvd.sampler

Play chromatically from C3 (MIDI 60). LIFE varies every hit on its own: MACHINE is subtle, GROOVE is clearly audible. Use Ctrl for the modulation matrix and click an envelope control to edit playback and gate settings.

![dvd.sampler](native/verification/sampler151/play.png)

[Sampler guide in German](native/SAMPLER15-DE.md)

## dvd.machine

Load a 16-pad kit from a folder, edit individual sounds and use Split 16 for separate stereo outputs.

![dvd.machine](native/verification/strike142/group-initial-play.png)

[Session guide in German](native/SESSION14-DE.md) | [Build and test](native/BUILD.md)

The native directory contains the latest shared development tree. Each release tag holds its exact source. Older packages in dist are historical.

---
# Machine DNA v0.2

Single-Voice Max-for-Live MIDI Effect für Ableton Live 12. Die neuen Voice-Icons und die fünf freigegebenen Display-Motive sind in einer bedienbaren Geräteoberfläche enthalten.

![Editor](design/ui-editor.png)

[Installationspaket herunterladen](dist/Machine-DNA-v0.2.zip)

## Installation

1. ZIP unter `dist/` vollständig entpacken. Die `.amxd`, alle vier `.js`-Dateien und `ui.html` müssen zusammen im Ordner bleiben.
2. `Machine DNA v0.2.amxd` auf eine MIDI-Spur ziehen, vor Simpler oder Drum Sampler.
3. **EDIT** öffnet die große Ansicht. Die kompakte Ansicht passt in Lives feste Gerätehöhe von 169 px. Beide bedienen dieselben Parameter.
4. **ROUTING** im großen Editor öffnet Mapping, Note-/Kanalfilter und Accent-Schwelle. Note 36 ist voreingestellt. Das Voice-Preset ändert die Note nicht automatisch.

Voraussetzung: Live 12 mit Max for Live, empfohlen eingebautes Max 9. Die Oberfläche läuft lokal in Maxs `jweb`, ohne Server, npm-Installation oder Internetzugriff. MIDI-Verarbeitung und Live-API bleiben außerhalb des Browsers. Das Paket ist **unfrozen**; die AMXD allein reicht nicht. Ein-Datei-Freeze ist noch nicht geprüft. Bei einem leeren UI prüfen, ob `ui.html` neben dem Device liegt.

## Regler und Presets

- **Depth:** Stärke der Velocity-/Memory-/Drift-Variation.
- **Memory:** Erholungszeit der Trigger-Memory in ms. Die Ladungsstärke selbst stammt weiterhin aus dem Voice-Preset.
- **Decay:** Anteil des zufälligen Decay-Verhaltens, nicht die absolute Sampledauer. Memory, Drift und Accent können den Decay-Faktor zusätzlich verändern. Der Faktor wirkt nur mit aktivem Mapping.
- **Accent:** Zusätzlicher Akzent ab der eingestellten Eingangsvelocity-Schwelle, unabhängig von Depth.
- **Drift:** Stärke des korrelierten Drifts im Decay-Faktor. Die driftabhängige Velocity-Komponente wird weiterhin über Depth gesteuert.
- **Seed:** 1–16777215. **RESET** startet RNG, Memory und Drift neu; es setzt die Regler nicht zurück.
- **HUMANIZE** aus entspricht Bypass. Der Header-Schalter bedient denselben Bypass-Zustand. Bypass gibt das Mapping-Ziel frei; danach bei Bedarf neu mappen.

Kick, Snare, Closed HH, Open HH, Clap, Tom, Perc. Ein expliziter Preset-Wechsel lädt die zugehörigen Memory-/Decay-/Drift-Startwerte und setzt die Trigger-Historie zurück. Andere Regler bleiben erhalten. FX ist deaktiviert und für später vorgesehen. Kein gemeinsamer HH-Choke, kein Sampler, keine Audio-Färbung.

Die sichtbaren Werte sind nun echte Parameter. Die fünf Grafiken veranschaulichen deren Einstellungen; sie sind keine Audio-Messanzeigen. Live-Parameter speichern Einstellungen mit dem Set und ermöglichen Automation. Der Speichern-Knopf erinnert an diesen Live-Workflow; er erzeugt keine separate Preset-Datei. Mapping-Ziel, RNG-Position und Trigger-Historie werden nicht gespeichert.

## Decay-Mapping

1. Unterstütztes Instrument direkt hinter das Device in derselben Chain setzen.
2. Im Editor **ROUTING → Auto Decay**, alternativ erst einen Amplituden-Decay in Live anklicken und **Use selected Decay** drücken.
3. **Mapping EIN** aktivieren. **Scan / Console** zeigt Namen und interne Wertebereiche in der Max Console. Die Statuszeile zeigt Erfolge und Abbruchgründe.
4. **Unmap**, Mapping AUS oder Bypass geben das Ziel frei. Der Basiswert wird nur wiederhergestellt, wenn der aktuelle Wert noch dem letzten eigenen Schreibwert entspricht und keine Automation aktiv ist. Externe Änderungen werden nicht überschrieben.

Discovery prüft ausschließlich das direkt folgende Instrument; keine Rack-Rekursion. Die manuelle Auswahl kann auch ein unterstütztes Instrument an anderer Stelle adressieren: bewusst das richtige Ziel auswählen.

Akzeptierte Device-Klassen: `OriginalSimpler`, `Simpler`, `DrumCell`, `DrumSampler`. Akzeptierte Namen ohne Beachtung der Großschreibung: `Decay`, `Ve Decay`, `Vol Env Decay`, `Amp Decay`, `Volume Env Decay`. Unbekannte/lokalisierte Namen, mehrere Kandidaten, Makro-/Remote-Sperren, quantisierte, inaktive oder automatisierte Parameter verhindern Mapping. Simpler muss in einem Modus mit wirksamem Amplituden-Decay stehen.

Skalierung: Basiswert + (Decay-Faktor − 1) × 0.15 × (Max − Min), begrenzt auf den internen Parameterbereich. Keine Millisekunden-Abbildung und keine Inversion nichtlinearer Display-Skalierungen.

**Grenze:** Live-API-Schreiben geschieht asynchron hinter `deferlow`. Es kann während oder nach dem Trigger ankommen und ist kein samplegenauer Per-Hit-Lock. JS-MIDI kann Timing-Jitter verursachen. `Date.now()` ist Ankunftszeit, kein Transport-/Sample-Takt; Offline-Rendering ist daher nicht deterministisch garantiert. Keine Aussagen über analoge Authentizität oder vermessene 808-Schaltungen.

## MIDI-Verhalten

Target note −1 = alle Noten, sonst nur die gewählte Note bearbeiten. Andere Noten passieren unverändert. Channel 0 = alle, sonst 1–16. Eine Stimme teilt eine gemeinsame History, auch wenn mehrere Noten/Kanäle bearbeitet werden. Live kann Kanäle vorher zusammenführen.

Note-Offs, Velocity-0-Note-Ons, CC, Pitch Bend, Pressure, Program Change, SysEx und Realtime bleiben semantisch erhalten. Running Status wird expandiert; kein byteidentischer MIDI-Recorder. Es werden keine zusätzlichen oder zeitversetzten Noten erzeugt.

## Entwicklung

- `device/dna-core.js`: Presets und unabhängige Voice-/MIDI-Engine.
- `device/dna-max.js`: Max-MIDI-I/O und Engine-Regler.
- `device/dna-controller.js`: UI → native Live-Parameter → Engine und beide Ansichten. Set-Recall verändert keine Preset-Overrides.
- `device/dna-live-adapter.js`: vorsichtiges Mapping mit Diagnose und Freigabe.
- `device/ui.html`: freigegebene Motive/Voice-Icons, großer Editor und kompakte Darstellung.
- `scripts/build.py`: reproduzierbarer Max-Patch und AMXD-MIDI-Container. Kein installierter Max für diesen Bauschritt nötig.

```
python scripts/build.py
node tests/legacy.cjs
node tests/controller.cjs
python tests/ui.py
python scripts/package.py
```

UI-Tests benötigen ein bereits installiertes Chromium. Bei Bedarf `MACHINE_DNA_BROWSER` auf dessen ausführbare Datei setzen. Keine zusätzliche Testinstallation nötig.

## Verifikation

- 16 bestehende Engine-/MIDI-/Mapping-/Container-Tests bestanden.
- 9 neue Tests für Controller, Override-Wirkung, Recall-Verhalten und verschachtelte Patch-Verbindungen bestanden.
- Browser-Prüfungen für beide Ansichten: Steuerung, Rückkanal ohne Feedback, Preset, Reset, Bypass, Seed und Layout bestanden. Sie verwenden einen MaxBridge-Testadapter.
- **In installiertem Max geprüft:** echte jweb/MaxBridge-Rundreise in beiden Ansichten (1030×169 und 1060×520). Native Parameter meldeten Preset 2, Depth 0.73, Memory 720 ms und Seed 12345; beide Browser-Ansichten zeigten Closed HH / 73 %. Siehe `design/MAX-HOST-CHECK.json`. Separater Testpatch, keine Test-MIDI-Noten gesendet.
- **Noch offen:** Hörtest in Live, reales Simpler-/Drum-Sampler-Mapping, Live-Set speichern/neu öffnen, Automation unter Last und Offline-Render. Die vorhandene Ableton-Steuerverbindung war nicht erreichbar. Max-Laden/Parameter-Rundreise beweisen diese Punkte nicht.

Stand: 29. November 2026. Entwicklungsfassung v0.2, weiterhin Single Voice. Kein VST3-Wechsel.

Technische Referenzen: [jweb-Kommunikation](https://docs.cycling74.com/userguide/web_browser/), [DeviceParameter](https://docs.cycling74.com/apiref/lom/deviceparameter/), [DrumCellDevice](https://docs.cycling74.com/apiref/lom/drumcelldevice/).
