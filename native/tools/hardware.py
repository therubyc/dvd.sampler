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
window.ondragover=window.ondrop=e=>{e.preventDefault();msg('Use Load sample to import audio')};""")
    splice('let access;','function recall',"""$('#midi').onclick=()=>location.href='/advanced';""")
    splice('const types=','function flash',"""const types=['Off','Elastic','Microloop','Pitch drop','Punch','Bit dust','Phase FM','Ring','Reverse','Comb','Ratchet','Burn','Fold'];
const params=types.map(()=>['Char','Mix']);""")
    s=s.replace('][t];','][t%6];').replace("num(i)+'</button><div class=screen>","'ABC'[i]+'</button><div class=screen>")
    s=s.replace('01 → 02 → 03','<label><input id=per type=checkbox> PER HIT</label>').replace('>MIDI</button>','>More ↗</button>').replace('PLAY STUDY','PLAY').replace('HARDWARE STUDY','VST3   /   0.6')
    s=s.replace('Drop a sample anywhere · Space plays the selection','Space plays · More opens the full editor')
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

    (ui/f'{name}.html').write_text(s,encoding='utf8')
