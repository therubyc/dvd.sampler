# dvd.sampler und dvd.machine 1.4.1

[Neue Bedienung, Chord Steps, Rolling Morph und Split Post](SESSION14-DE.md)

## Archiv · 1.3.0 Voice

Beide Windows-x64-Instrumente brauchen WebView2. ZIP entpacken und die gewünschten kompletten .vst3-Ordner nach C:\Program Files\Common Files\VST3 kopieren. In Live VST3 neu scannen und auf einer MIDI-Spur öffnen. Beide haben eigene IDs. Machine DNA 0.4 bleibt für ältere Sets installiert.

**Vor dem Update** Alte Projekte und Plugins sichern. dvd.machine übernimmt die Plugin-ID von dvd.sample.grp 0.5. Nur eine der beiden Versionen im Scan-Pfad lassen. Bestehende Projekte zunächst mit einer Kopie testen. Die Wiederherstellung alter Live-Sets wurde nicht in Live geprüft.

## 1.3 in einer Minute

PLAY enthält Pads, Samples, Resample, DNA und drei Character-Slots. VOICE zeigt die Signalbearbeitung einer Stimme und darunter die gemeinsame Elektronik. MOTION bündelt Morph, Szenen, Regleraufzeichnung und Fill. MUTATE ist das Variationslabor. MORE öffnet weiterhin den älteren Pattern-Editor. Kurz über einem Bedienelement verweilen, um die Hilfe einzublenden.

Ältere Sets öffnen mit Legacy-Filter und Classic-Hüllkurve. In VOICE zum Ausprobieren Low Pass 12 und One Shot wählen. Die leisere Bearbeitung einzelner Effekte und das Überblenden bei Änderungen gelten auch für alte Sets. Vor dem Update eine Projektkopie sichern.

### VOICE

Die Wandlung, der Filter und der Verstärker arbeiten pro Stimme. Eingang und Condition ändern die virtuelle Wandlung, Mix bestimmt den gefilterten Anteil. Die drei Character-Slots verändern bereits die Lesevorgänge am Sample. Erst nach Filter und Lautstärkehüllkurve werden die Stimmen zusammengeführt. Über dem Regler Q in PLAY lässt sich dieselbe Resonanz wie in VOICE steuern. Base und Width grenzen den Bereich ein. Für einen großen Filterhub mit Base 0 und Width 100 % anfangen.

Die Filter-ADSR bestimmt den zeitlichen Verlauf der Grenzfrequenz. Envelope bestimmt den Hub in Oktaven. Negative Werte ergeben eine Öffnung nach dem Anschlag. Für eine kurze, bissige Percussion mit DVD.60 probiere Low Pass 12 bei 1100 Hz, Resonance 50 %, Drive 45 %, Envelope +3,5 Oktaven, Filter-Decay 140 ms, Filter-Sustain 0. Die 6-dB-Hat-Filter verwenden keine Resonanz.

Amplitude hat drei Betriebsarten. Classic behält den alten Verlauf. One Shot hält bis Hold und löst dann Release aus. MIDI Gate reagiert auf Note Off derselben Note und desselben Kanals. Für UI-Trigger ohne Note Off gilt die interne Dauer. Bei LOOP oder einem bis zum Ende gespielten KEY-Sample wird kein automatisches Hold-Ende gesetzt. Bei endlichen Samples kann der Ton schon vor dem Release-Ende auslaufen. Ein neu übernommener Resample-Take startet in Classic, damit der ganze Take hörbar bleibt. Hüllkurvenzeiten werden beim Anschlag übernommen.

Short Hits ist ein zufälliges vorzeitiges Schließen des VCA ohne zweite Stimme. Starte bei einer längeren offenen Hat mit Chance 22 %, After 45 ms und Fade 8 ms. Eine kurze Closed Hat kann schon vor dem gewählten Zeitpunkt verklungen sein. Bei Chance 0 bleibt der Effekt aus. Die normale Closed-Hat/Open-Hat-Unterbrechung ist unabhängig davon weiter aktiv.

### Neun Wandlungsstile

| Stil | Charakter |
|---|---|
| DVD.00 | Neutral bei Input 0 dB. Condition ist hier inaktiv. |
| DVD.12 | 12 Bit, bei Condition 0 nominell 26,04 kHz. Mit zunehmender Alterung dunkler und langsamer getaktet. |
| DVD.60 | 12 Bit mit Anschlagsbetonung. |
| DVD.95 | Dunklere Bandbegrenzung und betonte Tiefen. |
| DVD.08 | 8 Bit und deutlich reduziertes Taktraster. |
| DVD.404 | Sanfte Sättigung und Gleichlaufschwankung. |
| DVD.90 | Helle Kanten und geglättete Zwischenwerte. |
| DVD.DUB | Kurze Rückkopplung, Tiefpass und stärkeres Eiern. |
| DVD.FAULT | Ausgelassene Wandlungsschritte. |

Die Stile sind eigene Klangentwürfe. Der Hi-Fi-Schalter im Play-Bereich steuert eine weitere, unabhängige Reduktion. Für einen Vergleich dort Hi-Fi wählen. Bei den Effekten wird bei Änderungen der drei Slots über rund sechs Millisekunden zwischen zwei Lesewegen übergeblendet. Harte Schnitte, Bitreduktion und Aliasing bleiben bei einigen Modi gewollt hörbar.

### Technische Einordnung

Das [Alpha Base Handbuch, Kapitel 7.2](https://www.jomox.de/upload/manuals/AlphaBase_E.pdf#page=46) beschreibt Filter vor dem VCA, getrennte Hüllkurven und andere Filter für Hi-Hats. Das [Digitakt-II-Handbuch](https://www.elektron.se/media/2026/10/Digitakt-2-User-Manual_ENG_OS1.17_260930.pdf#page=56) beschreibt die Wirkung einer festen Haltezeit. Die hier ergänzte zufällige Verkürzung ist eine eigene Spielfunktion. [Rossum](https://www.rossum-electro.com/products/sp-1200/) dokumentiert die nominale Rate der SP-1200.

Ausgangspunkt ist ein trapezoidaler Zustandsvariablenfilter nach [Simper](https://cytomic.com/files/dsp/SvfLinearTrapOptimised2.pdf). Die eigene Erweiterung löst eine kubische Dämpfung im Bandpfad mit zwei Newton-Schritten bei doppelter interner Filterrate. Hintergrund zu nichtlinearen Filterstrukturen bieten [Fontana, Avanzini und Rocchesso](https://dafx.de/paper-archive/details/eQ7l7AzpW-KCyJaXhJFZTA) und [Huovilainen](https://www.dafx.de/paper-archive/details/UervgvkeeDC1a4sWDluM4Q). Keine Messung einer konkreten Hardware. Die Grafiken zeigen schematische Verläufe.

## Sample-Import

OPEN FILE lädt eine Datei auf das angezeigte Pad. Ziehe alternativ eine lokale Audiodatei auf die Wellenform oder direkt auf ein Pad. Mehrere Dateien belegen ab dem Ziel aufsteigende Padnummern bis 16. In MORE lädt der Drop nur die erste Datei auf die ausgewählte Stimme. Virtuelle Clips ohne Audiodatei bitte zuerst als WAV exportieren. MUTATE vor dem Laden verlassen.

FOLDER wählt nur den Quellordner. RANDOM ersetzt nur den aktuellen Sound. Beim ersten Random ohne gültigen Ordner öffnet sich die Ordnerwahl. MATCH NAMES und RANDOM KIT beziehen sich nur auf FILL 16.

PITCH stimmt die ausgewählte Stimme um bis zu 24 Halbtöne nach oben oder unten. Plus und Minus ändern einen Halbton. Klick auf den Wert setzt auf null. Die Einstellung wirkt ab dem nächsten Anschlag, zusätzlich zu RATE, Morph und DNA. Für unveränderte Grundstimmung RATE und WARP auf 1, Morph mittig, Pitch auf 0 stellen. Für exakte Tonhöhe auch DNA, Machine und tonhöhenverändernde Character abschalten.

Im Sampler ist MIDI 60 (Live C3) der Grundton. 48 spielt eine Oktave tiefer, 72 eine höher. KEY lässt importierte Samples bis zum Ende spielen. Im Modus CHOP sind 36–51 für Slices reserviert. Für ältere Sets beachten, dass MIDI 60–68 nur noch auf Kanal 16 die Bewegungen schaltet. Alte Clips mit MIDI 36 als Grundton außerhalb CHOP um 24 Halbtöne anheben.

## Master

MASTER DRIVE sättigt das Gesamtsignal vor der abschließenden Verstärkung. GAIN verändert den Pegel nach dem Drive. Beide Regler sitzen unten neben der Peak-Anzeige. Doppelklick stellt den Startwert wieder her. Neue Instanzen starten mit +9 dB Gain und 1 dB Drive. Beim Laden älterer Plugin-Zustände bleiben beide auf 0 dB und MACHINE ist zunächst aus. Die Regler unter MORE wirken zusätzlich davor. Ab etwa −2,2 dBFS rundet eine weiche Kennlinie die Spitzen ab. Das ist eine Sample-Peak-Begrenzung, keine True-Peak-Messung.

### MACHINE

Die sieben Regler gelten für eine Plugin-Instanz. Der Schalter MACHINE ON deaktiviert die gemeinsame Modellierung. Master und individuelle DNA bleiben aktiv.

- Supply reagiert auf die gemeinsame Signallast. Eine kräftige Kick kann auch die übrigen Stimmen kurz absenken.
- Heat steigert bei dauerhafter Belastung die Sättigung und klingt nach einer Pause ab.
- Crosstalk mischt vor dem Filter etwas vom benachbarten Pad ein. Der Sampler hat nur eine Stimme und mischt eine um ein Sample verzögerte Kopie ein.
- Fatigue verändert bei schnellen Wiederholungen Anschlag, Tonhöhe und Ausklang. Recovery bestimmt die Dauer der Erholung.
- Tolerance variiert die Stimme abhängig von Padnummer und Seed. Clock lässt die Wiedergabegeschwindigkeit der Stimmen gemeinsam schwanken. MIDI-Ereignisse werden nicht verschoben.

### MUTATE

1. Im PLAY-Editor eine Stimme auswählen. MUTATE erzeugt beim ersten Aufruf 16 Varianten derselben Sample-Quelle. Anklicken oder die aufgedruckten Buchstabentasten spielen. Die Balken zeigen Parameterwerte. ORIGINAL spielt den aktuellen Grundklang. Beim Verlassen ohne KEEP bleiben die Grundwerte erhalten. Während der Vorschau wirkt die Variante auch auf eingehende Noten für diese Stimme.
2. VARIATION einstellen. Unter LOCKS einzelne Parameter oder ganze Zeilen fixieren. Das gilt ab der nächsten Generation. NEW 16 startet vom aktuellen Grundklang. EVOLVE nimmt die ausgewählte Variante als Elternklang. Angepinnte Sterne schützen die jeweiligen Plätze in beiden Fällen.
3. KEEP übernimmt die Variante auf dieselbe Stimme. UNDO KEEP nimmt die letzte Übernahme zurück. Die 16 Plätze, Locks und Sterne werden je Pad im Projekt gespeichert. Die Bank speichert Parameter, keine weiteren Sample-Kopien. Bei Wechsel des Sample-Namens startet eine neue Bank. Aktive Modulation, Morph-Takes und Velocity-Zonen können den Klang weiterhin beeinflussen.

## MOTION · Morph

In PLAY das gewünschte Pad auswählen. MOTION vergrößert das XY-Feld. Mit AUTO startet Zeichnen die Aufnahme. Loslassen speichert sie und hält die letzte Position. Erst Klick auf den belegten Take, Taste 1–8 oder MIDI 60–67 (Sampler auf Kanal 16) startet die Bewegung als Schleife. MANUAL oder MIDI 68 kehrt zum letzten manuellen Wert zurück. Zum Hören Noten spielen oder LOOP aktivieren.

Jede Stimme hat acht Speicher. Ist der gewählte Take belegt, nimmt die Hauptansicht den nächsten freien. Shift beim Start erlaubt Überschreiben des gewählten Takes. Der ältere MORE-Editor überschreibt den dort gewählten Speicher direkt.

AUTO DIALS in der großen Ansicht zeichnet eine einzelne Reglerfahrt auf. ALL startet eine gemeinsame Aufnahme von XY und den 17 Drehreglern. Mit END abschließen. Maximal 16 Beats mit 32 Punkten pro Beat. Takes werden mit dem Projekt gespeichert. Die Zeiger folgen der Automation, die Zahlen zeigen Grundwerte. Menüs, Schalter und MORE-Parameter werden nicht aufgezeichnet.

STORE und anschließend A–D speichert die 17 Grundwerte als Ecke. Mit BLEND interpoliert das Feld zwischen den vier Ecken. Leere Ecken übernehmen die aktuellen Grundwerte. Klick auf eine Ecke springt dorthin, Rechtsklick löscht sie. Effektwahl und Sample bleiben unverändert.

## RESAMPLE

1. In PLAY die Zeile RESAMPLE verwenden, 1, 2 oder 4 Takte wählen und RECORD drücken. Die Aufnahme wartet auf die nächste Taktgrenze im laufenden Host. Hosttempo, Taktart und Projektposition bestimmen die Länge, inklusive Stille vor dem ersten Schlag. Bei TRANSPORT STOP bleibt eine Teilaufnahme. Die Obergrenze ist 10 Sekunden. Zu lange Takes bei niedriger BPM werden abgewiesen. FREE startet beim ersten Signal und endet mit END oder nach 10 Sekunden. Die Machine nimmt alle gleichzeitig klingenden Stimmen auf. Externe DAW-Effekte gehören nicht zum Print.
2. END beendet die Aufnahme. SAVE WAV schreibt eine 24-Bit-Mono-WAV in der Abtastrate des Hosts. DRAG WAV erzeugt eine temporäre Datei und startet einen externen Dateidrag. Die Annahme hängt vom Zielprogramm ab. Für dauerhafte Projekte SAVE WAV verwenden.
3. Zielpad auswählen und REPLACE PAD oder REPLACE SAMPLE drücken. Das ersetzt den Sound. Der vollständige Take wird mit Host-Samplerate als One-Shot übernommen, mit neutralem Pitch, Rate, Warp und Start. Der kurze Decay ist für diesen Take ausgesetzt. Die Wiedergabe startet durch den nächsten Trigger. Für weitere Bearbeitung MUTATE öffnen. Der erneute Durchlauf durch Master und Effekte kann Lautstärke und Klang verändern. Filter und Character bleiben für die nächste Generation erhalten. Für weitere Generationen das Ergebnis spielen und erneut aufnehmen.
4. Der Print-Puffer ist temporär. NEW ersetzt ihn sofort. Vor einer neuen Aufnahme oder dem Schließen des Projekts speichern oder resamplen. Geladene Prints werden wie andere Samples ins Set eingebettet.

## Sample-Ordner

Diese Version hat dieselben Plugin-IDs wie 0.9 und 0.6.x. Der erweiterte Wertebereich für die Character-Modi kann alte Host-Automationen verändern. Die 0.9 speichert ein neues Take-Format. Sets als Kopie testen. Vor dem Austausch die bisherigen VST3-Ordner sichern. Nur eine Version je Plugin im Scan-Pfad lassen.

**dvd.sampler** – FOLDER wählt einen Ordner. RANDOM zieht aus der Liste nach, auch aus Unterordnern und Loop-Packs. Die Regler bleiben stehen. Bei mindestens zwei lesbaren Dateien wird derselbe Pfad nicht direkt wiederholt. FOLDER aktualisiert die Dateiliste. PLAY oder MIDI spielt den neuen Klang. Die Suche prüft höchstens 200.000 Dateien, sammelt bis zu 50.000 Kandidaten und probiert bis zu 64 Dateien pro Zug.

**dvd.machine** – Oben MATCH NAMES oder RANDOM KIT wählen. FILL 16 befüllt die Pads. Bereits belegte Pads können dabei überschrieben werden. Die Maschine überspringt erkannte Loops.

**Morph** – REV schaltet die Wiedergaberichtung um. PLAY spielt die Auswahl. REC schaltet die automatische Aufnahme der nächsten XY-Bewegung um. STOP stoppt die Wiedergabe einschließlich des internen Sequenzers und deaktiviert dessen Host-Sync.

## PLAY

Die 4×4-Matrix wählt die Stimme in dvd.machine. Das erste Pad liegt links unten. OPEN FILE lädt auf das gewählte Pad. Bis 20 MB, die ersten 10 Sekunden, mono mit 44,1 kHz. Die Projektdatei enthält die geladenen Sounds als 16-Bit-WAV. MORE öffnet den älteren Editor für Ordnerimport, Pattern, Hüllkurve, Stimmung, Seed und Color. Mit ← PLAY geht es zurück. Die zusätzliche Character-Stufe C und die Fill-Zuweisungen bleiben im PLAY-Editor.

HIT spielt den Ausschnitt, CHOP teilt ihn nach Transienten oder gleichmäßig. Die automatische Erkennung verwendet die 256 Peak-Paare der Übersicht, bei langen Sounds ist sie entsprechend grob. Marker ziehen oder mit Doppelklick setzen und entfernen. Bis zu 16 Slices. KEY spielt ab fünf Halbtönen unter dem Grundton. LOOP läuft nach dem Anschlag bis zum nächsten Trigger oder STOP. Für KEY und CHOP in der Machine die Noten 72–87 nutzen. Die Anschlagtasten des Samplers in HIT testen 16 feste Velocity-Werte. Die Hüllkurvenlänge unter MORE kann lange Sounds verkürzen.

## MOTION · Modulation

Oben die Quelle FILL, MORPH X oder MORPH Y auswählen. ASSIGN auf das Ziel ziehen, die Stärke mit Alt und vertikalem Ziehen verändern. Rechtsklick am Regler entfernt die Zuweisung für die aktuelle Quelle. Jede Achse wirkt bipolar um die Mitte. Die erste eigene Zuweisung ersetzt das Standardrouting der betreffenden Achse. BLEND schaltet die Standardzuweisungen beider Achsen aus. Eigene Zuweisungen und Fill wirken zusätzlich auf die gemischten Werte.

### Fill spielen

1. EVERY auf 4, LAST auf 1/4 und RISE wählen. In 4/4 wirkt der Fill auf den letzten Schlag jedes vierten Taktes. LAST bezeichnet einen Bruchteil des Taktes. Der Zyklus folgt der Hostposition einschließlich Loop-Sprüngen. Bei gestoppter DAW läuft er auch mit dem internen Machine-Pattern in 4/4. Ohne laufende Uhr bleibt HOLD zum Vorhören.
2. ASSIGN auf einen Drehregler ziehen. Damit sind zunächst +35 % des Regelwegs zugewiesen. Alternativ ASSIGN anklicken und auf mehreren Reglern vertikal ziehen. Zum normalen Drehen ASSIGN ausschalten. Alt und Ziehen ändert die Modulation jederzeit, auch ins Negative. Rechtsklick entfernt eine Verbindung, CLEAR löscht die Verbindungen der gewählten Quelle und Stimme.
3. HOLD halten und dabei Noten spielen. HOLD setzt die Quelle auf 100 %. Der Grundwert bleibt erhalten. FILL schaltet die zeitgesteuerte Modulation aus und ein. Die Anzeige zeigt den Takt oder die Auslenkung.
4. Zum Ausprobieren auf der Snare Microloop in B wählen, Mix auf 0 stellen und +65 % zuweisen. Bei der Hi-Hat Width auf −45 % modulieren. Die Taktsteuerung ist gemeinsam. Die 17 Zuweisungen sind pro Stimme unabhängig.
5. RISE steigt an, GATE springt direkt auf den Zielwert, FALL fällt ab, PEAK steigt und fällt, REPEAT erzeugt vier fallende Rampen. Der Fill erzeugt keine MIDI-Noten. Start und die fünf DNA-Werte greifen beim nächsten Anschlag. Rate, Warp, Filter und die sechs Character-Regler wirken auch während des Klangs. Die Regler im älteren MORE-Editor und die Velocity-Schieberegler sind keine Fill-Ziele.

## Velocity und Character

VELOCITY neben WAVE blendet die Anschlagansicht über der Wellenform ein. VEL ON aktiviert die Bearbeitung pro Stimme. Helle Grenzen ziehen, eine Zone wählen und Effekt, Anteil, Decay und Level einstellen. Die Kurve zeigt den statischen Verlauf vor DNA, der Marker den Anschlag. HIT spielt die Mitte der Zone. LOOP ignoriert die abklingende Hüllkurve. WAVE bringt die Wellenform zurück.

Es gibt 28 Modi je Slot. Neu sind Scratch, Laser, Buffer, Skip, Rot, Melt, Bleed, Error, Seek, Ghost, Fragment, Spindle, Layer, Rewrite, Eject und 12-bit. Zum Ausprobieren Spindle in A mit 15 % Mix für Gleichlaufschwankungen, Bleed in B mit 20 % Mix für eine zweite kurze Anschlagkante und Burn in C mit 25 % Mix für Sättigung. Bei vielen aktiven Stimmen mit drei komplexen Modi die CPU-Anzeige beobachten.

Die drei seriellen Stufen A, B und C haben je einen eigenen Schalter, Modus, Character und Mix. BYPASS umgeht die Kette. PER HIT variiert Character bei jedem Anschlag. Die Velocity-Effektstufe ist separat vorgeschaltet. Die Miniaturgrafiken sind Symbole für die Klangbearbeitung.

Rate verändert Abspieltempo und Tonhöhe gemeinsam. Warp dehnt die Zeit mit zwei überlappenden Körnern. 2× läuft langsamer, 0,5× schneller. Extreme Einstellungen können körnig klingen. REV wirkt ab dem nächsten Anschlag. Die beiden 12-Bit-Stufen reduzieren zusätzlich die zeitliche Auflösung durch Sample & Hold. Die Klangfarben sind freie Annäherungen.
Der Morph-Punkt bewegt Rate und Character A horizontal, Filterbreite und Character B vertikal. Die Grundwerte der Regler bleiben sichtbar. Die Achsen wirken auch auf laufende Stimmen.
Unter MORE zum Vergleichen LIVING drücken. Das aktiviert DNA und setzt Depth, Decay, Drift und Analog im Single für die Stimme und im Gruppeninstrument für das ganze Kit.

## MIDI

| MIDI-Note | dvd.sampler | dvd.machine |
|---|---|---|
| 36–51 | CHOP spielt Slices, sonst chromatisch | Pads 1–16 |
| 60–67 | Kanal 16 spielt Take 1–8, sonst chromatisch | Take 1–8 des im Editor gewählten Pads |
| 68 | Kanal 16 manuell, sonst chromatisch | Manuelle XY-Werte des Zielpads |
| 72–87 | Chromatisch | Slices des Zielpads |

Im Sampler spielen alle übrigen Noten chromatisch. Für feste Zuordnungen in einem Set die Host-Parameter Pad N take (0 für manuell, 1–8 für Takes), x und y im Host konfigurieren und auf Controller legen. Take-Wechsel starten die Bewegung von vorn. Ein leerer Speicher verwendet die manuellen Werte. Der Single verwendet das Hosttempo, sofern verfügbar. Die Gruppe folgt bei HOST SYNC dem Host und startet dabei auch ihr Pattern. Sonst gilt die interne BPM-Zahl. Die Wiedergabe der Gesten läuft im Audioprozessor bei geschlossenem Editor. Der zuletzt angeklickte Pad-Fokus ist eine temporäre Auswahl. Nach erneutem Öffnen Pad 1 prüfen.

## Klangweg

Im Legacy-Modus hat jedes Pad einen eigenen Hoch- und Tiefpass aus dvd.drum (therubyc/dvd.drum, 509ecbb, dsp/include/dvd/Chain.h und dsp/src/Chain.cpp). Base setzt den Hochpass, ganz links ist er aus. Width bestimmt den Abstand zum Tiefpass zwischen 0 und 10 Oktaven. Q steuert beide Resonanzen. Mit Base ganz links und Width ganz rechts ist die Filterung bei neutralem Morph-Punkt aus. Hohe Resonanz kann lauter werden. Der Color-Bereich bleibt gemeinsam.

Die Instrumente sind Entwicklungsfassungen. Der Single spielt eine Sample-Quelle mit überlappenden One-Shots. Kein direktes MIDI-Learn im Plugin und keine Nachbildung einer bestimmten Hardware.
