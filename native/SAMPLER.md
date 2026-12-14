# dvd.sampler und dvd.machine 0.6.0

Beide Windows-x64-Instrumente brauchen WebView2. ZIP entpacken und die gewünschten kompletten .vst3-Ordner nach C:\Program Files\Common Files\VST3 kopieren. In Live VST3 neu scannen und auf einer MIDI-Spur öffnen. Beide haben eigene IDs. Machine DNA 0.4 bleibt für ältere Sets installiert.

**Vor dem Update** Alte Projekte und Plugins sichern. dvd.machine übernimmt die Plugin-ID von dvd.sample.grp 0.5. Nur eine der beiden Versionen im Scan-Pfad lassen. Bestehende Projekte zunächst mit einer Kopie testen. Die Wiederherstellung alter Live-Sets wurde nicht in Live geprüft.

## PLAY

Die 4×4-Matrix wählt die Stimme in dvd.machine. Das erste Pad liegt links unten. LOAD SAMPLE lädt auf das gewählte Pad. Bis 20 MB, die ersten 10 Sekunden, mono mit 44,1 kHz. Die Projektdatei enthält die geladenen Sounds als 16-Bit-WAV. MORE öffnet den älteren Editor für Ordnerimport, Pattern, Hüllkurve, Stimmung, Seed und Color. Mit ← PLAY geht es zurück. Die zusätzliche Character-Stufe C und die Fill-Zuweisungen bleiben im PLAY-Editor.

HIT spielt den Ausschnitt, CHOP teilt ihn nach Transienten oder gleichmäßig. Die automatische Erkennung verwendet die 256 Peak-Paare der Übersicht, bei langen Sounds ist sie entsprechend grob. Marker ziehen oder mit Doppelklick setzen und entfernen. Bis zu 16 Slices. KEY spielt ab fünf Halbtönen unter dem Grundton. LOOP läuft nach dem Anschlag bis zum nächsten Trigger oder STOP. Für KEY und CHOP in der Machine die Noten 72–87 nutzen. Die Anschlagtasten des Samplers in HIT testen 16 feste Velocity-Werte. Die Hüllkurvenlänge unter MORE kann lange Sounds verkürzen.

## Fill spielen

1. EVERY auf 4, LAST auf 1/4 und RISE wählen. In 4/4 wirkt der Fill auf den letzten Schlag jedes vierten Taktes. LAST bezeichnet einen Bruchteil des Taktes. Der Zyklus folgt der Hostposition einschließlich Loop-Sprüngen. Bei gestoppter DAW läuft er auch mit dem internen Machine-Pattern in 4/4. Ohne laufende Uhr bleibt HOLD zum Vorhören.
2. ASSIGN auf einen Drehregler ziehen. Damit sind zunächst +35 % des Regelwegs zugewiesen. Alternativ ASSIGN anklicken und auf mehreren Reglern vertikal ziehen. Zum normalen Drehen ASSIGN ausschalten. Alt und Ziehen ändert die Modulation jederzeit, auch ins Negative. Rechtsklick entfernt eine Verbindung, CLEAR PAD löscht alle Fill-Verbindungen der gewählten Stimme.
3. HOLD halten und dabei Noten spielen. HOLD setzt die Quelle auf 100 %. Der Grundwert bleibt erhalten. FILL schaltet die zeitgesteuerte Modulation aus und ein. Die Anzeige zeigt den Takt oder die Auslenkung.
4. Zum Ausprobieren auf der Snare Microloop in B wählen, Mix auf 0 stellen und +65 % zuweisen. Bei der Hi-Hat Width auf −45 % modulieren. Die Taktsteuerung ist gemeinsam. Die 17 Zuweisungen sind pro Stimme unabhängig.
5. RISE steigt an, GATE springt direkt auf den Zielwert, FALL fällt ab, PEAK steigt und fällt, REPEAT erzeugt vier fallende Rampen. Der Fill erzeugt keine MIDI-Noten. Start und die fünf DNA-Werte greifen beim nächsten Anschlag. Rate, Warp, Filter und die sechs Character-Regler wirken auch während des Klangs. Die Regler im älteren MORE-Editor und die Velocity-Schieberegler sind keine Fill-Ziele.

## Velocity und Character

VELOCITY neben WAVE blendet die Anschlagansicht über der Wellenform ein. VEL ON aktiviert die Bearbeitung pro Stimme. Helle Grenzen ziehen, eine Zone wählen und Effekt, Anteil, Decay und Level einstellen. Die Kurve zeigt den statischen Verlauf vor DNA, der Marker den Anschlag. HIT spielt die Mitte der Zone. LOOP ignoriert die abklingende Hüllkurve. WAVE bringt die Wellenform zurück.

Die drei seriellen Stufen A, B und C haben je einen eigenen Schalter, Modus, Character und Mix. BYPASS umgeht die Kette. PER HIT variiert Character bei jedem Anschlag. Die Velocity-Effektstufe ist separat vorgeschaltet. Die Miniaturgrafiken sind Symbole für die Klangbearbeitung.

Rate verändert Abspieltempo und Tonhöhe gemeinsam. Warp dehnt die Zeit mit zwei überlappenden Körnern. 2× läuft langsamer, 0,5× schneller. Extreme Einstellungen können körnig klingen. REV wirkt ab dem nächsten Anschlag. Die beiden 12-Bit-Stufen reduzieren zusätzlich die zeitliche Auflösung durch Sample & Hold. Die Klangfarben sind freie Annäherungen.
Der Morph-Punkt bewegt Rate und Character A horizontal, Filterbreite und Character B vertikal. Die Grundwerte der Regler bleiben sichtbar. Die Achsen wirken auch auf laufende Stimmen.
AUTO REC ist an. Einen der acht Speicher wählen und eine Bewegung zeichnen. Beim Berühren wird der gewählte Take überschrieben. Beim Loslassen läuft die Geste im Kreis. Maximal 16 Beats mit 32 Punkten pro Beat. Ohne AUTO REC lässt sich frei spielen. LIVE setzt das Pad in die Mitte. Die Takes werden mit dem Projekt gespeichert. Die Aufnahme erfasst die XY-Bewegung, keine Audiospur oder beliebige Reglerfahrten.
Unter MORE zum Vergleichen LIVING drücken. Das aktiviert DNA und setzt Depth, Decay, Drift und Analog im Single für die Stimme und im Gruppeninstrument für das ganze Kit.

## MIDI

| MIDI-Note | dvd.sampler | dvd.machine |
|---|---|---|
| 36–51 | Slices ab dem ersten, bei weniger Slices wiederholt | Pads 1–16 |
| 60–67 | Take 1–8 starten | Take 1–8 des im Editor gewählten Pads |
| 68 | Manuelle XY-Werte | Manuelle XY-Werte des Zielpads |
| 72–87 | Slices | Slices des Zielpads |

Die Noten gelten auf jedem Kanal. Für feste Zuordnungen in einem Set die Host-Parameter Pad N take (0 für manuell, 1–8 für Takes), x und y im Host konfigurieren und auf Controller legen. Take-Wechsel starten die Bewegung von vorn. Ein leerer Speicher verwendet die manuellen Werte. Der Single verwendet das Hosttempo, sofern verfügbar. Die Gruppe folgt bei HOST SYNC dem Host und startet dabei auch ihr Pattern. Sonst gilt die interne BPM-Zahl. Die Wiedergabe der Gesten läuft im Audioprozessor bei geschlossenem Editor. Der zuletzt angeklickte Pad-Fokus ist eine temporäre Auswahl. Nach erneutem Öffnen Pad 1 prüfen.

## Klangweg

Jedes Pad hat einen eigenen Hoch- und Tiefpass aus dvd.drum (therubyc/dvd.drum, 509ecbb, dsp/include/dvd/Chain.h und dsp/src/Chain.cpp). Base setzt den Hochpass, ganz links ist er aus. Width bestimmt den Abstand zum Tiefpass zwischen 0 und 10 Oktaven. Q steuert beide Resonanzen. Mit Base ganz links und Width ganz rechts ist die Filterung bei neutralem Morph-Punkt aus. Hohe Resonanz kann lauter werden. Der Color-Bereich bleibt gemeinsam.

Die Instrumente sind Entwicklungsfassungen. Der Single spielt eine Sample-Quelle mit überlappenden One-Shots. Kein direktes MIDI-Learn im Plugin und keine Nachbildung einer bestimmten Hardware.
