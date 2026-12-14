const backend=window.__JUCE__?.backend;
let lastApplied='',ready=false,dragging=false,assigning=false,lockUntil=0,previous={},latest=null,signature='',lastTriggers=-1;
function send(type,data={}){backend?.emitEvent('mdCommand',{type,pad,...data})}
const velocity=$('.velocity'),dna=$('.genebox');
$('#fileName').insertAdjacentHTML('beforebegin','<nav id="view"><button class="on">Wave</button><button>Velocity</button></nav>');
const sound=$('.sound');
sound.append(velocity);velocity.hidden=true;
velocity.firstChild.firstChild.outerHTML='<button id="velOn">OFF</button>';
$('#view').onclick=e=>{
 if(e.target.tagName!=='BUTTON')return;
 const show=e.target===e.currentTarget.lastChild;
 mark('#view',+show);velocity.hidden=!show;$('#wave').hidden=$('.tools').hidden=show;
 zones();
};
function velocityGraph(){
 const el=$('#zones');
 const levels=p.zones.map(row=>row[3]/100);
 const curve=p.bounds.slice(0,4).map((lo,i)=>{
 const hi=p.bounds[i+1]-1;
 const top=n=>86-78*(n/127)*levels[i];
 const x=(lo-1)*8,x2=hi*8;
 return '<path d="M'+x+' '+top(lo)+' L'+x2+' '+top(hi)+' V86 H'+x+'Z" fill="#c6e8ff30"/><path d="M'+x+' '+top(lo)+' L'+x2+' '+top(hi)+'" stroke="#fff1cd" stroke-width="2.5"/>';
 }).join('');
 const svg=document.createElement('div');svg.className='response';
 svg.innerHTML='<svg preserveAspectRatio="none" viewBox="0 0 1016 86">'+curve+'</svg>';el.append(svg);
 el.querySelectorAll('button').forEach((b,i)=>{
 b.innerHTML=['Ghost','Body','Hard','Break'][i]+'<small>'+p.bounds[i]+'–'+(p.bounds[i+1]-1)+'</small><strong>'+$('#fx').options[p.zones[i][0]].text+'</strong>';
 b.title+=' · '+$('#fx').options[p.zones[i][0]].text;
 });
}
const mainKnobs=['rate','warp','start','base','width','q','depth','memory','decay','accent','drift'];
const scale=[1,1,100,1,1,1,100,1,100,100,100];
const slotKeys=[['recipeA','characterA','intensityA','OnA'],['recipeB','characterB','intensityB','OnB'],['RecipeC','CharC','MixC','OnC']];
const routes=[...document.querySelectorAll('#engine .knob'),...document.querySelectorAll('#genes .knob'),...document.querySelectorAll('#slots .knob')];
for(const v of [solo,...kit]){v.amount=routes.map(()=>0);v.mx=[...v.amount];v.my=[...v.amount];v.grit=0;v.per=false;v.zoned=false;v.custom=false;v.savedLengths=[];v.takes[0]=[]}
function values(){
 let o={reverse:+p.rev,dna:+p.dna,mutationOn:+!p.bypass,perhit:+p.per,Kind:p.mode,Lo:p.lo,Hi:p.hi,Zones:+p.zoned,slices:p.mode===1?p.cuts.length-1:1,Custom:+p.custom};
 mainKnobs.forEach((key,i)=>o[key]=p.values[i]/scale[i]);
 slotKeys.forEach((keys,i)=>keys.forEach((key,j)=>o[key]=p.slots[i][j]/(j===1||j===2?100:1)));
 p.amount.forEach((a,i)=>{o['F'+i]=a;o['Mx'+i]=p.mx[i];o['My'+i]=p.my[i]});o.grit=p.grit;
 p.bounds.slice(1,4).forEach((n,i)=>o['Split'+(i+1)]=n);
 p.zones.flat().forEach((n,i)=>o['Z'+i]=n/(i%4?100:1));
 if(p.custom)p.cuts.slice(1,-1).forEach((n,i)=>o['Cut'+i]=n);
 return o
}
function flush(){
 if(!ready||previous.voice!==p)return;
 let next=values(),changed=false;
 for(let [key,value] of Object.entries(next))if(previous[key]!==value){changed=true;send('control',{key,value});lockUntil=performance.now()+190}
 if(changed)p.pending={until:lockUntil,values:next};previous={voice:p,...next};
}
function globalSet(key,value){send('global',{key,value});lockUntil=performance.now()+220}
let sourceKey='amount';
function arm(){if(sourceKey!=='amount')return;globalSet('FillOn',1);$('#enable').classList.add('on')}
$('#enable').onclick=e=>globalSet('FillOn',+!e.target.classList.contains('on'));
$('#every').onchange=e=>globalSet('Every',cl(Math.round(+e.target.value),1,32));
$('#span').onchange=e=>globalSet('Span',e.target.selectedIndex);
$('#shape').onchange=e=>globalSet('Shape',e.target.selectedIndex);
$('#per').onchange=e=>{p.per=e.target.checked;flush()};
$('#velOn').onclick=()=>{p.zoned=!p.zoned;decorate();flush()};
$('#test').onpointerdown=e=>{e.target.setPointerCapture(e.pointerId);send('audition',{value:true});e.target.classList.add('on')};
function release(){send('audition',{value:false});$('#test').classList.remove('on')}
$('#test').onlostpointercapture=release;window.onblur=()=>{release();dragging=false};
function assign(v){assigning=v;$('#assign').classList.toggle('on',v);document.body.classList.toggle('routing',v)}
$('#assign').onclick=()=>assign(!assigning);
$('#assign').ondragstart=e=>{e.dataTransfer.setData('text/plain','dvd.fill');assign(true)};
$('#assign').ondragend=()=>assign(false);
$('#clear').onclick=()=>{p[sourceKey].fill(0);decorate();flush()};
function decorate(){
 $('#per').checked=p.per;$('#velOn').classList.toggle('on',p.zoned);$('#velOn').textContent=p.zoned?'VEL ON':'VEL OFF';
 routes.forEach((k,i)=>{
 const n=Math.round(p[sourceKey][i]*100);k.dataset.mod=n?(n>0?'+':'')+n+'%':'';
 k.classList.toggle('mapped',!!n);k.style.setProperty('--arc',Math.abs(n)*2.7+'deg');
 k.style.setProperty('--dir',n<0?'-1':'1');
 k.title=({amount:'Fill ',mx:'Morph X ',my:'Morph Y '})[sourceKey]+k.dataset.mod+' · Alt + drag to adjust · Right-click to remove';
 });
}
routes.forEach((k,i)=>{
 function set(n){p[sourceKey][i]=cl(Math.round(n*100)/100,-1,1);decorate();flush()}
 k.ondragover=e=>{e.preventDefault();e.stopPropagation()};
 k.ondrop=e=>{e.preventDefault();e.stopPropagation();if(e.dataTransfer.getData('text/plain')==='dvd.fill'){arm();set(.35);assign(false)}};
 k.oncontextmenu=e=>{e.preventDefault();set(0)};
 let edit=null;
 k.addEventListener('pointerdown',e=>{
 if(e.button||assigning||e.altKey||e.target===k&&k.dataset.mod&&e.offsetY<14){
 e.stopImmediatePropagation();if(e.button)return;
 edit={y:e.clientY,a:p[sourceKey][i]};arm();k.setPointerCapture(e.pointerId)
 }},true);
 k.addEventListener('pointermove',e=>{if(edit){e.stopImmediatePropagation();set(edit.a+(edit.y-e.clientY)/120)}},true);
 k.addEventListener('lostpointercapture',()=>edit=null);
});
document.addEventListener('pointerdown',()=>dragging=true,true);
for(const event of ['pointerup','pointercancel'])document.addEventListener(event,()=>{dragging=false;flush()},true);
for(const event of ['input','change','click','keydown','dblclick','pointermove'])document.addEventListener(event,e=>{
 if(!ready)return;
 if(event==='click'&&e.target.closest('#modes')&&!velocity.hidden)$('#view').firstChild.click()
 if((e.target===$('#wave')&&((event==='pointermove'&&drag!=null)||event==='dblclick'))||['method','threshold','equal','reset'].includes(e.target.id)||e.target.closest('#modes'))p.custom=p.mode===1;
 if(e.target.closest('#sliders')||e.target.id==='fx'||e.target.closest('#zones i'))p.zoned=true;
 if(event==='change'&&e.target.id==='fx')zones();
 if(event==='input'&&e.target.closest('#sliders')){$('.response')?.remove();velocityGraph()}
 if(event!=='pointermove'||dragging){flush();decorate()}
});
function drawFill(s){
 const el=$('#curve'),g=el.getContext('2d');g.clearRect(0,0,400,62);
 const span=2**(s.Span-4);
 for(let i=0;i<s.Every;i++){g.fillStyle='#42628c';g.fillRect(i*400/s.Every,0,2,62)}
 g.fillStyle=s.FillOn?'#ff974b':'#8291aa';
 for(let i=0;i<400;i++){let t=1+(i/400-1)*s.Every/span;if(t>=0)g.fillRect(i,60,1,-56*[t,1,1-t,1-Math.abs(2*t-1),1-(4*t)%1][s.Shape])}
 if(s.bar>=0){g.fillStyle='white';g.fillRect(400*s.bar/s.Every,0,3,62)}
 $('#phase').textContent=s.fill>0?Math.round(s.fill*100)+'%':s.bar<0?'STOP':(1+Math.floor(s.bar))+'/'+s.Every;
}
function syncPad(){
 const old=dragging;dragging=false;lockUntil=0;
 const cached=p.pending;
 if(cached&&cached.until>performance.now())Object.assign(latest.pads[pad],cached.values);
 sync(latest);dragging=old
}
function sync(s){
 latest=s;drawFill(s);
 if(dragging||record||performance.now()<lockUntil)return;
 const a=s.pads[pad];if(!a)return;
 if(lastTriggers!==s.triggers&&s.triggers&&a.velocity>0){vel=a.velocity;$('#vel').value=vel;$('#vout').value=vel;zone=p.bounds.findIndex(n=>n>vel)-1;zones()}
 lastTriggers=s.triggers;
 $('#enable').classList.toggle('on',!!s.FillOn);
 if(document.activeElement!==$('#every'))$('#every').value=s.Every;
 $('#span').selectedIndex=s.Span;$('#shape').selectedIndex=s.Shape;
 if(!a.active){p.x=a.x;p.y=a.y;p.run=false}
 if(a.active){p.x=Math.floor(a.point/4096)/4095;p.y=(a.point%4096)/4095;p.take=a.active-1;p.run=true}
 p.savedLengths=a.lengths;
 [...$('#takes').children].forEach((b,i)=>{b.classList.toggle('saved',!!a.lengths[i]);b.classList.toggle('on',i===p.take)});
 if(latest.status&&/gross|nicht lesbar|Limit/.test(latest.status))msg(latest.status);
 const sig=JSON.stringify([pad,{...a,point:0,velocity:0}]);
 if(ready&&previous.voice===p&&sig===signature&&JSON.stringify(values())===lastApplied)return;
 signature=sig;
 p.name=a.name;p.duration=a.duration;p.data=Float32Array.from(a.wave);p.sr=512/p.duration;
 p.values=mainKnobs.map((key,i)=>a[key]*scale[i]);
 p.slots=slotKeys.map(keys=>keys.map((key,j)=>j===3?!!a[key]:j===0?a[key]:Math.round(100*a[key])));
 p.amount=routes.map((_,i)=>a['F'+i]);p.mx=routes.map((_,i)=>a['Mx'+i]);p.my=routes.map((_,i)=>a['My'+i]);p.grit=a.grit;$('#vintage').selectedIndex=p.grit;p.dna=!!a.dna;p.rev=!!a.reverse;p.per=!!a.perhit;p.bypass=!a.mutationOn;
 p.zoned=!!a.Zones;p.bounds=[1,a.Split1,a.Split2,a.Split3,128];p.lo=a.Lo;p.hi=a.Hi;
 p.zones=p.zones.map((row,i)=>row.map((_,j)=>Math.round(a['Z'+(4*i+j)]*(j?100:1))));
 p.mode=a.slices>1?1:a.Kind;p.custom=!!a.Custom;
 if(p.mode===1)p.cuts=[0,...Array.from({length:a.slices-1},(_,i)=>a.Custom?a['Cut'+i]:(i+1)/a.slices),1];
 if(p.mode===1)p.pick=Math.min(p.pick,p.cuts.length-2);
 ready=true;previous={voice:p,...values()};lastApplied=JSON.stringify(values());render();decorate();
}
backend.addEventListener('mdState',sync);send('ready');
function fit(){document.querySelector('main').style.zoom=Math.min(1,innerWidth/1280,innerHeight/(group?990:1070))}
window.onresize=fit;fit();
