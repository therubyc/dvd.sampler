# dvd.map 0.1

Max-for-Live-MIDI-Device: Genre-Karten für dvd.drum. 10 Genres, je 6 Subgenres, 240 Patterns, 70 Fills.

## Installation
1. ZIP entpacken. Die Dateien `dvd.map.amxd`, `dvd.map.js` und `dvd.map.html` müssen zusammen in einem Ordner bleiben.
2. `dvd.map.amxd` aus diesem Ordner auf die MIDI-Spur vor dvd.drum ziehen.
3. In Live auf Play drücken. Das Device braucht keinen Clip.

Voraussetzung: Ableton Live mit Max for Live. Die Noten gehen von C1 bis B1 (36 bis 47), ein Drum Rack funktioniert also auch.

## Bedienung
- **Karte:** oben/unten wählt das Subgenre, links/rechts geht von sparsam bis dicht. Mit Shift blendest du zwischen zwei Subgenres.
- **KICK, SNARE, HATS, PERC, TOP:** Dichte je Gruppe. 50 ist wie geschrieben, darüber kommen Schläge dazu. Shift zieht feiner, Doppelklick setzt zurück.
- **VARY:** wie oft das Pattern abweicht. **SEED** wählt andere Abweichungen.
- **FILL:** aus oder alle 4, 8, 16 Takte. **SIZE** ist die Länge, AUTO spielt in Takt 8 einen ganzen Takt, sonst einen halben. **FILL NOW** macht den laufenden Takt zum Fill.
- **MONO:** höchstens eine Stimme pro Schritt. AUTO folgt dem Preset (bei IDM: Feather, Needle, Patter, Off Clock).
- **Stimmennamen im Raster:** Klick schaltet stumm.

Alle Regler sind Live-Parameter: automatisierbar, mappbar, im Set gespeichert.

## Grenzen dieser Version
- Noch nicht in Live getestet, nur mit einer Nachbildung der Max-Objekte.
- Gedacht für 4/4. Der Ablauf wiederholt sich nach 64 Takten.
- MONO verhindert gleichzeitige Schläge. Ausklingende Sounds schneidet es nicht ab, weil dvd.drum Note-Offs ignoriert. Dafür CHOKE-Kabel in dvd.drum setzen.
- Die offene Hi-Hat wird ebenfalls nur mit CHOKE-Kabel von CH nach OH abgeschnitten.

## Bauen und prüfen
`python3 build.py`, danach `node tests/core.cjs`, `node tests/device.cjs` und `node tests/ui.cjs` (braucht Playwright). Patterns stehen in `src/genres.txt`.
