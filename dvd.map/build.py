"""Builds the Max for Live device: device/dvd.map.amxd + dvd.map.js + dvd.map.html. Needs no Max."""
from pathlib import Path
import base64, json, re, struct
R = Path(__file__).resolve().parent; SRC = R/'src'; OUT = R/'device'; OUT.mkdir(exist_ok=True)
rd = lambda n: (SRC/n).read_text(encoding='utf8')

# ---- one script shared by Max (old JavaScript engine: no Math.imul, no modules) and the UI
core = rd('topo-core.js').replace("'use strict';\n", '')
core = re.sub(r"module\.exports = .*\n?", '', core)
edits = {g: [{'c': e['c'], 's': e['s']} for e in v] for g, v in json.loads(rd('edits.json')).items()}
imul = '''if (!Math.imul) Math.imul = function (a, b) {
  var ah = (a >>> 16) & 65535, al = a & 65535, bh = (b >>> 16) & 65535, bl = b & 65535;
  return (al * bl + (((ah * bl + al * bh) << 16) >>> 0)) | 0;
};
'''
engine = imul + core + '\nvar GENRES = ' + json.dumps(rd('genres.txt')) + ';\nvar EDITS = ' + json.dumps(edits, separators=(',', ':')) + ';\n' + rd('shared.js')
(OUT/'dvd.map.js').write_text(engine + rd('device.js'), encoding='utf8')
font = lambda n: base64.b64encode((SRC/n).read_bytes()).decode()
fonts = ''.join("@font-face{font-family:Inter;font-weight:%s;src:url(data:font/woff2;base64,%s) format('woff2')}" % (w, font(f)) for w, f in [('500', 'inter-500.woff2'), ('700', 'inter-700.woff2')])
(OUT/'dvd.map.html').write_text(rd('ui.html').replace('/*FONTS*/', fonts).replace('/*ENGINE*/', engine.replace('</', '<\\/')), encoding='utf8')

# ---- controls, read from the shared script
SPEC = [(m[0], [float(x) for x in m[1:5]], m[5]) for m in re.findall(r"(\w+): \[([\d.]+), ([\d.]+), ([\d.]+), ([01]), '([^']+)'\]", rd('shared.js'))]
VOICES = ['BD','B2','SD','CP','TM','PC','CH','OH','RD','CY','CB','FX']
SPEC += [('m%d' % (i+1), [0, 1, 0, 1], 'Mute '+v) for i, v in enumerate(VOICES)]
ENUM = {'genre': re.findall(r'(?m)^@(.+?) \d+ [\d.]+(?: WILD)?$', rd('genres.txt')), 'every': ['Off', '4', '8', '16'], 'size': ['Auto', '1/4', '1/2', 'Bar'], 'mono': ['Auto', 'Off', 'On'], 'now': ['Off', 'On']}
for i in range(12): ENUM['m%d' % (i+1)] = ['Off', 'On']

boxes, lines = [], []
IO = {}  # id -> (inlets, outlets)
def add(i, cls, text=None, rect=(20, 20, 120, 22), io=(1, 1), **kw):
    b = {'id': i, 'maxclass': cls, 'numinlets': io[0], 'numoutlets': io[1], 'patching_rect': list(rect), **kw}
    if io[1]: b.setdefault('outlettype', ['']*io[1])
    if text is not None: b['text'] = text
    boxes.append({'box': b}); IO[i] = io
def new(i, text, x, y, io=(1, 1), w=140): add(i, 'newobj', text, (x, y, w, 22), io)
def msg(i, text, x, y, w=70): add(i, 'message', text, (x, y, w, 22), (2, 1))
def wire(a, b, ao=0, bi=0): lines.append({'patchline': {'source': [a, ao], 'destination': [b, bi]}})

# clock: read Live's song position every millisecond, act once per new sixteenth. No counter, so jumps and loops cannot drift.
new('loaded', 'live.thisdevice', 20, 200, (1, 3)); new('start', 't b b', 20, 230, (1, 2)); msg('one', '1', 90, 260, 30)
new('metro', 'metro 1', 90, 290, (2, 1)); new('transport', 'transport', 90, 320, (2, 9), 300)
new('state', 't i i', 300, 350, (1, 2)); new('ison', 'sel 1', 300, 380, (2, 2)); new('tick', 'float', 300, 410, (2, 1))
new('split', 't f f', 300, 440, (1, 2)); new('step', 'expr int(($f1 + 12000.5) / 120.) - 100', 300, 470, (1, 1), 260)
new('fresh', 'change -1', 300, 500, (1, 3)); new('ontime', 'if $i1 >= 0 && $f2 - $i1 * 120. < 40. then $i1', 300, 530, (2, 1), 300)
new('hit', 't i i', 300, 560, (1, 2)); new('wrap', '% 1024', 300, 590, (2, 1)); new('table', 'coll', 300, 620, (1, 4))
new('each', 'zl iter 3', 300, 650, (2, 2)); new('none', 'route 0', 300, 680, (2, 2)); new('parts', 'unpack 0 0 0.', 300, 710, (1, 3))
new('ms', '* 125.', 420, 740, (2, 1)); new('six', 'expr 15000. / $f1', 420, 650, (1, 1)); new('wait', 'pipe 0 0 0.', 300, 770, (3, 2)); new('make', 'makenote 100 20', 300, 800, (3, 2)); new('out', 'noteout', 300, 830, (3, 0))
wire('loaded', 'start'); wire('start', 'one', 0); wire('one', 'metro'); wire('metro', 'transport')
wire('transport', 'tick', 7, 1); wire('transport', 'state', 6); wire('transport', 'six', 4)
wire('state', 'ison', 0); wire('ison', 'tick', 0); wire('tick', 'split')
wire('split', 'ontime', 1, 1); wire('split', 'step', 0); wire('step', 'fresh'); wire('fresh', 'ontime'); wire('ontime', 'hit')
wire('hit', 'wrap', 0); wire('wrap', 'table'); wire('table', 'each'); wire('each', 'none'); wire('none', 'parts', 1)
wire('parts', 'ms', 2); wire('ms', 'wait', 0, 2); wire('six', 'ms', 0, 1); wire('parts', 'wait', 1, 1); wire('parts', 'wait', 0, 0)
wire('wait', 'make', 0, 0); wire('wait', 'make', 1, 1); wire('make', 'out', 0, 0); wire('make', 'out', 1, 1)
# stop: forget the last sixteenth and everything still waiting
new('stopchg', 'change', 480, 380, (1, 3)); new('isoff', 'sel 0', 480, 410, (2, 2)); new('halt', 't b b b b', 480, 440, (1, 4))
msg('again', 'set -1', 480, 500); msg('clear', 'clear', 560, 500); msg('hush', 'stop', 640, 500); msg('off', 'pos -1', 720, 500)
wire('state', 'stopchg', 1); wire('stopchg', 'isoff'); wire('isoff', 'halt')
for o, m in enumerate(['off', 'hush', 'clear', 'again']): wire('halt', m, o)
wire('again', 'fresh'); wire('clear', 'wait'); wire('hush', 'make')
# notes played into the track pass through
new('min', 'midiin', 20, 800, (1, 1), 60); new('mout', 'midiout', 20, 830, (1, 1), 60); wire('min', 'mout')
# script and UI
new('js', 'js dvd.map.js', 720, 620, (1, 4), 200); new('pospre', 'prepend pos', 720, 560); new('later', 'deferlow', 720, 590)
wire('hit', 'pospre', 1); wire('pospre', 'later'); wire('off', 'later'); wire('later', 'js'); wire('js', 'table', 1)
msg('init', 'init', 20, 290); wire('start', 'init', 1); wire('init', 'js')
add('web', 'jweb', rect=(20, 20, 1064, 169), io=(1, 1), varname='dvd_map_ui', presentation=1, presentation_rect=[0, 0, 1064, 169], rendermode=0)
wire('js', 'web', 2); wire('js', 'web', 3); wire('web', 'js')
new('route', 'route ' + ' '.join(k for k, _, _ in SPEC), 20, 900, (1, len(SPEC)+1), 1200); wire('js', 'route', 0)
params = {}
for i, (k, (lo, hi, ini, whole), name) in enumerate(SPEC):
    x, y = 20 + i % 9 * 140, 940 + i // 9 * 100
    a = {'parameter_longname': name, 'parameter_shortname': name[:10], 'parameter_type': 2 if k in ENUM else 1 if whole and hi <= 127 else 0, 'parameter_mmin': lo, 'parameter_mmax': hi, 'parameter_initial': [ini], 'parameter_initial_enable': 1, 'parameter_unitstyle': 0 if whole else 1, 'parameter_order': i}
    if k in ENUM: a['parameter_enum'] = ENUM[k]
    menu = k in ENUM
    add(k, 'live.menu' if menu else 'live.numbox', None, (x, y, 100, 15), (1, 3 if menu else 2), varname=k, parameter_enable=1, saved_attribute_attributes={'valueof': a})
    new(k+'pre', 'prepend state '+k, x, y+30, w=120)
    wire('route', k, i); wire(k, k+'pre'); wire(k+'pre', 'js'); wire('loaded', k); params[k] = [name, name[:10], 0]
add('info', 'comment', 'dvd.map: genre maps for dvd.drum. Song position -> coll -> notes 36 to 47. Script fills the coll, native objects play it.', (20, 1400, 900, 22), (1, 0))

patch = {'patcher': {'fileversion': 1, 'appversion': {'major': 8, 'minor': 6, 'revision': 0, 'architecture': 'x64', 'modernui': 1}, 'classnamespace': 'box', 'rect': [40, 80, 1300, 900], 'openinpresentation': 1, 'default_fontsize': 12.0, 'default_fontname': 'Arial', 'gridsize': [15.0, 15.0], 'devicewidth': 1064.0, 'title': 'dvd.map', 'boxes': boxes, 'lines': lines, 'parameters': params,
    'dependency_cache': [{'name': 'dvd.map.js', 'bootpath': '.', 'type': 'TEXT', 'implicit': 1}], 'autosave': 0}}
for l in lines:  # every cord must fit its objects
    (a, ao), (b, bi) = l['patchline']['source'], l['patchline']['destination']
    assert ao < IO[a][1] and bi < IO[b][0], (a, ao, b, bi)
body = json.dumps(patch, indent=1).encode() + b'\0'
(OUT/'dvd.map.amxd').write_bytes(b'ampf' + struct.pack('<I', 4) + b'mmmm' + b'meta' + struct.pack('<II', 4, 0) + b'ptch' + struct.pack('<I', len(body)) + body)
print('built', [(f.name, f.stat().st_size) for f in sorted(OUT.iterdir())], len(SPEC), 'controls')
