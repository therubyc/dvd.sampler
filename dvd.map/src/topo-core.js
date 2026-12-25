'use strict';
// Genre map + variation. Pure function of the settings and the song position, so a bounce equals playback.
// Voices follow dvd.drum: BD B2 SD CP TM PC CH OH RD CY CB FX (notes 36..47).
var VOICES = ['BD','B2','SD','CP','TM','PC','CH','OH','RD','CY','CB','FX'];
var LEVEL = { X: 0.97, x: 0.86, o: 0.64, 2: 0.8, 3: 0.8, 4: 0.8, 6: 0.8, 8: 0.8, a: 0.8, b: 0.8, c: 0.8 }, VEL = { X: 120, x: 98, o: 46, 2: 92, 3: 90, 4: 88, 6: 86, 8: 84, a: 96, b: 96, c: 96 };
var REPEAT = { 2: 2, 3: 3, 4: 4, 6: 6, 8: 8, a: -2, b: -3, c: -4 }; // hits inside one sixteenth, negative = falling away
var STEPS = 32;

function hash(a, b, c) {
  var h = Math.imul(a | 0, 0x9E3779B1) ^ Math.imul((b + 0x7F4A7C15) | 0, 0x85EBCA77) ^ Math.imul((c + 0x165667B1) | 0, 0xC2B2AE3D);
  h ^= h >>> 15; h = Math.imul(h, 0x2C1B3C6D); h ^= h >>> 12; h = Math.imul(h, 0x297A2D39); h ^= h >>> 15;
  return (h >>> 8) / 16777216;
}

// how early an unwritten step joins when density goes above 50 %
function fill(v, t, used) {
  var q = t % 4, b = t % 16, r = q === 0 ? 1 : q === 2 ? 0.75 : 0.45;
  if (v === 2 || v === 3) r = b === 15 || b === 7 || b === 9 ? 0.7 : 0.3;
  if (v === 7) r = q === 2 ? 1 : 0.2;
  if (v === 9) r = t === 0 ? 1 : 0.05;
  return (used ? 0.4 : 0.18) * r * (0.6 + 0.4 * hash(77, v, t));
}

var LINE = 'kbsctphorywf';
// one token of a line: k81b = kick, loudness 8, from column 1 on, three repeats
function token(q) {
  if (q === '.') return null;
  var n = +q[1];
  return { v: LINE.indexOf(q[0]), vel: 14 + Math.round(n * 11.5), lev: 0.6 + 0.04 * n, col: +q[2], rat: REPEAT[q[3]] || 1 };
}

function parse(text) {
  var maps = {}, map = null, row = null, fil = null;
  text.split('\n').forEach(function (line) {
    line = line.trim();
    if (!line || line[0] === '#') return;
    if (line[0] === '@') {
      var m = /^@(.+) (\d+) ([\d.]+)( WILD)?$/.exec(line);
      map = maps[m[1]] = { name: m[1], bpm: +m[2], swing: +m[3], wild: !!m[4], rows: [], edits: [], fills: [] };
    } else if (line[0] === '=') {
      row = { name: line.slice(2).replace(/ MONO$/, ''), mono: / MONO$/.test(line), line: [], plus: [], cols: [0, 1, 2, 3].map(function () { return { lev: [], vel: [], rat: [] }; }) };
      map.rows.push(row); fil = null;
    } else if (line[0] === '!') {
      var h = line.slice(2).split('/ '), rest = h.slice(1).join(' ').split(' '), src = / gmd:(\S+)/.exec(line);
      if (src) rest = line.slice(line.indexOf(src[1]) + src[1].length).replace('/', '').split(' ');
      fil = { name: (src ? line.slice(2, src.index) : h[0]).trim(), src: src ? src[1] : 'hand', keep: [], crash: line.slice(-4) === '/ CY', v: [] };
      rest.forEach(function (k) { var q = VOICES.indexOf(k); if (q >= 0 && !(fil.crash && q === 9)) fil.keep.push(q); });
      map.fills.push(fil);
    } else if (line[0] === '-') {
      var toks = line.slice(2).split(/ +/).map(token);
      if (fil) fil.line = toks; else row.line = row.line.concat(toks);
    } else if (line[0] === '+') {
      row.plus[VOICES.indexOf(line.slice(2, 4))] = line.slice(5).trim();
    } else if (fil) {
      fil.v[VOICES.indexOf(line.slice(0, 2))] = line.slice(3).trim();
    } else {
      var v = VOICES.indexOf(line.slice(0, 2));
      line.slice(3).split('/').forEach(function (p, c) { row.cols[c][v] = p.trim(); });
    }
  });
  Object.keys(maps).forEach(function (k) {
    maps[k].rows.forEach(function (r) {
      r.cols.forEach(function (n) {
        for (var v = 0; v < 12; v++) {
          var p = n[v] || '................', used = /[^.]/.test(p), len = STEPS % p.length ? p.length : STEPS;
          n.lev[v] = []; n.vel[v] = []; n.rat[v] = [];
          for (var t = 0; t < len; t++) {
            var ch = p[t % p.length];
            n.lev[v][t] = LEVEL[ch] || fill(v, t, used); n.vel[v][t] = VEL[ch] || 46; n.rat[v][t] = REPEAT[ch] || 1;
          }
        }
        if (r.line.length) for (v = 0; v < 12; v++) {
          var add = r.plus[v];
          for (t = 0; t < r.line.length; t++) {
            var q = r.line[t], hit = q && q.v === v && q.col <= r.cols.indexOf(n) + 1, plus = add && add[t % add.length] !== '.';
            n.lev[v][t] = hit ? q.lev : plus ? 0.64 : fill(v, t, false) * 0.8;
            n.vel[v][t] = hit ? q.vel : plus ? 34 : 24; n.rat[v][t] = hit ? q.rat : 1;
          }
        }
      });
    });
  });
  return maps;
}

// x: 0..3 sparse to busy, y: 0..rows-1 subgenre, t: sixteenth since the phrase start; repeats per step come from the nearest pattern
function read(map, x, y, v, t) {
  var i = Math.min(2, Math.floor(x)), j = Math.min(map.rows.length - 2, Math.floor(y)), fx = x - i, fy = y - j, lev = 0, w = 0, vel = 0, near = -1, rat = 1;
  [[i, j, (1 - fx) * (1 - fy)], [i + 1, j, fx * (1 - fy)], [i, j + 1, (1 - fx) * fy], [i + 1, j + 1, fx * fy]].forEach(function (q) {
    var n = map.rows[q[1]].cols[q[0]], k = t % n.lev[v].length, l = n.lev[v][k];
    if (q[2] > near) { near = q[2]; rat = n.rat[v][k]; }
    lev += q[2] * l; w += q[2] * l; vel += q[2] * l * n.vel[v][k];
  });
  return [lev, vel / (w || 1), rat];
}

// Fill that belongs to bar n, or null. s.fill = {every: 4|8|16, size: 0 auto | 4|8|16 steps, now: bar number of a pressed button}
// auto: half a bar, a whole bar at the end of every 8. Successive fills rotate, so none repeats until all were used.
function fillAt(map, s, n) {
  var f = s.fill; if (!f || !map.fills.length || n < 0) return null;
  var due = f.every > 0 && (n + 1) % f.every === 0;
  if (!due && f.now !== n) return null;
  return { fill: map.fills[((s.seed | 0) + Math.floor(n / (f.every || 1))) % map.fills.length], from: 16 - (f.size || (n % 8 === 7 || !due ? 16 : 8)) };
}

// Small changes for WILD maps: a soft hit moves to another voice, falls silent, slips by a step or stutters quietly.
// Loud hits stay. The first beat of the phrase stays too.
var SWAP = { 2: [5, 4], 3: [5, 10], 4: [5, 10], 5: [10, 6, 4], 6: [5, 8, 11], 7: [8, 11], 8: [6, 10], 10: [5, 4], 11: [5, 7] };
function refine(out, s, key, pos) {
  var soft = [], v, t, i, count = Math.round(s.vary * [1, 2, 3, 4, 2, 3, 4, 5][pos]);
  for (t = pos === 0 ? 4 : 0; t < 16; t++) for (v = 2; v < 12; v++) if (out[v][t] && out[v][t] < 66) soft.push([v, t]);
  for (i = 0; i < count && soft.length; i++) {
    var h = soft.splice(Math.floor(hash(key, pos, 40 + i) * soft.length), 1)[0], what = hash(key, pos, 60 + i), vel = out[h[0]][h[1]], to;
    if (what < 0.45 && SWAP[h[0]]) {
      to = SWAP[h[0]][Math.floor(hash(key, pos, 80 + i) * SWAP[h[0]].length)];
      if (out[to][h[1]]) continue;
      out[h[0]][h[1]] = 0; out[to][h[1]] = vel; out.rat[to][h[1]] = 1;
    } else if (what < 0.6) { out[h[0]][h[1]] = 0;
    } else if (what < 0.8 && h[1] < 15) {
      var free = true; for (v = 0; v < 12; v++) if (out[v][h[1] + 1]) free = false;
      if (!free) continue;
      out[h[0]][h[1]] = 0; out[h[0]][h[1] + 1] = vel; out.rat[h[0]][h[1] + 1] = 1;
    } else out.rat[h[0]][h[1]] = hash(key, pos, 90 + i) < 0.6 ? -2 : -3;
    out.moves.push(what);
  }
}

// one bar as velocities [voice][16]; s = {x, y, density[12] 0..1 (0.5 = as written), vary 0..1, seed}
function bar(map, s, n) {
  var out = [], v, t, base = (((n % 8) + 8) % 8) * 16, now = fillAt(map, s, n), last = fillAt(map, s, n - 1);
  out.rat = [];
  for (v = 0; v < 12; v++) {
    out[v] = []; out.rat[v] = [];
    var d = s.density ? s.density[v] : 0.5;
    for (t = 0; t < 16; t++) { var r = read(map, s.x, s.y, v, base + t); out[v][t] = d > 0 && r[0] > 1 - d ? Math.round(r[1]) : 0; out.rat[v][t] = r[2]; }
  }
  // Variation the way tracks do it: the start of a phrase stays put, bars 4 and 8 may move, and the same
  // move comes back in every phrase until the next 32-bar section. With a fill every 4 bars it moves one bar earlier.
  var pos = ((n % 8) + 8) % 8, section = Math.floor(n / 32), chance = (s.fill && s.fill.every === 4 ? [0, 0.2, 0.7, 0, 0.05, 0.3, 0.9, 0] : [0, 0.15, 0.2, 0.6, 0.05, 0.2, 0.3, 1])[pos] * Math.min(1, s.vary * 1.6);
  if (map.wild) chance = [0.15, 0.5, 0.6, 0.8, 0.3, 0.6, 0.7, 1][pos] * Math.min(1, s.vary * 1.6);
  var key = (s.seed | 0) * 131 + section * 17, moves = [];
  if (!now && s.vary > 0 && map.edits.length && hash(key, pos, 1) < chance) {
    var count = (pos === 7 && s.vary > 0.4 ? 2 : 1) + (map.wild && s.vary > 0.3 ? 1 : 0), busy = function (list) {
      var best = -1, most = 0; list.forEach(function (q) { var c = out[q].filter(Boolean).length; if (c > most) { most = c; best = q; } }); return best; };
    for (var tries = 0; tries < 12 && moves.length < count; tries++) {
      var e = map.edits[Math.floor(hash(key, pos, 10 + tries) * map.edits.length)];
      var voice = busy([[0], [2, 3], [6], [7], [4, 5, 10, 11]][e.c]);
      if (voice < 0 || moves.some(function (m) { return m.c === e.c; })) continue;
      var did = 0;
      e.s.forEach(function (q) {
        if (q[1] === '+' && !out[voice][q[0]]) { out[voice][q[0]] = e.c === 1 || e.c === 4 ? 62 : 88; out.rat[voice][q[0]] = 1; did++; }
        else if (REPEAT[q[1]]) { out[voice][q[0]] = VEL[q[1]]; out.rat[voice][q[0]] = REPEAT[q[1]]; did++; }
        else if (q[1] === '-' && out[voice][q[0]]) { out[voice][q[0]] = 0; did++; }
      });
      if (did) moves.push(e);
    }
  }
  out.moves = moves;
  // A fill takes over the end of the bar: its own voices and the ones it lets run on, everything else rests.
  if (now) for (v = 0; v < 12; v++) {
    var p = now.fill.v[v], ln = now.fill.line, dens = s.density ? s.density[v] : 0.5;
    if (!p && now.fill.keep.indexOf(v) >= 0) continue;
    for (t = now.from; t < 16; t++) {
      if (ln) { var lq = ln[t] && ln[t].v === v ? ln[t] : null; out[v][t] = lq && dens > 0 && lq.lev > 1 - dens ? lq.vel : 0; out.rat[v][t] = lq ? lq.rat : 1; continue; }
      var c = p ? p[t] : '.', on = dens > 0 && LEVEL[c] > 1 - dens;
      out[v][t] = on ? VEL[c] : 0; out.rat[v][t] = REPEAT[c] || 1;
    }
  }
  // MONO: one voice per step, the loudest; s.mono 0 = as the preset says, 1 = off, 2 = on
  out.mono = s.mono === 2 || (s.mono !== 1 && map.rows[Math.max(0, Math.min(map.rows.length - 1, Math.round(s.y)))].mono);
  if (last && last.fill.crash && (!s.density || s.density[9] > 0)) out[9][0] = 100;
  if (map.wild && s.vary > 0 && !now) refine(out, s, key, pos);
  if (out.mono) for (t = 0; t < 16; t++) {
    var top = -1, most2 = 0;
    for (v = 0; v < 12; v++) if (out[v][t] > most2) { most2 = out[v][t]; top = v; }
    for (v = 0; v < 12; v++) if (v !== top) out[v][t] = 0;
  }
  out.fill = now ? now.fill.name : null;
  for (t = 0; t < 16; t++) if (out[7][t]) out[6][t] = 0; // open and closed hat never together
  out.moves = moves;
  return out;
}
module.exports = { parse: parse, bar: bar, read: read, VOICES: VOICES };
