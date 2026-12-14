const main=$('main');
window.addEventListener('load',fit);
$('header small').textContent='0.9';
$('.vents').outerHTML='<nav class="push" id=pages><button class=on>Play</button><button>Morph</button><button>Fill</button><button>Print</button></nav>';
$('#load').textContent='Open file…';
$('#pages').children[3].textContent='Resample';
$('#midi').title=group?'Advanced editor':'C3 = MIDI 60 · Takes on channel 16';
$('#midi').textContent='More';
$('#fillbar').hidden=true;
$('#assign').insertAdjacentHTML('beforebegin','<select id=source aria-label="Modulation source"><option value=amount>Fill</option><option value=mx>Morph X</option><option value=my>Morph Y</option></select>');
$('#source').onchange=e=>{sourceKey=e.target.value;assign(false);decorate()};
$('#reverse').insertAdjacentHTML('afterend','<select id=vintage aria-label="Sampling clock"><option>Hi-Fi</option><option>12b / 26k</option><option>12b / 13k</option></select>');
$('#vintage').onchange=e=>{p.grit=e.target.selectedIndex;flush()};
$('#clear').textContent='Clear';
$('#clear').title='Clear this source on the selected pad';
$('#pages').children[2].textContent='Mod';

$('#fillbar').insertAdjacentHTML('afterend',`<section id=printer hidden>
<select id=syncLength title="Host sync • maximum 10 seconds"><option value=1>1 bar</option><option value=2>2 bars</option><option value=4>4 bars</option><option value=0>Free</option></select><button id=armPrint>● Record</button><span id=printTime>Ready</span><canvas width=480 height=58 id=printWave></canvas>
<button id=loadPrint>Resample</button><button id=savePrint>Save WAV</button><button id=dragPrint>↗ Drag WAV</button></section>`);
const morphPanel=$('.morph');
$('#takes').insertAdjacentHTML('afterend',`<div id=surface>
<div class=row><b>Snapshots</b><button id=blend class=push>Blend</button><button id=storeCorner>Store</button></div>
<div id=scenes><button>↖ A</button><button>↗ B</button><button>↙ C</button><button>↘ D</button></div>
<div id=hint>Store → A–D captures the 17 dials. Blend uses XY to mix them.</div>
</div>`);
$('#motion').parentElement.firstChild.textContent='Takes';
$('#motion').insertAdjacentHTML('beforebegin','<button id=writeKnobs title="Record XY and all 17 knobs until Stop or 16 beats">● All</button>');
$('#live').textContent='Manual';
$('#live').onclick=()=>{endTake();send('recall',{slot:0});p.run=false};
$('#rec').parentElement.lastChild.textContent=' Auto';
$('#rec').parentElement.insertAdjacentHTML('afterend','<label class="autoDial"><input type="checkbox" id="autoDial">Auto dials</label>');
routes.forEach((knob,i)=>{
 let down=null,own=false;
 knob.addEventListener('pointerdown',e=>{
   if(main.classList.contains('focus')&&$('#autoDial').checked&&!e.button&&!e.altKey&&!assigning&&!record)down=e.clientY
 });
 knob.addEventListener('pointermove',e=>{
   if(down!==null&&Math.abs(e.clientY-down)>2&&knob.hasPointerCapture(e.pointerId)){
     down=null;beginTake(1<<i,e.shiftKey);own=!!record
   }
 });
 knob.addEventListener('lostpointercapture',()=>{down=null;if(own)endTake();own=false})
});
morphPanel.firstChild.firstChild.innerHTML='<button id=expand>Morph ↗</button>';
function studioPage(index){
 if(record||manualTake)endTake();
 main.classList.toggle('focus',index===1);
 $('#printer').hidden=index!==3;$('#fillbar').hidden=index!==2;
 $('#expand').textContent=index===1?'↙ Play':'Morph ↗';
 mark('#pages',index);if(index!==2)assign(false);
 fit();
}
[...$('#pages').children].forEach((el,i)=>el.onclick=()=>studioPage(i));
$('#expand').onclick=()=>studioPage(main.classList.contains('focus')?0:1);
let manualTake=false,storing=false;
function beginTake(mask,replace=false){
 if(!ready||record)return;
 if(!replace&&p.savedLengths[p.take]){
    const empty=p.savedLengths.findIndex(n=>!n);
    if(empty>=0)p.take=empty;
    else{manualTake=false;msg('8 takes full · Shift + draw or Shift + All to overwrite selected take');return}
 }
 record=p;record.recPad=pad;record.takes[p.take]=[];record.t0=performance.now();p.run=false;
 send('record',{slot:p.take+1,mask});mark('#takes',p.take)
}
function endTake(){
 if(record){
   send('finish',{pad:record.recPad});record.run=false;record.savedLengths[record.take]=Math.max(1,record.savedLengths[record.take]||0);
   record=null;lockUntil=performance.now()+150;
 }
 manualTake=false;$('#writeKnobs').textContent='● All';$('#writeKnobs').classList.remove('on');
}
$('#writeKnobs').onclick=e=>{
 if(record){endTake();return}
 manualTake=true;beginTake(131071,e.shiftKey);if(!record)return;$('#writeKnobs').classList.add('on');$('#writeKnobs').textContent='■ End'
};
function padDown(e){
 xy.setPointerCapture(e.pointerId);
 if(!manualTake){
  p.run=false;
  if($('#rec').checked)beginTake(0,e.shiftKey);
  else send('recall',{slot:0});
 }
 xy.onpointermove(e)
}
xy.onpointerdown=padDown;
xy.onlostpointercapture=()=>{if(!manualTake)endTake()};
window.addEventListener('blur',endTake);
window.addEventListener('pagehide',endTake);
document.addEventListener('pointerdown',e=>{if(e.target.closest('#bank, #takes, #midi')&&record)endTake()},true);
$('#storeCorner').onclick=()=>{storing=!storing;$('#storeCorner').classList.toggle('on',storing);$('#hint').textContent=storing?'Choose A–D to store this sound.':'Store → A–D captures the 17 dials. Blend uses XY to mix them.'};
$('#blend').onclick=()=>send('blend',{value:!latest.pads[pad].blend});
[...$('#scenes').children].forEach((b,i)=>{
 b.title='Click to morph here · Store then click to save · Right-click to clear';
 b.oncontextmenu=e=>{e.preventDefault();send('corner',{index:i})};
 b.onclick=()=>{
  if(storing){
    const vals=p.values.map((v,j)=>v/scale[j]).concat(p.slots.flatMap(s=>[s[1]/100,s[2]/100]));
    send('corner',{index:i,values:vals});$('#storeCorner').click()
  }else{
    endTake();send('recall',{slot:0});send('blend',{value:true});
    send('xy',{x:i%2,y:Math.floor(i/2)})
  }
 }
});
$('#armPrint').onclick=()=>send('print',{action:[1,2].includes(latest.printState)?'stop':'start',bars:+$('#syncLength').value});
$('#savePrint').onclick=()=>send('print',{action:'save'});
$('#loadPrint').onclick=()=>send('print',{action:'load'});
$('#dragPrint').onpointerdown=e=>{e.currentTarget.setPointerCapture(e.pointerId);e.currentTarget.origin=[e.clientX,e.clientY]};
$('#dragPrint').onpointermove=e=>{
 const b=e.currentTarget;
 if(b.origin&&b.hasPointerCapture(e.pointerId)&&Math.hypot(e.clientX-b.origin[0],e.clientY-b.origin[1])>5){
    b.origin=null;b.releasePointerCapture(e.pointerId);dragging=false;send('dragPrint')
 }
};
function updateStudio(s){
 const a=s.pads[pad],state=s.printState,armed=state===1||state===2;
 routes.forEach((el,i)=>{
   const dial=el.querySelector('.dial i'),visible=a.blend||(a.mask&(1<<i));
   dial.style.transform=visible?'rotate('+(-135+270*a.shown[i])+'deg)':'';
   el.classList.toggle('automated',!!visible)
 });
 $('#armPrint').textContent=armed?'■ End':state===3?'● New':'● Record';
 $('#armPrint').classList.toggle('on',armed);
 $('#syncLength').disabled=armed;
 $('#printTime').textContent=s.issue===2?'Over 10 s · shorten':(s.issue===1?'Partial take':['Master',+$('#syncLength').value?'Next host bar':'Waiting for sound','Recording','Take '+s.generation,'Writing'][state])+' / '+s.duration.toFixed(2)+'s';
 for(let id of ['#loadPrint','#savePrint','#dragPrint'])$(id).disabled=state!==3;
 $('#loadPrint').textContent=group?'Replace pad '+num(pad):'Replace sample';
 if(!$('#printer').hidden){
   const ctx=$('#printWave').getContext('2d');ctx.clearRect(0,0,480,58);
   ctx.fillStyle='#192e9a';s.peaks.forEach((v,i)=>{const h=Math.max(1,54*Math.sqrt(v));ctx.fillRect(i*2,29-h/2,1.65,h)});
   ctx.fillStyle='#de4e28';ctx.fillRect(48*s.duration,0,2,58);
   if(/WAV/.test(s.status))msg(s.status)
 }
 $('#blend').classList.toggle('on',!!a.blend);
 [...$('#scenes').children].forEach((el,i)=>el.classList.toggle('stored',!!(a.corners&(1<<i))));
 if(record&&performance.now()-record.t0>400&&!a.writing)endTake();
 if(!record&&a.active){
    p.takes[a.active-1]=a.trail.map(q=>[Math.floor(q/4096)/4095,(q%4096)/4095])
 }
 if(!record&&a.active&&!a.mask&&a.trail.length===0)p.run=false;
}
function animateSlots(t){
 if(t-(animateSlots.last||0)<65)return;
 animateSlots.last=t;
 [...$('#slots').children].forEach((el,i)=>{
 const [kind,x,y,on]=p.slots[i];
 const c=el.querySelector('canvas')||document.createElement('canvas');
 if(!c.parentElement){c.width=90;c.height=42;el.querySelector('.scope').replaceChildren(c)}
 const g=c.getContext('2d');g.clearRect(0,0,90,42);
 const u=on&&!p.bypass?t*.002:0,a=x*.01,m=y*.01;
 g.fillStyle=kind&&on&&!p.bypass?'#1633a4':'#9397a7';
 for(let k=0;k<30;k++){
    const f=k/30,v=f*6.28,osc=Math.sin(v*(1+kind%4)+u);
    const patterns=[0,Math.sin(v+Math.sin(v*2+u)*a*4),Math.sin((v+u)%2*4),Math.sin(v*v*.36+u),Math.exp(-5*f)*osc*2,Math.round(osc*3)/3,Math.sin(v+4*a*Math.sin(5*v+u)),osc*Math.sin(v*3),-Math.sin(v-u),osc*Math.cos(4*v),Math.sin(8*v+u)*(1-f),Math.tanh(osc*(2+5*a)),Math.sin(osc*5),Math.sin(v+Math.cos(u+v)*5),Math.sin(15*f*f+u),2*Math.abs((f*4+u)%2-1)-1,Math.floor((f*3+u)%3)-1,Math.sin(80*v+u)*osc,Math.sin(10*Math.log1p(v)+u),osc*.5+Math.cos(v-u)*.5,Math.sign(osc)*Math.cos(22*f),Math.sin(Math.floor(f*8)+u),Math.cos(v+u)*(1-f),Math.sin((1-f)*30+u),Math.sin(v+u+.3*Math.cos(v*10)),.5*(osc+Math.sin(6*v+u)),osc*Math.cos(u),Math.sin(10*Math.exp(-f*3)+u),Math.round(Math.sin(Math.floor(f*10)+u)*3)/3];
    let h=Math.round(Math.max(-1,Math.min(1,patterns[kind]||0))*(9+8*m));
    g.fillRect(k*3,20+h,3,3);
 }
 })
}


