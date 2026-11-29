autowatch = 0;
inlets = 1; outlets = 3;
include('dna-core.js');
var voice=new MachineDNA.Voice(1);
var midi=new MachineDNA.Midi(voice,function(b){outlet(0,b);},function(r){outlet(1,'hit',r.decay);outlet(2,'hit',r.hits,r.velocity,r.memory,r.drift);},function(){return Date.now();});
function msg_int(b){midi.byte(b);}
function preset(v){voice.preset=MachineDNA.clamp(Math.floor(v),0,6);voice.reset();}
function amount(v){voice.amount=MachineDNA.clamp(Number(v),0,1);}
function accent(v){voice.accent=MachineDNA.clamp(Number(v),0,1);}
function threshold(v){voice.threshold=MachineDNA.clamp(Math.floor(v),1,127);}
function note(v){midi.note=MachineDNA.clamp(Math.floor(v),-1,127);}
function channel(v){midi.channel=MachineDNA.clamp(Math.floor(v),0,16);}
function seed(v){voice.seed(v);}
function reset(){voice.reset();}
function bypass(v){midi.bypass=!!v;outlet(1,'bypass',v);}

// UI values are physical recovery time and normalized variation depths, not an absolute sample envelope.
function memory(v){if(isFinite(Number(v)))voice.recoveryOverride=MachineDNA.clamp(Number(v),20,1000);}
function decay(v){if(isFinite(Number(v)))voice.decayOverride=MachineDNA.clamp(Number(v),0,1);}
function drift(v){if(isFinite(Number(v)))voice.driftOverride=MachineDNA.clamp(Number(v),0,1);}
