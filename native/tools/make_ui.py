from pathlib import Path
root=Path(__file__).resolve().parents[2]
s=(root/'prototypes/full-device/index.html').read_text(encoding='utf8')
a=s.index('/* Browser audio sketch.');b=s.index('const glyphs=',a)
s=s[:a]+'''const Native={ready:false,applying:false,backend:window.__JUCE__?.backend,send(event){if(this.backend)this.backend.emitEvent('mdCommand',event);},push(){}};
const ProtoAudio={stop(){Native.send({type:'panic'});},get master(){return null;}};
'''+s[b:]
s=s.replace('M4L-Zielarchitektur; hier als Browser-Hörmodell.','Native VST3-Entwicklungsfassung · MIDI 36–51 oder Pads spielen.')
s=s.replace('16 VOICE / INSTRUMENT STUDY','16 VOICE / NATIVE VST3')
s=s.replace('<label>SWING','<label><input id="host-sync" type="checkbox">HOST SYNC</label><label>SWING',1)
s=s.replace('Eigenes Samples','Eigene Samples').replace('Eigene Samples werden nur lokal geladen.','Native Audio-Engine wird verbunden …')
s=s.replace('function render(){const p=', 'function render(){if(Native.ready&&!Native.applying)Native.push();const p=',1)
s=s.replace("async function playPad(i,velocity=105){try{", "async function playPad(i,velocity=105){Native.send({type:'trigger',pad:i,velocity});flash(i);return;try{",1)
s=s.replace("function stop(){app.request++;", "function stop(){Native.send({type:'panic'});app.host=false;app.request++;",1)
s=s.replace("async function toggle(){if(app.playing)", "async function toggle(){Native.send({type:'transport',value:!app.playing});return;if(app.playing)",1)
s=s.replace("$('#reset').onclick=()=>{stop();pads.forEach(p=>p.voice=null);status('Seed, Memory und Drift aller 16 Stimmen zurückgesetzt.');};", "$('#reset').onclick=()=>Native.send({type:'reset'});")
s=s.replace("$('#load').onclick=()=>$('#file').click();", "$('#load').onclick=()=>Native.send({type:'load',pad:app.selected});")
s=s.replace("source:sample(kinds[k],id>=8?1:0)","source:{data:new Float32Array(512),sr:44100,name:'Connecting …'}")
bridge='''
app.host=false;
const nativeKeys=['depth','memory','decay','accent','drift','pitch','length','start','level','dna','mutationOn','perhit','muted'];
Native.push=()=>Native.send({type:'state',state:{pads:pads.map(p=>Object.fromEntries([...nativeKeys.map(k=>[k,p[k]]),['slots',p.slots],['steps',p.steps]])),bpm:app.bpm,swing:app.swing,seed:app.seed,host:app.host,color:app.color}});
$('#host-sync').onchange=e=>{app.host=e.target.checked;Native.push();};
if(Native.backend){Native.backend.addEventListener('mdState',snapshot=>{
 Native.applying=true;Native.ready=true;
 try{snapshot.pads.forEach((v,i)=>{const p=pads[i];for(const k of nativeKeys)if(k in v)p[k]=v[k];p.slots=v.slots;p.steps=v.steps;p.source={name:v.name,data:Float32Array.from(v.wave||[0,0]),sr:44100};});
 app.bpm=snapshot.bpm;app.swing=snapshot.swing;app.seed=snapshot.seed;app.host=!!snapshot.host;app.playing=!!snapshot.playing;app.color=snapshot.color;
 render();$('#host-sync').checked=app.host;$('#bpm').disabled=app.host;if(app.host)$('#bpm').value=Number(snapshot.tempo.toFixed(1));$('#audio-state').textContent='Native audio';$('#status').textContent=snapshot.status;$('#hit-info').textContent='Native engine · '+snapshot.triggers+' triggers';
 document.querySelectorAll('.step').forEach((b,i)=>b.classList.toggle('current',app.playing&&i===snapshot.step));
 }finally{Native.applying=false;}
 });Native.send({type:'ready'});
}else{status('Diese Oberfläche gehört in das VST3-Plugin. Keine native Verbindung.');}
'''
s=s.replace('showGuide();render();', 'showGuide();render();'+bridge,1)
(root/'native/UI/index.html').write_text(s,encoding='utf8')
print('Embedded UI built; Web Audio backend removed')
