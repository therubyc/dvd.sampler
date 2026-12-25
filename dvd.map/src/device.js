// dvd.map, Max side. Computes the next 64 bars into a coll whenever a control moves; native Max objects play them.
autowatch = 0; inlets = 1; outlets = 4; // 0 parameters, 1 coll, 2 UI, 3 UI file
var LOOP = 64; // bars held in the table
var DEF = DEFAULTS, S = {}, now = -1, bar0 = 0, todo = 0, last = -1;
for (var k in DEF) S[k] = DEF[k][2];
var maps = parse(GENRES), names = [];
for (var g in maps) { maps[g].edits = EDITS[g] || []; names.push(g); }

function clean(name, v) {
  if (!DEF.hasOwnProperty(name) || !isFinite(Number(v))) return null;
  var d = DEF[name], n = Math.max(d[0], Math.min(d[1], Number(v)));
  return d[3] ? Math.round(n) : n;
}
// UI -> Live parameter. Choosing a genre by hand also loads its swing; recalling a Set does not.
function control(name, v) {
  var n = clean(name, v); if (n === null) return;
  if (name === 'genre') outlet(0, 'swing', maps[names[n]].swing);
  outlet(0, name, n);
}
// Live parameter -> table and UI
function state(name, v) {
  var n = clean(name, v); if (n === null) return;
  var was = S[name]; S[name] = n; outlet(2, 'state', name, n);
  if (name === 'now') { if (n && !was) fillNow(); return; }
  if (was !== n) refresh();
}
function fillNow() { now = bar0; write(now); write((now + 1) % LOOP); outlet(2, 'fillnow', now); }
function refresh() { todo = LOOP; job.cancel(); job.schedule(1); }
var job = new Task(function () {
  for (var i = 0; i < 4 && todo > 0; i++, todo--) write((bar0 + LOOP - todo) % LOOP);
  if (todo > 0) job.schedule(4);
}, this);

// one bar of the table: per sixteenth a list of note, velocity, delay (in sixteenths)
function write(b) {
  var o = bar(maps[names[S.genre]], settings(S, now < 0 ? -1 : now + LOOP), b + LOOP), t, v, i;
  for (t = 0; t < 16; t++) {
    var list = [b * 16 + t], late = t % 2 ? S.swing * 0.5 : 0;
    for (v = 0; v < 12; v++) if (o[v][t]) {
      var r = o.rat[v][t], n = Math.abs(r);
      for (i = 0; i < n; i++) list.push(36 + v, loud(o[v][t], r, i), late + i * (1 - late) / n);
    }
    if (list.length === 1) list.push(0, 0, 0);
    outlet(1, list);
  }
}
// sixteenth since the start of the song, from the clock; -1 = stopped
function pos(step) {
  if (step < 0) { last = -1; outlet(2, 'pos', -1); return; }
  var b = Math.floor(step / 16) % LOOP; bar0 = b;
  if (now >= 0 && b !== now && last === now) { var old = now; now = -1; write(old); write((old + 1) % LOOP); outlet(2, 'fillnow', -1); }
  last = b;
  outlet(2, 'pos', step % (LOOP * 16));
}
function ready() { for (var k in S) outlet(2, 'state', k, S[k]); }
function init() {
  var p = this.patcher.filepath.replace(/\\/g, '/'), i = p.lastIndexOf('/');
  if (i >= 0) outlet(3, 'readfile', p.substring(0, i + 1) + 'dvd.map.html');
  refresh();
}
function anything() {}
