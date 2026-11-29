/* Machine DNA v0.2: jweb controls -> native Live parameters -> engine and both views. */
autowatch=0;inlets=1;outlets=6;
include('dna-core.js');
var defs={preset:[0,6,0,1],amount:[0,1,0.18,0],memory:[20,1000,380,0],decay:[0,1,0.16,0],accent:[0,1,0.08,0],drift:[0,1,0.05,0],seed:[1,16777215,4287,1],bypass:[0,1,0,1],note:[-1,127,36,1],channel:[0,16,0,1],threshold:[1,127,100,1],mapping:[0,1,0,1]};
var values={},lastStatus='Decay nicht verbunden. Auto / Auswahl benutzen.';
for(var key in defs)if(defs.hasOwnProperty(key))values[key]=defs[key][2];
function clean(name,v){if(!defs.hasOwnProperty(name)||!isFinite(Number(v)))return null;var d=defs[name],n=Math.max(d[0],Math.min(d[1],Number(v)));return d[3]?Math.round(n):n;}
function control(name,v){
var n=clean(name,v);if(n===null)return;
// Preset-derived values change only on an explicit UI choice, never while restoring a Set.
if(name==='preset'){
var p=MachineDNA.presets[n];outlet(0,'memory',p.recovery);outlet(0,'decay',p.decay);outlet(0,'drift',p.drift);
}
outlet(0,name,n);
}
function state(name,v){var n=clean(name,v);if(n===null)return;values[name]=n;
if(name==='mapping')outlet(4,'enable',n);else outlet(1,name,n);
outlet(2,'state',name,n);
}
function ready(){for(var k in values)if(values.hasOwnProperty(k))outlet(2,'state',k,values[k]);outlet(2,'diag',lastStatus);}
function diag(){lastStatus=arrayfromargs(arguments).join(' ');outlet(2,'diag',lastStatus);}
function action(a){
if(a==='reset'){outlet(1,'reset');outlet(2,'diag','Seed / Trigger-Memory / Drift zurueckgesetzt.');}
else if(a==='auto'||a==='selected'||a==='scan')outlet(4,a);
else if(a==='unmap'){outlet(4,'clear');outlet(0,'mapping',0);}
else if(a==='editor')outlet(5,'open');
else if(a==='save')outlet(2,'diag','Einstellungen werden mit dem Live-Set gespeichert.');
}
function init(){
var path=this.patcher.filepath.replace(/\\/g,'/'),slash=path.lastIndexOf('/');
if(slash<0){diag('UI-Dateipfad nicht verfuegbar. Gesamten Device-Ordner entpacken.');return;}
outlet(3,'readfile',path.substring(0,slash+1)+'ui.html');
}

function anything(){} // Ignore jweb URL/title metadata.
