from pathlib import Path
root=Path(__file__).resolve().parents[2]
ui=root/'native/UI'
for name in ['sampler','machine']:
    s=(root/f'prototypes/hardware06/dvd.{name}.html').read_text(encoding='utf8')
    def splice(a,b,new):
        global s
        start=s.index(a)
        s=s[:start]+new+'\n'+s[s.index(b,start):]
    splice('function stop(){','const colors=',"""function stop(){send('panic')}
function hit(v,i=0,velocity=vel){
 if(!ready)return;
 flush();if(group)flash(pad);
 send('hit',{slice:i,velocity});mark('#pads',v.mode===0?Math.floor(velocity/8):i-page*16);
}""")
    splice("$('#load').onclick","window.onkeydown","""$('#load').onclick=()=>send('load');
window.ondragover=window.ondrop=e=>e.preventDefault();""")
    splice('let access;','function recall',"""$('#midi').onclick=()=>location.href='/advanced';""")
    splice('const types=','function flash',"""const types=['Off','Elastic','Microloop','Pitch drop','Punch','Bit dust','Phase FM','Ring','Reverse','Comb','Ratchet','Burn','Fold'];
const params=types.map(()=>['Char','Mix']);""")
    s=s.replace('][t];','][t%6];').replace("num(i)+'</button><div class=screen>","'ABC'[i]+'</button><div class=screen>")
    s=s.replace('01 → 02 → 03','<label><input id=per type=checkbox> PER HIT</label>').replace('>MIDI</button>','>More ↗</button>').replace('PLAY STUDY','PLAY').replace('HARDWARE STUDY','VST3   /   0.6')
    s=s.replace('Drop a sample anywhere · Space plays the selection','Drop audio on waveform or pad · Space plays')
    s=s.replace("['Warp',.25,3,1]","['Warp',.25,4,1]").replace('cuts.length<64','cuts.length<16').replace('p.cuts.length<65','p.cuts.length<17')
    s=s.replace("p=kit[i];page","flush();p=kit[i];send('focus');page").replace("pad=i;flush();","flush();pad=i;")
    s=s.replace('function recall(i){','function recall(i){send("recall",{slot:i+1});').replace("$('#live').onclick=()=>{","$('#live').onclick=()=>{send('recall',{slot:0});send('xy',{x:.5,y:.5});")
    s=s.replace("p.run=false;if($('#rec').checked)","p.run=false;send('recall',{slot:0});if($('#rec').checked)").replace('record=p;p.takes','record=p;send("record",{slot:p.take+1});p.takes').replace('[p.x,p.y]=pos(e)','[p.x,p.y]=pos(e);send("xy",{x:p.x,y:p.y})').replace('record.run=true;',"""send('finish');record.run=true;""")
    s=s.replace('v.run&&a.length','false&&v.run&&a.length').replace('voices.forEach(mod);wave();','wave();')
    s=s.replace('p.data.length/p.sr','(p.duration||p.data.length/p.sr)').replace('p.sr*.005','(p.data.length/(p.duration||2))*.005').replace('.055*p.sr/d.length','.055/(p.duration||2)')
    s=s.replace('render();requestAnimationFrame(frame);',(ui/'hardware.js').read_text(encoding='utf8')+'\nrender();requestAnimationFrame(frame);')
    s=s.replace('</style>',(ui/'hardware.css').read_text(encoding='utf8')+'</style>').replace('</header>', '</header>'+(ui/'fill.html').read_text(encoding='utf8'))
    s=s.replace("label+'<br><small>'","'<span>'+label+'</span><br><small>'").replace('b.onclick=()=>{zone=i;',"""b.title=label+' · '+p.bounds[i]+'–'+(p.bounds[i+1]-1);b.onclick=()=>{zone=i;""")
    s=s.replace('max-width:980px','max-width:1px').replace('max-width:1160px','max-width:1px').replace('max-width:650px','max-width:1px')
    s=s.replace("(a.length/60).toFixed(2)+' s'","((p.savedLengths[p.take]||0)/32).toFixed(2)+' beats'")
    s=s.replace("p.mode=i;p.pick","p.mode=i;if(i===1)reslice();p.pick")
    s=s.replace("page=0;strike(vel);render();hit(p,p.pick)","page=0;strike(vel);if(latest)syncPad();render();hit(p,p.pick)")
    s=s.replace("$('#sliders').append(l)})","$('#sliders').append(l)});velocityGraph()")
    s=s.replace("p.slots[i][0]=e.target.selectedIndex;","p.slots[i][0]=e.target.selectedIndex;if(p.slots[i][0]){p.slots[i][3]=true;if(!p.slots[i][2])p.slots[i][2]=35;}")
    s=s.replace("$('#hear').onclick=()=>hit", "$('#hear').onclick=()=>{p.zoned=true;decorate();flush();previewZone()};function previewZone(){return hit").replace("p.bounds[zone+1]-1)/2));","p.bounds[zone+1]-1)/2))}")
    splice('function cache()', 'function wave()', """function cache(){peaks=Array.from({length:1800},(_,i)=>{let j=2*Math.floor(i*p.data.length/3600);return [p.data[j],p.data[j+1]]})}""")
    s=s.replace("n=Math.max(1,Math.floor((p.data.length/(p.duration||2))*.005))","n=2")
    s=s.replace("function reslice(){","function reslice(){p.custom=true;")
    s=s.replace("e.target.tagName==='SELECT'", "e.target.tagName==='SELECT'||e.target.type==='number'")
    s=s.replace("function stop(){send('panic')}","function stop(){send('silence')}")

    splice(" let [c,w,h]=canvas(xy);"," $('#motion').textContent", " drawTouch();let a=p.takes[p.take];")
    s=s.replace("latest=s;drawFill(s);","latest=s;drawFill(s);library(s);")
    s=s.replace("</style>",(ui/"cobalt.css").read_text(encoding="utf8")+"</style>")
    s=s.replace("backend.addEventListener('mdState',sync);",(ui/"cobalt.js").read_text(encoding="utf8")+"\nbackend.addEventListener('mdState',sync);")
    s=s.replace("PLAY   •   06","PLAY   /   06.1").replace("VST3   /   0.6","VST3   /   0.6.1")
    s=s.replace("group?990:1070","group?1010:1080")
    s=s.replace("$('#stop').onclick=stop","$('#stop').onclick=()=>send('panic')")
    s=s.replace("'Burn','Fold']","'Burn','Fold','Scratch','Laser','Buffer','Skip','Rot','Melt','Bleed','Error','Seek','Ghost','Fragment','Spindle','Layer','Rewrite','Eject','12-bit']")
    s=s.replace("latest=s;drawFill(s);library(s);","latest=s;drawFill(s);library(s);updateStudio(s);")
    s=s.replace("backend.addEventListener('mdState',sync);",(ui/"studio.js").read_text(encoding="utf8")+"\nbackend.addEventListener('mdState',sync);")
    s=s.replace("</style>",(ui/"studio.css").read_text(encoding="utf8")+"</style>").replace("VST3   /   0.6.1","VST3   /   0.9")
    splice("function recall(i){","buttons('#takes'", """function recall(i){
 endTake();p.take=i;p.run=!!p.savedLengths[i];p.t0=performance.now();send('recall',{slot:p.run?i+1:0});takes()
}""")
    splice("xy.onpointerdown=e=>","xy.onpointermove=e=>","")
    splice("xy.onlostpointercapture=","function frame(t)","")
    splice(" for(let v of [solo,...kit])"," drawTouch();", """ if(record){let a=record.takes[record.take];if(a.length<1500)a.push([record.x,record.y])}
 animateSlots(t);""")
    s=s.replace("p.run&&a.length?'PLAY':'TAKE'","p.run?'PLAY':p.savedLengths[p.take]?'SAVED':'TAKE'")
    s=s.replace("b.classList.toggle('on',i===p.take)","b.classList.toggle('on',i===p.take);b.classList.toggle('playing',i+1===a.active)")
    s=s.replace("function fit(){document.querySelector('main').style.zoom=Math.min(1,innerWidth/1280,innerHeight/(group?1010:1080))}","function fit(){const m=$('main');m.style.zoom=1;m.style.zoom=Math.min(1,innerWidth/1250,innerHeight/(m.offsetHeight+12))}")
    s=s.replace("const sig=JSON.stringify([pad,{...a,point:0,velocity:0}])","const sig=JSON.stringify([pad,{...a,point:0,velocity:0,trail:0,shown:0}])")
    for old,new in zip(['#ff783421','#91b6d2','#435266','#ff9654','#a0d4ea','#ff864a','#597084'],['#1739ae0b','#344771','#8f9db8','#1734a2','#7787ae','#e65224','#6171a4']):
        s=s.replace(old,new)
    s=s.replace('render();requestAnimationFrame(frame);','render();fit();requestAnimationFrame(frame);')
    s=s.replace("backend.addEventListener('mdState',sync);",(ui/"variations.js").read_text(encoding="utf8")+"\n"+(ui/"master.js").read_text(encoding="utf8")+"\nbackend.addEventListener('mdState',sync);")
    s=s.replace("</style>",(ui/"master.css").read_text(encoding="utf8")+"</style>").replace("textContent='0.9'","textContent='1.2'")
    s=s.replace("latest=s;drawFill(s);","latest=s;syncMaster(s);drawFill(s);").replace("mark('#pages',index);","changeLab(index);mark('#pages',index);")
    (ui/f'{name}.html').write_text(s,encoding='utf8')
