# dvd.sampler 1.6.0 · Windows x64

## Installation

Live schließen. Den bisherigen Ordner dvd.sampler.vst3 außerhalb des Plugin-Ordners sichern. Das ZIP entpacken und den **vollständigen Ordner** dvd.sampler.vst3 nach `C:\Program Files\Common Files\VST3` kopieren. Live neu starten, bei Bedarf VST3 neu scannen. Der Editor benötigt Microsoft Edge WebView2 Runtime. Ältere Projekte zunächst als Kopie öffnen.

## Play

Open öffnet eine Datei, Random wählt aus einem Ordner. Alternativ eine Datei auf das Gerät ziehen. Samples werden intern mono geladen, maximal zehn Sekunden. ▶ triggert die Stimme, ■ stoppt sie. C3 (MIDI 60) spielt die Grundtonhöhe. Norm hebt den Sample-Peak vor der Wandlung auf −1 dBFS an, mit bis zu 30 dB Verstärkung.

1. Tape, Grain oder Slice auswählen. Im Slice-Modus wählt ein Klick auf die Welle den Ausschnitt. Die Tasten 36–51 triggern Slices. Exakte Schnittmarken unter Trigger → Wave Edit.
2. Die Überschrift einer Character-Maschine öffnet die Effektauswahl im Hauptdisplay. Klick auf die kleine Zeichnung aktiviert oder deaktiviert den Slot. Die drei Slots haben jeweils Amount und Mix.
3. Klick auf den Modellnamen öffnet alle neun Wandler im Display. Pfeile wechseln direkt. ON im Sample-Mode-Titel schaltet die Wandlung um. Condition wirkt auf die Alterung der acht gefärbten Modelle. Das Symbol und die Miniaturkurve beschreiben den Typ. Die farbigen Diagramme sind schematisch.
4. Über LP12 den Filtertyp wechseln. Cutoff, Resonanz, Drive und ENV sitzen am Filter. ENV wählt zugleich die VCF-Hüllkurve. DRY und LEGACY umgehen diese Hüllkurve. In GRAIN ersetzen Grain und Overlap die oberen Regler Drift und Hold. AMP und VCF schalten zwischen beiden ADSRs um. Nur Cutoff, Resonanz, ENV, die ADSR-Regler sowie Grain und Overlap blenden im Hauptdisplay ein eigenes Diagramm ein. Alle anderen Regler lassen das Sample-Bild stehen und zeigen ihren Wert in der Titelzeile. RATE, WARP, PITCH, DRIFT, HOLD, VOL und DRIVE verformen die Welle beim Drehen, die gepunktete Kontur bleibt das Original. Jeder Regler zeigt nur seine eigene Wirkung, schematisch. START verschiebt die Marke. Ein Klick auf ein kleines Diagramm vergrößert es. Shift → ENV bestimmt den Filterhub.
5. Shift und Strg halten oder per Klick einrasten. Shift zeigt Grain, Überlappung, Hold, Feinstimmung, Filterhub, Resonanz und Drive. Strg öffnet die Modulationsmatrix. Die Host-Tastaturbelegung kann Modifier abfangen.

## Trigger

Hit, Slice, Key und Loop wählen den Abspielmodus. Classic nutzt den früheren Verlauf, One Shot die eingestellte Hold-Zeit, MIDI Gate startet Release bei Note Off. Das Sample-Ende begrenzt die Stimme. Ping Pong kehrt am Ende der Region um. Fixed nutzt One Shot und setzt die Stimme bei jedem Anschlag neu an. Zum Choke-Test Fixed deaktivieren.

Die vier Velocity-Bereiche über Split 1–3 trennen. Bereich anklicken, Effekt, Stärke, Hold und Level einstellen. Bei aktiven Zonen kann der Hold-Faktor die Länge verändern.

### Choke

Der bisherige Zufallsgenerator für kurze Schläge entfällt im Sampler. Alte Projekte starten mit OFF. Der gespeicherte Choke-Wert wird nur bei SOFT als Velocity-Grenze verwendet. Die Kopfzeile meldet die Regel beim letzten Trigger.

- OFF lässt bis zu 32 Stimmen ausklingen. Danach wird die älteste ersetzt.
- SAME blendet die frühere Stimme derselben Note auf demselben MIDI-Kanal aus. MONO reagiert auf jede neue Note. FADE bestimmt die Ausblendzeit.
- SOFT kürzt nur Anschläge bis einschließlich VEL. SHORT kürzt alle Anschläge. AFTER ist die Wartezeit bis zum Beginn von FADE.
- HAT macht aus einem Sample eine Hi-Hat. Anschläge bis einschließlich VEL sind geschlossen und kurz, darüber offen. Jeder Schlag schneidet den vorigen ab. Im Slice-Modus erscheinen stattdessen 16 Felder. Rot markierte Slices schneiden sich gegenseitig ab, alle anderen klingen aus.
- TIGHT lässt sich mit jeder Regel kombinieren. Je dichter die Schläge, desto kürzer klingt der vorige aus. Ab Achtelabstand passiert nichts, Akkorde bleiben unberührt.
- TURN 2, 4 oder 8 wirkt auf den letzten Offbeat des jeweils letzten Takts. Mit HAT tauschen dort offen und geschlossen, ohne HAT wird der Schlag gekürzt. Der Host muss laufen.
- FIXED übersteuert diese Regeln. LOOP und PING PONG ersetzen ihre vorige Stimme unabhängig von OFF. Bei laufenden Loops beendet MIDI Gate die Stimme nach Loslassen.

### Hüllkurven

Auf PLAY einen ADSR-Regler oder ENV drehen oder die ADSR-Kurve anklicken. HOLD in der oberen Reihe wechselt das Bild nicht. Oben erscheinen Spielmodus, HOLD und Filterhub in Oktaven. Der rote Strich markiert die nominale HOLD-Zeit vor Release. Bei MIDI Gate ist dies die Vorschauzeit. Die Kurve zeigt Grundwerte ohne Variation. CLASSIC umgeht die Amp-ADSR. Anfassen eines Amp-Reglers aktiviert dann ONE SHOT. Nach dem Laden eines Resamples ist zunächst CLASSIC aktiv.

### LIFE

LIFE variiert jeden Schlag ohne weiteres Zutun. Es gibt zwei Modi:

- MACHINE bringt nur minimale Unterschiede in Pegel, Tonhöhe, Klangfarbe und Ausklang, ohne Akzente. Dichte Schläge variieren etwas mehr.
- GROOVE ist deutlich hörbar und ergänzt ein Akzentmuster über zwei Takte und eine langsame Pegeldrift.

Neue Instanzen starten mit MACHINE und 40 %, 0 % schaltet LIFE ab. Regler und Umschalter sitzen unter TRIGGER und hinter dem Knopf oben neben dem Logo. DRIFT auf PLAY verstärkt die langsame Bewegung, MEMORY bestimmt, wie lange dichte Schläge nachwirken.

Dieselbe Songposition klingt immer gleich, auch beim Export. Ohne laufenden Host entfällt in GROOVE das Akzentmuster. Das Timing bleibt unverändert. Projekte aus 1.5 öffnen mit LIFE 0 % und behalten ihre DNA-Einstellung.

### Machine DNA und Circuit

DNA ist die bisherige Variation und in neuen Instanzen aus. Der Knopf oben neben dem Logo öffnet LIFE und die sechs DNA-Regler. ORIGINAL, LIVING und WILD setzen LIFE auf 0 %. ORIGINAL lädt die bisherigen Grundwerte, LIVING und WILD verstärken die Variation. DNA ON im Display schaltet für neue Noten um. Unten stehen die Änderungen des letzten Anschlags vor Circuit. MEMORY bestimmt, wie lange vorherige Schläge nachwirken. ACCENT reagiert ab Velocity 100.

MASTER → CIRCUIT arbeitet separat. HEAT regelt die pegelabhängige Sättigung mit langsamer Erwärmung und Abkühlung. POWER reagiert schneller. FATIGUE und RECOVERY ändern dicht gespielte Schläge, TRIM ist ein vom Seed abhängiger fester Versatz. RETURN mischt im Sampler eine gesättigte Kopie mit einem Sample Verzögerung bei. Für einen isolierten DNA-Vergleich Circuit ausschalten und MOD neutral stellen.

## Motion und Mod

STRG auf PLAY halten oder anklicken. DRIFT, CURVE A, CURVE B oder LFO anklicken oder mit Alt wechseln. Die letzte Quelle bleibt im geöffneten Editor gewählt. Vertikal ziehen verändert die Tiefe. ZERO löscht die ausgewählte Verbindung. Der unabhängige Sinus-LFO läuft über 1/8 bis 4 Takte. Start, Pitch und Hold werden beim Trigger übernommen.

REC TO CURVE A oder B schaltet die nächste Reglerbewegung zur Aufnahme scharf. Loslassen verteilt die Bewegung auf 16 Punkte über die eingestellte Kurvenlänge. Die Kurve wird für alle verbundenen Ziele ersetzt. Das ist eine interne Aufnahme ohne Host-Automation.

Auf dem XY-Feld ziehen, dann Loop aktivieren. Die Aufnahme rollt über zwei oder vier Takte. Acht Take-Speicher. Unter X und Y die Ziele und ihre Tiefe einstellen. Snap + Fill führt in die erweiterten Werkzeuge.

Mod hat zwei unabhängige Kurven. Horizontal zeichnen oder Sine, Ramp, Every 8 und Flat als Form wählen. Alt beim Ansetzen halten und vertikal ziehen, um ein einzelnes Segment zu biegen. Alternativ Bend einschalten. Eine Biegung ist zwischen unterschiedlichen Werten sichtbar. Reset Bends setzt die Krümmung der aktuellen Kurve zurück. Oben stehen die Formen, unten die Mapping Presets mit Ziel und Tiefe. Jede Kurve hat ihre eigene Taktlänge. Die Kurven erzeugen keine Noten. Every 8 zeichnet eine Form im 16er-Raster. Die anschlagbezogene Variation steht unter Tools → Mod bereit.

## Mutate und Master

In Mutate Karten vorhören und mit Original vergleichen. Die obere Reihe jeder Karte zeigt Wandler und Amp-Hüllkurve, die untere Character und Filter. Keep + Next Set übernimmt die Auswahl als Basis, Use on Play übernimmt und wechselt zurück. Ein Seitenwechsel ohne Übernahme verwirft die Vorschau.

Master zeigt das letzte Ausgangssignal hinter Drive und Gain und die Werte für Last, Wärme und Peak. Die Circuit-Kopfzeile schaltet die gemeinsame Elektronik. Unter Resample frei oder ein, zwei oder vier Takte aufnehmen. Synchronisierte Aufnahmen brauchen einen laufenden Host und starten am Taktanfang. Maximal zehn Sekunden. Load Take ersetzt die geladene Quelle. Alternativ Save WAV oder Drag WAV.

## Tools

Der bisherige Editor bleibt für präzise Schnittmarken, zusätzliche Modulationsoptionen, Snapshots, Fill, die bisherige Variantenbank und Detailparameter im selben Plugin verfügbar. Mit ↩ PLAY unten rechts zurückkehren. Die Anleitung SESSION14-DE.md beschreibt diese ältere Bedienoberfläche.
