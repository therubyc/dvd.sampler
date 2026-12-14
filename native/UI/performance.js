let single=false,focus=-1,drag=null,modeSlot=1;
const send=(type,props={})=>Native.send({type,pad:app.selected,...props});
const left=$('.main section'),rack=document.createElement('section');
rack.className='rack';left.append(rack);
rack.innerHTML=`<div class="strip"><b>MORPH</b><label><input id="auto" type="checkbox" checked>AUTO REC</label><button id="manual">LIVE</button></div>
<div id="touch"><span>OPEN</span><i></i><span>DARK</span></div>
<div class="strip"><span id="take-info">TAKES</span><span>MIDI 60–67 · 68 LIVE</span></div><div id="takes"></div>
<div class="cuts"><div class="strip"><b>CHOP · MIDI 72–87</b><select id="chops" aria-label="Slices"><option value="1">One shot</option><option>2</option><option>4</option><option>8</option><option>16</option></select></div><div id="slices"></div></div>`;
$('.source').insertAdjacentHTML('beforeend','<div class="strip"><b>PLAYBACK</b><button id="rev">REV</button><select id="grit" aria-label="Sampler colour"><option>Full rate</option><option>12 bit · 26k</option><option>12 bit · 13k</option></select><b>DVD FILTER</b></div><div id="perf"></div>');
const param=(key,value)=>send('control',{key,value});
const controls=[['rate','Rate',.25,2,1],['warp','Warp',.25,4,1],['base','Base',0,1,0],['width','Width',0,1,1],['q','Q',0,1,.09]];
controls.forEach(([key,label,min,max,def])=>{
 const d=mini(label,def,min,max,.001,v=>param(key,v));
 d.title=({rate:'Speed and pitch together',warp:'Stretch time with overlapping grains',base:'High-pass frequency · fully left bypasses',width:'Low-pass distance above Base in octaves',q:'Resonance of both filters'})[key]+' · double click to reset';
 d.ondblclick=()=>param(key,def);$('#perf').append(d);
});
$('#grit').onchange=e=>param('grit',e.target.selectedIndex);
$('#rev').onclick=()=>param('reverse',+!$('#rev').classList.contains('lit'));
$('#chops').onchange=e=>param('slices',Number(e.target.value));
for(let i=0;i<16;++i){
 const b=document.createElement('button');b.textContent=i+1;b.onpointerdown=()=>send('slice',{slice:i});$('#slices').append(b);
 if(i<8){const t=document.createElement('button');t.textContent=i+1;t.title='MIDI '+(60+i)+' · select to play or overwrite with AUTO REC';t.onclick=()=>{modeSlot=i+1;send('recall',{slot:modeSlot})};$('#takes').append(t)}
}
const touch=$('#touch');
function move(e){
 if(!drag||drag.id!==e.pointerId)return;
 const r=touch.getBoundingClientRect(),x=clamp((e.clientX-r.left)/r.width,0,1),y=clamp(1-(e.clientY-r.top)/r.height,0,1);
 send('xy',{pad:drag.pad,x,y});dot(x,y);
}
function dot(x,y){touch.style.setProperty('--x',100*x+'%');touch.style.setProperty('--y',100*(1-y)+'%')}
touch.onpointerdown=e=>{
 if(drag)return;
 touch.setPointerCapture(e.pointerId);drag={id:e.pointerId,pad:app.selected,rec:$('#auto').checked};
 move(e);send(drag.rec?'record':'recall',{slot:drag.rec?modeSlot:0});touch.classList.toggle('rec',drag.rec);
};
touch.onpointermove=move;
touch.onlostpointercapture=()=>{if(drag?.rec)send('finish',{pad:drag.pad});drag=null;touch.classList.remove('rec')};
$('#manual').onclick=()=>{send('recall',{slot:0});send('xy',{x:.5,y:.5})};
function performanceState(s){
 single=s.single;if(single){
 app.selected=0;
 if(!$('#single-seed')){
   const seed=$('#seed').parentElement;seed.id='single-seed';$('.top-actions').prepend(seed);
   $('#living').textContent='LIVING';$('#living').title='DNA on · Depth 42% · Decay 35% · Drift 25% · Analog 55%';
 }
}
 $('#machine').classList.toggle('single',single);$('h2').textContent=single?'dvd.sampler':'dvd.sample.grp';
 $('.edition').textContent=single?'SINGLE / MIDI 36–51':'16 VOICES / MIDI 36–51';
 if(focus!==app.selected){focus=app.selected;send('focus');modeSlot=1}
 const v=s.pads[app.selected];
 if(!drag)dot((v.point>>12)/4095,(v.point&4095)/4095);
 if(v.active)modeSlot=v.active;
 $('#take-info').textContent=(drag?.rec?'REC ':v.active&&v.lengths[v.active-1]?'PLAY ':'ARM ')+modeSlot+' · '+(v.lengths[modeSlot-1]/32).toFixed(2)+' beats';
 [...$('#takes').children].forEach((b,i)=>{b.classList.toggle('lit',v.active===i+1);b.classList.toggle('saved',!!v.lengths[i])});
 const wave=$('#wave'),ctx=wave.getContext('2d');ctx.fillStyle='#ffedbb99';
 for(let i=1;i<v.slices;++i)ctx.fillRect(Math.floor(wave.width*i/v.slices),0,1,wave.height);
 $('#rev').classList.toggle('lit',!!v.reverse);$('#grit').selectedIndex=v.grit;$('#chops').value=v.slices;
 [...$('#slices').children].forEach((b,i)=>b.hidden=i>=v.slices);
 controls.forEach(([key],i)=>{const a=v[key];showMini($('#perf').children[i],a,i<2?a.toFixed(2)+'×':i===2?(a?Math.round(20*900**a)+' Hz':'OFF'):i===3?(a*10).toFixed(1)+' oct':(.5*40**a).toFixed(2))});
}
touch.title='X = rate + Character A · Y = filter width + Character B · Auto Rec overwrites selected take, up to 16 beats';
