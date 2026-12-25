from pathlib import Path
root=Path(__file__).resolve().parents[2]
s=(root/'prototypes/full-device/index.html').read_text(encoding='utf8')
a=s.index('/* Browser audio sketch.');b=s.index('const glyphs=',a)
s=s[:a]+'''const Native={ready:false,applying:false,backend:window.__JUCE__?.backend,send(event){if(this.backend)this.backend.emitEvent('mdCommand',event);},push(){}};
const ProtoAudio={stop(){Native.send({type:'panic'});},get master(){return null;}};
'''+s[b:]
s=s.replace('M4L-Zielarchitektur; hier als Browser-Hörmodell.','Native VST3-Entwicklungsfassung · MIDI 36–51 oder Pads spielen.')
s=s.replace('16 VOICE / INSTRUMENT STUDY','16 VOICE / NATIVE VST3')
s=s.replace('</style>',(root/'native/UI/palette.css').read_text(encoding='utf8')+(root/'native/UI/dvd-blue.css').read_text(encoding='utf8')+'</style>',1)
s=s.replace('nach dem Stimmenmix','Analog pro Stimme · Color im Master')
s=s.replace('<button class="flat-button" id="reset">','<button class="flat-button life-button" id="living" title="Alle 16 Pads: DNA an, Depth 42 %, Decay 35 %, Drift 25 %, Analog 55 %. Andere Einstellungen bleiben erhalten.">LIVING KIT</button><button class="flat-button" id="reset">',1)
s=s.replace('<div class="voice-meta">','<div class="library"><button class="flat-button" id="folder" title="Ordner auswählen, dann FILL 16 drücken">FOLDER…</button><select id="fill-mode" aria-label="Art der Ordnerbefüllung"><option value="match">Match voices</option><option value="random">Random</option></select><button class="flat-button" id="fill-folder" title="Aus dem zuletzt gewählten Ordner ein neues Kit laden; belegte Pads werden ersetzt">FILL 16</button><button class="flat-button" id="cancel-folder" hidden>STOP</button></div><span class="library-info" id="folder-info">Kein Ordner gewählt</span><div class="voice-meta">',1)
s=s.replace("drive:3,mix:.22,output:-3}","drive:3,mix:.22,output:-3,analog:.35}")
s=s.replace("[['mix','Mix',0,1,.01],['output','Output',-24,0,.5]]","[['mix','Mix',0,1,.01],['output','Output',-24,0,.5],['analog','Analog',0,1,.01]]")
s=s.replace("for(const key of ['mix','output'])","for(const key of ['mix','output','analog'])")
s=s.replace("key==='mix'?Math.round(app.color.mix*100)+' %':app.color.output+' dB'","key!=='output'?Math.round(app.color[key]*100)+' %':app.color.output+' dB'")
s=s.replace("app.color[key]+' '","Number(app.color[key].toFixed(2))+' '")
s=s.replace("app.color.output+' dB'","Number(app.color.output.toFixed(1))+' dB'")
s=s.replace("showGuide();render();", "$('#living').onclick=()=>Native.send({type:'life'});$('#folder').onclick=()=>Native.send({type:'folder',mode:$('#fill-mode').value});$('#fill-folder').onclick=()=>Native.send({type:'fillFolder',mode:$('#fill-mode').value});$('#cancel-folder').onclick=()=>Native.send({type:'cancelFolder'});showGuide();render();",1)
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
let single=false;
function performanceState(snapshot){
 single=!!snapshot.single;
 $('#machine').classList.toggle('single',single);
 $('h2').textContent=single?'dvd.sampler':'dvd.machine';
 $('.edition').textContent=single?'SINGLE / C3 = MIDI 60':'16 VOICES / MIDI 36–51';
 if(single){app.selected=0;$('#living').textContent='LIVING';$('#selected-info').textContent='C3 · '+pads[0].source.name}
}
app.host=false;
window.addEventListener('dragover',e=>{if(e.dataTransfer.types.includes('Files'))e.preventDefault()});
window.addEventListener('drop',e=>{
 e.preventDefault();
 const file=e.dataTransfer.files[0],pad=app.selected;
 if(!file||file.size>20971520){status('Audio bis 20 MB auswählen');return}
 const reader=new FileReader();
 reader.onload=()=>Native.send({type:'drop',name:file.name,pad,audio:reader.result.split(',')[1]});
 reader.readAsDataURL(file);
});
const nativeKeys=['depth','memory','decay','accent','drift','pitch','length','start','level','dna','mutationOn','perhit','muted'];
Native.push=()=>Native.send({type:'state',state:{pads:pads.map(p=>Object.fromEntries([...nativeKeys.map(k=>[k,p[k]]),['slots',p.slots],['steps',p.steps]])),bpm:app.bpm,swing:app.swing,seed:app.seed,host:app.host,color:app.color}});
$('#fill-mode').onchange=()=>Native.send({type:'folderMode',mode:$('#fill-mode').value});
$('#host-sync').onchange=e=>{app.host=e.target.checked;Native.push();};
document.querySelector('[data-global=analog] input').title='Pro Stimme: leichte Verstimmung, Anschlag-, Filter- und Sättigungsunterschiede. Wirkt mit DNA und Depth, ab dem nächsten Schlag. 0 % schaltet diesen Anteil aus.';
document.querySelectorAll('.module input').forEach((input,i)=>input.title=['Stärke der kontinuierlichen Gain-, Decay- und Drift-Variation. Auch bei gleichbleibender MIDI-Velocity.','Erholung der Stimme zwischen Schlägen in ms. Dichte Folgen verändern Anschlag und Hüllkurve.','Streuung der Hüllkurve pro Schlag; die absolute Länge steht unter SOURCE.','Zusätzlicher Akzent für MIDI-Velocity ab 100.','Zusammenhängende Schwankungen in Stimmung und Decay. Seed Reset startet dieselbe Folge neu.'][i]);
if(Native.backend){Native.backend.addEventListener('mdState',snapshot=>{
 Native.applying=true;Native.ready=true;
 try{snapshot.pads.forEach((v,i)=>{const p=pads[i];for(const k of nativeKeys)if(k in v)p[k]=v[k];p.slots=v.slots;p.steps=v.steps;p.source={name:v.name,data:Float32Array.from(v.wave||[0,0]),sr:44100};});
 app.bpm=snapshot.bpm;app.swing=snapshot.swing;app.seed=snapshot.seed;app.host=!!snapshot.host;app.playing=!!snapshot.playing;app.color=snapshot.color;
 render();performanceState(snapshot);$('#host-sync').checked=app.host;$('#bpm').disabled=app.host;if(app.host)$('#bpm').value=Number(snapshot.tempo.toFixed(1));$('#audio-state').textContent='Native audio';$('#status').textContent=snapshot.status;$('#hit-info').textContent='Native engine · '+snapshot.triggers+' triggers';
 $('#fill-mode').value=snapshot.fillMode||'match';$('#folder-info').textContent=snapshot.folder||'Kein Ordner gewählt';$('#folder-info').title=snapshot.status;for(const id of ['folder','fill-folder','load'])$('#'+id).disabled=!!snapshot.kitBusy;$('#cancel-folder').hidden=!snapshot.kitBusy;
 document.querySelectorAll('.step').forEach((b,i)=>b.classList.toggle('current',app.playing&&i===snapshot.step));
 }finally{Native.applying=false;}
 });Native.send({type:'ready'});
}else{status('Diese Oberfläche gehört in das VST3-Plugin. Keine native Verbindung.');}
'''
s=s.replace('showGuide();render();', 'showGuide();render();'+bridge,1)
s=s.replace('</style>',(root/'native/UI/performance.css').read_text(encoding='utf8')+'</style>')
s=s.replace('Native.applying=true;Native.ready=true;', 'Native.applying=true;Native.ready=true;')
s=s.replace("app.selected=i;render();playPad(i);","app.selected=single?0:i;render();playPad(i);").replace("e.preventDefault();toggle();","e.preventDefault();if(single)playPad(0);else toggle();")
s=s.replace("25,2000,5","25,10000,5")
s=s.replace('</html>', '''<button onclick="location.href='/'" style="position:fixed;bottom:5px;right:10px;z-index:9999">← PLAY</button></html>''').replace('dvd.sample.grp','dvd.machine')
s=s.replace("'Comb','Ratchet']","'Comb','Ratchet','Burn','Fold','Scratch','Laser','Buffer','Skip','Rot','Melt','Bleed','Error','Seek','Ghost','Fragment','Spindle','Layer','Rewrite','Eject','12-bit']")
s=s.replace('</html>','<script>'+(root/'native/UI/help.js').read_text(encoding='utf-8-sig')+'</script></html>')
s=s.replace('</style>',(root/'native/UI/pattern.css').read_text(encoding='utf8')+'</style>')
s=s.replace('#7fa3ae','#000000').replace('#e65f1c','#aa0000')
import runpy
runpy.run_path(str(root/'native/tools/hardware.py'))
(root/'native/UI/index.html').write_text(s,encoding='utf8')
import re
for name in ('index','sampler','machine'): # macOS has no Consolas; without a fallback it shows Times
    page=root/f'native/UI/{name}.html'
    t=page.read_text(encoding='utf8').replace("'Consolas',monospace","Consolas,monospace")
    page.write_text(re.sub(r"Consolas(?!,Menlo)(,monospace)?","Consolas,Menlo,monospace",t),encoding='utf8')
print('Embedded UI built; Web Audio backend removed')
