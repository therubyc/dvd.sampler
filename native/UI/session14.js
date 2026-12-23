// 1.4 — front panel, kit electronics and two independent modulation sources.
const panel14=(id,html)=>{ $('article').insertAdjacentHTML('beforebegin','<section hidden id="'+id+'">'+html+'</section>');return $('#'+id) };
const control14=(key,value,id=pad)=>send('control',{key,value,pad:id});
const read14=[],watch14=(fn)=>read14.push(fn);
const sel14=(list)=>list.map((v,i)=>'<option value="'+i+'">'+v+'</option>').join('');
const quick14=panel14('quick14','<select id=qStyle></select><select id=qVCF></select><button id=fixed14>Fixed</button><button id=norm14>Norm</button><button id=map14>↗ Map</button>');
$('#voicePanel').insertAdjacentHTML('beforeend','<section id=timing14><button id=fixedSound>Fixed</button><b id=times14></b><small id=timingTip></small></section>');
$('#fixedSound').onclick=()=>$('#fixed14').click();
$('#fixedSound').title='Fixed overrides Gate, random short hits and loops. Turn off to restore them.';
watch14(a=>{
 $('#fixedSound').classList.toggle('on',!!a.Fixed);
 $('#times14').textContent=a.Fixed||a.Gate===1?'HOLD '+Math.round(a.length)+' ms  +  RELEASE '+Math.round(a.Release)+' ms':a.Gate===2?'MIDI GATE / RELEASE ON NOTE OFF':'CLASSIC / DECAY';
 $('#timingTip').textContent=a.Fixed?'Fixed overrides Gate, Loop and Short Hits. Ends at sample boundary.':'Enable Fixed to retrigger the same duration at different start points.';
});
const kit14=panel14('kit14',`
<div class=row><b>01 / MASTER COLOUR</b><div id=colours14></div><span class=push>BUS</span><select id=mode14><option>Tape</option><option>Sampler</option><option>Clean</option></select></div>
<div class=rack14><canvas id=scope14 width=920 height=320></canvas><div id=tones14></div></div>
<div class=row><b>02 / MACHINE DNA</b><span class=push>Shared supply · clock · recovery</span></div>
<div id=shared14></div>
<div class=row><b>03 / LEVELS</b><button id=allNorm>Norm all</button><button id=offNorm>Raw all</button><span class=push id=meterName></span></div>
<div id=mixer14></div>`);
$('#shared14').append($('#circuit'));
const map14=panel14('mapping14',`
<div class=row><b id=mapName></b><button id=play14>▶ Trigger</button><button id=stab14>Chord stab</button><span class=push>Routing presets</span><div id=mods14></div></div>
<div class=row><b>01 / CURVE</b><div id=lanes14><button class=on>A</button><button>B</button></div><select id=bars14>${sel14(['¼ bar','½ bar','1 bar','2 bars','4 bars'])}</select><select id=steps14>${sel14(['Smooth','Steps'])}</select><span id=bend14></span><span class=push>Draw on grid · double-click to clear</span></div>
<canvas id=curve14 width=2304 height=448></canvas>
<div class=row><b>02 / DRIFT</b><span>Every</span><input id=period14 type=number min=1 max=32><span>hits</span><output id=drift14></output><span class=push>Start · pitch · hold latch on trigger</span></div>
<div id=depths14></div><div class=row id=foot14><b>± DEPTH</b><span>Double-click a slider to unmap</span><span class=push id=mapTip></span></div>`);
function link14(el,key,tip){
 el.title=tip;el.onchange=()=>control14(key,+el.value);
 watch14(a=>{if(document.activeElement!==el)el.value=Math.round(a[key])})
}
function slider14(parent,label,key,min,max,base,fmt,get,put,tip){
 const el=document.createElement('label');
 el.title=tip||label;el.innerHTML='<span>'+label+'</span><output></output><input type=range>';
 const input=el.lastChild;input.min=min;input.max=max;input.step=key==='length'||key==='Freq'?1:(max-min)/1000;
 const show=v=>{el.children[1].value=fmt(v);input.value=v};
 input.oninput=()=>{show(+input.value);(put||control14)(key,+input.value)};
 input.oncontextmenu=e=>{
   e.preventDefault();if(el.querySelector('input[type=number]'))return;
   const field=document.createElement('input');field.type='number';field.step='any';field.value=input.value;
   field.min=min;field.max=max;field.title=label+' / '+min+' … '+max;
   input.hidden=true;el.append(field);
   field.onkeydown=ev=>{ev.stopPropagation();if(ev.key==='Enter')field.blur();if(ev.key==='Escape'){field.value='';field.blur()}};
   field.onblur=()=>{if(Number.isFinite(field.valueAsNumber)){input.value=field.value;input.oninput()}field.remove();input.hidden=false};
   field.focus();field.select()
 };
 input.ondblclick=()=>{input.value=base;input.oninput()};
 watch14((a,s)=>{if(!input.matches(':active'))show(get?get(s):a[key])});
 parent.append(el);return el
}
const pct14=x=>Math.round(x*100)+'%', db14=x=>x.toFixed(1)+' dB',hz14=x=>Math.round(x)+' Hz';
const signed14=x=>(x>0?'+':'')+pct14(x);
for(let key of ['Style','VCF']){
 const el=$('#q'+key);el.innerHTML=sel14(menu13[key]);link14(el,key,tips13[key])
}
for(const [k,n,m,d,fmt] of [['Condition','Condition',1,.2,pct14],['Freq','Cutoff',20000,7500,hz14],['Sweep','Env',7,1.6,x=>x.toFixed(1)],['length','Hold',10000,300,x=>Math.round(x)+' ms'],['level','Vol',1,.72,pct14]]){
 const el=slider14(quick14,n,k,k==='Freq'?20:k==='length'?25:k==='Sweep'?-7:0,m,d,fmt,null,null,tips13[k]);quick14.insertBefore(el,$('#fixed14'))
}
for(const [id,k,tip] of [['#norm14','Norm','Peak normalize this sample to −1 dBFS before conversion, up to +30 dB.'],['#fixed14','Fixed','One shot with fixed Hold + Release. Retriggers cut the previous note. Bypasses DNA timing, random cuts and loop.']]){
 $(id).title=tip;$(id).onclick=()=>control14(k,+!latest.pads[pad][k]);watch14(a=>$(id).classList.toggle('on',!!a[k]))
}
$('#map14').onclick=()=>studioPage(5);
$('#map14').title='Draw modulation or assign random drift to this pad.';
const presets14={
 Clean:[2,18000,.7,0,0,0,0,9,0,0,0,0,0,0,0,0,0],
 Glue:[0,12500,.75,5,.34,.32,3,10,1,.22,.33,.06,.24,.14,.08,.42],
 'Hot 12':[1,9300,.91,9,.64,.48,6,11,1,.35,.45,.12,.33,.28,.12,.56],
 'Dub deck':[0,4300,.82,8,.78,.62,5,10,1,.42,.57,.17,.27,.25,.54,.67],
 Punch:[0,15700,.72,4,.27,.22,7,12,1,.1,.25,.03,.13,.08,.04,.22]
};
function button14(parent,label,fn){let el=document.createElement('button');el.textContent=label;el.onclick=fn;parent.append(el);return el}
for(const [name,vals] of Object.entries(presets14))button14($('#colours14'),name,()=>{
 ['mode','cutoff','resonance','drive','mix','analog','masterDrive','masterGain','machineOn',...circuitLabels.map(a=>a[0])].forEach((k,i)=>globalSet(k,vals[i]));
 globalSet('output',0)
}).title='Apply shared kit settings including master level. Pad controls stay intact.';
$('#mode14').onchange=e=>globalSet('mode',e.target.selectedIndex);
watch14((a,s)=>$('#mode14').selectedIndex=['tape','sampler','clean'].indexOf(s.color.mode));
for(const [k,n,min,max,d,fmt] of [['cutoff','Cutoff',100,18000,12000,hz14],['resonance','Q',.5,8,.7,x=>x.toFixed(1)],['drive','Colour drive',0,24,3,db14],['mix','Colour mix',0,1,.22,pct14],['analog','DNA tone',0,1,.35,pct14],['output','Bus trim',-24,0,-3,db14],['masterDrive','Drive',0,18,1,db14],['masterGain','Gain',-24,18,9,db14]])
 slider14($('#tones14'),n,k,min,max,d,fmt,s=>s.color[k]??s[k],globalSet);
for(let i=0;i<(group?16:1);i++){
 let el=slider14($('#mixer14'),group?num(i):'Vol','level',0,1,.72,pct14,s=>s.pads[i].level,(k,v)=>control14(k,v,i));
 const meter=document.createElement('meter');meter.max=1;meter.high=.89;meter.optimum=.4;el.append(meter);
 const stress=document.createElement('meter');stress.max=1;stress.className='strain14';stress.title='Fatigue × remaining voice load';el.append(stress);
 meter.title='Signal peak';const btn=button14(el,'Norm',()=>control14('Norm',+!latest.pads[i].Norm,i));
 watch14((a,s)=>{meter.value=s.pads[i].meter;stress.value=s.pads[i].strain;btn.classList.toggle('on',!!s.pads[i].Norm);el.title=s.pads[i].name})
}
$('#allNorm').onclick=()=>latest.pads.slice(0,group?16:1).forEach((_,i)=>control14('Norm',1,i));
$('#offNorm').onclick=()=>latest.pads.slice(0,group?16:1).forEach((_,i)=>control14('Norm',0,i));
if(group){
 $('#splitOut').insertAdjacentHTML('afterend','<button id=post14>Post</button>');
 $('#post14').onclick=()=>globalSet('splitPost',+!latest.splitPost);
 $('#post14').title='Pre gives isolated dry taps. Post shares bus drive, gain and peak shaping across stems. Sum all 16 at unity.';
 $('#splitOut').title='Mix 1/2 or one stereo output per pad. Resample always prints the master.';
 watch14((a,s)=>{$('#post14').hidden=!s.splitOut;$('#post14').textContent=s.splitPost?'Post':'Pre';$('#post14').classList.toggle('on',!!s.splitPost)})
}
const history14=[];
function scope14(s){
 history14.push([s.peak,s.machineOn?s.stress:0,s.machineOn?Math.min(1,s.temperature*4):0]);
 if(history14.length>120)history14.shift();
 const c=$('#scope14'),g=c.getContext('2d');g.fillStyle='#111d49';g.fillRect(0,0,920,320);
 g.font='bold 22px Consolas';
 ['PEAK','SUPPLY LOAD','HEAT'].forEach((name,j)=>{
  let top=103+j*104;g.fillStyle='#334473';g.fillRect(0,top,920,2);
  g.fillStyle=['#a4d3ff','#ff8758','#f5d875'][j];g.fillText(name,20,top-59);
  let v=history14.at(-1)[j];g.fillText(j?pct14(v):v>.00001?db14(20*Math.log10(v)):'−∞ dB',20,top-21);
  history14.forEach((v,i)=>{const h=Math.max(2,Math.min(1,v[j])*87);g.fillRect(912+(i-history14.length+1)*6,top-h,4,h)})
 });
 $('#meterName').textContent=group&&!s.splitPost?'PRE · Black / peak   Red / fatigue':'POST · Black / peak   Red / fatigue'
}

let lane14=0;
function select14(i){
 lane14=i;mark('#lanes14',i);
 const a=latest.pads[pad];
 $('#bars14').value=a[i?'BarsB':'CurveBars'];$('#steps14').value=a[i?'StepsB':'Steps'];
 plot14(a)
}
[...$('#lanes14').children].forEach((el,i)=>el.onclick=()=>select14(i));
const targets14=['Wear','Cut','Start','Pitch','Drive','Hold','Vol'];
const modPreset14={
 Clear:[1,[],[],[]],
 'Every 8':[8,[.58,-.38,.04,.025,.27,-.23,-.08],[],[]],
 'Drift':[1,[.19,.13,0,.006,.12,.1,.05],[],[]],
 'Chord steps':[1,[],[0,0,.85,0,0,0,0],[0,.25,.5,.75,.5,.25,.75,.5,.25,.5,0,.75,.5,.25,0,.5],1],
 'Sweep':[1,[],[.26,.55,0,0,.2,0,0],Array.from({length:16},(_,i)=>-Math.cos(i*Math.PI/8))]
};
for(const [n,[period,d,c,shape,step]] of Object.entries(modPreset14))button14($('#mods14'),n,()=>{
 select14(0);
 control14('StepsB',0);control14('BarsB',n==='Chord steps'?3:2);control14('BendB',.65);
 targets14.forEach(t=>control14('B'+t,n==='Chord steps'&&t==='Cut'?.38:0));
 for(let i=0;i<16;i++)control14('BNode'+i,n==='Chord steps'?Math.sin(i*Math.PI/4):0);
 control14('Period',period);control14('Steps',step||0);control14('Bend',0);control14('CurveBars',2);
 targets14.forEach((t,i)=>{control14('D'+t,d[i]||0);control14('L'+t,c[i]||0)});
 for(let i=0;i<16;i++)control14('Node'+i,shape[i]||0)
}).title='Replace drift and curve mappings on this pad. Other voice settings are retained.';
$('#stab14').onclick=()=>{
 for(const [k,v] of Object.entries({Fixed:1,Gate:1,length:155,Attack:1,DecayMs:110,Sustain:.8,Release:26,Choke:0,VCF:1,Freq:1800,Sweep:2,Fall:100,Routing:1}))control14(k,v)
};
$('#stab14').title='Set fixed 155 ms Hold, 26 ms Release, a short amp envelope and a low pass sweep. Keeps your routing.';
$('#play14').onclick=()=>hit(p,p.pick);
for(const [id,k,b] of [['#bars14','CurveBars','BarsB'],['#steps14','Steps','StepsB']]){
 const el=$(id);el.onchange=()=>control14(lane14?b:k,+el.value);
 watch14(a=>{if(document.activeElement!==el)el.value=a[lane14?b:k]})
}

link14($('#period14'),'Period','1 varies every hit. Higher numbers affect only each Nth hit on this pad.');
slider14($('#bend14'),'Bend','Bend',-1,1,0,signed14,s=>s.pads[pad][lane14?'BendB':'Bend'],(_,v)=>control14(lane14?'BendB':'Bend',v));
targets14.forEach((t,i)=>{
 let col=document.createElement('div');$('#depths14').append(col);
 col.innerHTML='<b>'+['Condition','Cutoff','Start','Pitch','Drive','Hold','Volume'][i]+'</b>';
 for(const src of ['L','B','D'])slider14(col,src==='D'?'Drift':src==='L'?'Curve A':'Curve B',src+t,-1,1,0,signed14,null,null,['Condition needs a coloured conversion style.','±5 octaves. Choose a VCF other than Dry or Legacy.','Offset within slice. Next hit only.','±12 semitones on the next hit.','Filter input drive.','±3 octaves of time.','Pad level offset.'][i])
});
const grid14=$('#curve14');
 grid14.title='Draw one value per column. A and B have independent timing. Drag a Curve depth below to route it.';
 $('#scope14').title='Actual master output peak, supply demand and thermal state over time.';

 $('#bars14').title='Cycle in host bars. Runs freely with stopped transport.';
 $('#steps14').title='Choose held steps or continuous interpolation for this curve.';
let pen14=null;
function draw14(e){
 const r=grid14.getBoundingClientRect(),i=Math.min(15,Math.max(0,Math.floor(16*(e.clientX-r.left)/r.width))),v=Math.max(-1,Math.min(1,1-2*(e.clientY-r.top)/r.height));
 const prev=pen14||{i,v},len=Math.abs(i-prev.i);
 for(let j=0;j<=len;j++){
   let k=(lane14?'BNode':'Node')+(prev.i+j*Math.sign(i-prev.i)),value=len?prev.v+(v-prev.v)*j/len:v;
   control14(k,value);latest.pads[pad][k]=value
 }
 pen14={i,v};plot14(latest.pads[pad])
}
grid14.onpointerdown=e=>{grid14.setPointerCapture(e.pointerId);draw14(e)};
grid14.onpointermove=e=>{if(pen14)draw14(e)};
grid14.onlostpointercapture=()=>pen14=null;
grid14.ondblclick=()=>{for(let i=0;i<16;i++)control14((lane14?'BNode':'Node')+i,0)};
function plot14(a){
 const key=lane14?'BNode':'Node';
 const bend=lane14?a.BendB:a.Bend;
 const g=grid14.getContext('2d');g.save();g.scale(2,2);
 g.fillStyle='#111d49';g.fillRect(0,0,1152,224);
 for(let i=0;i<16;i++){g.fillStyle=i%4?'#263864':'#516394';g.fillRect(i*72,0,1,224)}
 g.fillStyle='#7784a6';g.fillRect(0,112,1152,1);g.beginPath();
 for(let i=0;i<16;i++){
   let y=112-109*a[key+i],end=112-109*a[key+((i+1)%16)];
   g.lineTo(i*72,y);g.fillStyle='#fff';g.fillRect(i*72-3,y-3,6,6);
   if(lane14?a.StepsB:a.Steps)g.lineTo((i+1)*72,y);
   else g.quadraticCurveTo(i*72+36,y+(end-y)*(.5+.5*bend),(i+1)*72,end)
 }
 g.strokeStyle=lane14?'#82ebcc':'#87dbff';g.lineWidth=2;g.stroke();g.lineTo(1152,224);g.lineTo(0,224);g.fillStyle='#5483ed44';g.fill();
 g.fillStyle='#ff782a';g.fillRect(1152*(lane14?a.phaseB:a.phase14),0,3,224);g.restore();
 $('#mapName').textContent='PAD '+num(pad)+' / MOD';
 $('#drift14').textContent='Hit '+a.hits+'   ·   '+signed14(a.wander);
 $('#mapTip').textContent=[!a.Style?'Condition needs DVD.12 or another colour':'',!a.VCF||a.VCF===6?'Choose an active VCF for cutoff':''].filter(Boolean).join(' · ')
}
$('#takes').insertAdjacentHTML('afterend','<div id=roll14><select title="Rolling capture while held. Release to keep. Select a take to loop." id=window14><option value=2>2 bars</option><option value=4>4 bars</option></select><progress max=1></progress><button id=loop14 title="Loop the last captured take or return to live control.">▶ Loop</button></div>');
$('#loop14').onclick=()=>p.run?$('#live').click():recall(p.take);
function refresh14(s){
 const a=s.pads[pad];if(!a)return;
 read14.forEach(fn=>fn(a,s));
 if(!kit14.hidden)scope14(s);
 if(!map14.hidden)plot14(a);
 const rec=a.writing,n=rec||a.active||p.take+1;
 $('#roll14 progress').value=rec||a.active?a.progress:0;
 $('#window14').disabled=!!rec;
 $('#roll14 progress').title=rec?(a.lengths[n-1]>=128*+$('#window14').value?'Rolling / ':'Recording / ')+Math.round(a.progress*100)+'%':'Hold the pad to record, then release and click Loop.';
 $('#loop14').disabled=!!rec||!a.lengths[n-1];$('#loop14').textContent=a.active?'■ Live':'▶ Loop';
 if(rec&&record===p)p.takes[rec-1]=a.trail.map(q=>[Math.floor(q/4096)/4095,(q%4096)/4095]);
}
function page14(index){
 quick14.hidden=index!==0;map14.hidden=index!==5;kit14.hidden=index!==4;
 $('#circuit').hidden=index!==4;$('#library').hidden=index===3||index===4;
 $('article').hidden=[1,3,4,5].includes(index);
 mark('#pages',index===4?3:index===3?-1:index);
 $('#mapButton').classList.toggle('on',index===5);
 $('#mutate14').classList.toggle('on',index===3);
 if(latest)refresh14(latest)
}
$('#pages').children[1].textContent='Sound';
$('#pages').children[3].textContent='Kit';
$('#pages').children[3].onclick=()=>studioPage(4);
$('#pages').insertAdjacentHTML('afterend','<button id=mapButton>Mod</button><button id=mutate14>Mutate</button>');
$('#mapButton').onclick=()=>studioPage(5);$('#mutate14').onclick=()=>studioPage(3);
$('#mapButton').title='Drift, curve and step mappings per pad';
$('#mutate14').title='Generate and audition sixteen variants';
studioPage(0);
document.fonts.ready.then(fit);
window.addEventListener('pageshow',fit);
for(const ms of [50,250,750,1500])setTimeout(fit,ms);
