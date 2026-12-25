// Controls: min, max, start value, whole number, Live name. Shared by the Max side and the UI.
var DEFAULTS = {
  genre: [0, 9, 2, 1, 'Genre'], x: [0, 1, 0.33, 0, 'Map X'], y: [0, 1, 0, 0, 'Map Y'],
  kick: [0, 1, 0.5, 0, 'Kick'], snare: [0, 1, 0.5, 0, 'Snare'], hats: [0, 1, 0.5, 0, 'Hats'], perc: [0, 1, 0.5, 0, 'Perc'], top: [0, 1, 0.5, 0, 'Top'],
  vary: [0, 1, 0.5, 0, 'Vary'], swing: [0, 1, 0.2, 0, 'Swing'], every: [0, 3, 2, 1, 'Fill Every'], size: [0, 3, 0, 1, 'Fill Size'],
  now: [0, 1, 0, 1, 'Fill Now'], mono: [0, 2, 0, 1, 'Mono'], seed: [0, 999, 7, 1, 'Seed']
};
for (var mi = 1; mi <= 12; mi++) DEFAULTS['m' + mi] = [0, 1, 0, 1, 'Mute ' + VOICES[mi - 1]];
var BUS = ['kick', 'kick', 'snare', 'snare', 'perc', 'perc', 'hats', 'hats', 'top', 'top', 'perc', 'top'];

// control values -> settings for bar()
function settings(S, now) {
  var d = [], v;
  for (v = 0; v < 12; v++) d[v] = S['m' + (v + 1)] ? 0 : S[BUS[v]];
  return { x: S.x * 3, y: S.y * 5, density: d, vary: S.vary, seed: S.seed, mono: S.mono,
    fill: { every: [0, 4, 8, 16][S.every], size: [0, 4, 8, 16][S.size], now: now } };
}
// velocity of repeat i inside a sixteenth: r > 0 grows, r < 0 falls away
function loud(vel, r, i) {
  var n = Math.abs(r), f = n < 2 ? 1 : r < 0 ? 1 - 0.6 * i / (n - 1) : 0.55 + 0.45 * i / (n - 1);
  return Math.max(1, Math.round(vel * f));
}
