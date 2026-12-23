# dvd.machine + dvd.sampler 1.4.1 · Windows x64

## Oberfläche 1.4.1

Das blaue Band oben enthält die Navigation. PLAY zeigt die Übersicht, SOUND die Stimme, MOTION das große XY-Feld und KIT die Summe. MOD öffnet die zwei Kurven und Drift. MUTATE zeigt die Variationen. MORE führt zum zusätzlichen Editor mit dem Pattern von dvd.machine.

Im Morphfeld ziehen, um die Achsen zu bewegen. Der Cursor rastet nahe der Mitte ein. Center oder Doppelklick stoppt die Wiedergabe des Takes und setzt X und Y auf 50 %. Bei aktivem Blend bleibt die Mischung der vier Ecken aktiv. Die Ecken A bis D entsprechen den Snapshots. Die schwarze Spur zeigt die Aufnahme, das rote Fadenkreuz die Position. Ein einfacher Klick setzt die Position, eine Ziehbewegung startet bei aktivem Auto die Aufnahme.

## Einstieg

Beide vollständigen .vst3-Ordner bei geschlossener DAW nach C:\Program Files\Common Files\VST3 kopieren. Vorher alte Versionen außerhalb des Scan-Ordners sichern. WebView2 wird für den Editor benötigt. In Live neu scannen und ältere Sets zuerst als Kopie öffnen. Bei 1.3-Sets mit Split 16 bleibt Pre aktiv. Mit einem Klick auf Pre wechselst du auf Post.

## Chord Steps in 30 Sekunden

1. dvd-chords.wav auf die Wellenform oder ein Pad ziehen. Die Datei enthält vier nacheinander gespielte Akkorde. Start auf 0, Rate und Warp auf 1 lassen.
2. Unter MOD erst Chord stab und dann Chord steps anklicken. Ein 120-BPM-Pattern mit wiederholten MIDI-Noten spielen. Im Sampler ist MIDI 60 der Grundton, bei Machine spielt MIDI 36 das erste Pad.
3. Kurve A setzt die Startposition pro Anschlag. Kurve B öffnet und schließt den Filter über zwei Takte. In den Editor ziehen, um 16 Werte zu zeichnen. Smooth interpoliert, Bend krümmt die Übergänge, Steps hält den Wert. Die Kurven laufen bei aktivem Transport in Host-Takten und sonst frei. Sie erzeugen keine MIDI-Noten.
4. Zum Vergleich dvd-chord-steps.wav hören. Die ersten vier Sekunden enthalten die Chords, ab Sekunde vier kommen Drums hinzu. Das Beispiel wurde mit der nativen Machine-Engine, DVD.60 und Norm gerendert.

## PLAY und SOUND

PLAY enthält Wandlung, Filter, Condition, Cutoff, Filterhub, Hold, Vol und Norm für die gewählte Stimme. SOUND zeigt die vollständigen Hüllkurven und Short Hits. Bei den kompakten Slidern öffnet Rechtsklick die Zahleneingabe. Doppelklick stellt den Ausgangswert wieder her.

Fixed startet die Stimme bei jedem Trigger neu. Hold zählt ab Anschlag inklusive Attack und Decay. Release kommt danach. Beispiel für Chord stab sind 155 ms Hold plus 26 ms Release. Der nächste Trigger blendet die alte Stimme kurz aus. Das Sample- oder Slice-Ende begrenzt die Länge weiterhin. Fixed übersteuert Loop, MIDI Gate, Short Hits und die zufällige Hold-Streuung. Bewusst gemappte Hold-Modulation bleibt aktiv. Für Polyphonie Fixed ausschalten und MIDI Gate wählen. Bei One Shot folgt auch im Key- und Slice-Modus auf Hold der Release.

Norm setzt die Spitze des geladenen Mono-Samples vor der Wandlung auf −1 dBFS, mit maximal +30 dB Anhebung. Es verändert die Originaldatei nicht. Leise Nebengeräusche können dadurch lauter werden. Die Pegel nach Filtern und Effekten können weiterhin abweichen.

## MOD

Curve A, Curve B und Drift über die drei Regler unter dem gewünschten Ziel zuweisen. Mitte bedeutet keine Modulation. Negative Werte kehren die Richtung um. Start, Pitch und Hold werden beim Trigger übernommen. Condition, Cutoff, Filter Drive und Vol wirken auch während des Sounds. Bei DVD.00 hat Condition keine Wirkung. Für Cutoff einen aktiven Filter wie Low pass 12 und ausreichend Mix wählen.

Every 8 variiert jeden achten Treffer dieses Pads. Drift verteilt korrelierte Schwankungen auf alle Hits. Die Presets ersetzen beide Kurven und Drift-Routings des Pads. Die normale DNA, Velocity und die globale Elektronik wirken zusätzlich. Für sieben identische Hits diese weiteren Variationen abschalten. Clear löscht die MOD-Zuordnungen.

## MOTION

Auto aktivieren, 2 oder 4 Takte wählen, Morph Pad gedrückt halten und bewegen. Der Balken zeigt den Fortschritt im Fenster. Nach dem ersten Durchlauf ersetzt die neue Bewegung fortlaufend die ältesten Punkte. Beim Loslassen bleibt das letzte Fenster im Take, bei früherem Loslassen nur die kürzere Geste. Loop oder die Take-Nummer startet die Wiedergabe. Manual beendet sie. Sind die acht Speicher voll, mit Shift und Ziehen den gewählten Take ersetzen. Die Fensterwahl gilt für neue Aufnahmen. Take-Daten und Kurven werden mit dem Projekt gespeichert.

## KIT

Clean, Glue, Hot 12, Dub deck und Punch ändern die gemeinsame Klangfarbe inklusive Gain. Mit moderater Abhörlautstärke starten. Der Verlauf zeigt Master-Spitzen, Last und Wärme. Im Mixer zeigt Schwarz den Pad-Pegel und Rot die nachwirkende Ermüdung. Die drei Character-Slots unter Play bleiben pro Stimme.

Split 16 Post berechnet die gemeinsame Sättigung und Spitzenbegrenzung aus der Summe. Die Filter arbeiten mit getrennten Zuständen pro Pad. Bei gegenläufigen Peaks verteilt die Engine die Beiträge so, dass die Stems zusammen die Summe ergeben und einzeln unter 0,97 bleiben. Dadurch reagiert ein Stem auf die anderen Pads. Für völlig unabhängige Spuren Pre wählen. Resample nimmt immer den Gesamtmix auf.

Zum Vergleichen Pad 1 auf dem Hauptausgang und Pads 2–16 auf den weiteren Stereoausgängen genau einmal bei 0 dB summieren. Keine doppelte Ausgabe des ersten Pads. Bei deaktivierten Ausgängen fehlen diese Stimmen in der hörbaren Summe, beeinflussen den Post-Charakter aber weiterhin.
