const colors=['#ff7134','#fff5e3','#98cae4','#ffb440','#a3acb2'];
const knobs=[['Rate',.25,2,1],['Warp',.25,3,1],['Start',0,95,0],['Base',0,1,0],['Width',0,1,1],['Q',0,1,.09],...specs.map((s,i)=>[s[1],s[3],s[4],solo.values[i+6]])];
const redraw=[];
knobs.forEach(([name,min,max,def],i)=>{
 const k=document.createElement('div'),c=i<6?i<3?'#cb3030':'#294780':colors[i-6];k.className='knob';k.tabIndex=0;k.innerHTML='<div class=dial><i></i></div><strong>'+name+'</strong><output></output>';k.style.setProperty('--c',c);$(i<6?'#engine':'#genes').append(k);
 let graphEl;if(i>=6){graphEl=document.createElement('div');graphEl.style.color=c;$('#dna').append(graphEl)}
 function set(n){p.values[i]=cl(n,min,max);update()}
 function update(){let n=p.values[i],t=(n-min)/(max-min);k.style.setProperty('--a',(-135+t*270)+'deg');k.lastChild.textContent=i<2?n.toFixed(2)+'×':i===3?(n?Math.round(20*900**n)+' Hz':'Off'):i===4?(10*n).toFixed(1)+' oct':i===5?(.5*40**n).toFixed(2):Math.round(n)+(i===7?' ms':' %');
 if(graphEl)graphEl.innerHTML='<svg viewBox="0 0 100 58">'+graph(i-6,n)+'</svg><span>'+Array.from({length:7},(_,j)=>j<Math.ceil(t*7)?'■':'□').join('')+'</span>'}
 redraw.push(update);let y,val;k.onpointerdown=e=>{y=e.clientY;val=p.values[i];k.setPointerCapture(e.pointerId)};k.onpointermove=e=>{if(k.hasPointerCapture(e.pointerId))set(val+(y-e.clientY)*(max-min)/(e.shiftKey?1200:140))};k.ondblclick=()=>set(def);k.onkeydown=e=>{if(e.key.startsWith('Arrow')){e.preventDefault();set(p.values[i]+(/Up|Right/.test(e.key)?1:-1)*(max-min)/100)}}
});
function zones(){
 let el=$('#zones');el.innerHTML='';
 ['Ghost','Body','Hard','Break'].forEach((label,i)=>{
 let b=document.createElement('button');b.style.setProperty('--z',['#406286','#19757e','#93562e','#982d47'][i]);b.style.width=(p.bounds[i+1]-p.bounds[i])/127*100+'%';b.innerHTML=label+'<br><small>'+p.bounds[i]+'–'+(p.bounds[i+1]-1)+'</small>';b.classList.toggle('on',i===zone);b.onclick=()=>{zone=i;zones()};el.append(b);
 if(i===zone)$('#zname').textContent=label.toUpperCase()+' / '+p.bounds[i]+'–'+(p.bounds[i+1]-1);
 });
 for(let i=1;i<4;i++){let bar=document.createElement('i');bar.style.left=(p.bounds[i]-1)/127*100+'%';bar.onpointerdown=e=>{el.setPointerCapture(e.pointerId);el.onpointermove=ev=>{p.bounds[i]=cl(Math.round(pos(ev)[0]*127)+1,p.bounds[i-1]+10,p.bounds[i+1]-10);zones()}};el.append(bar)}
 el.onlostpointercapture=()=>el.onpointermove=null;
 let dot=document.createElement('em');dot.style.left='calc('+vel/127*100+'% - 6px)';el.append(dot);
 $('#fx').selectedIndex=p.zones[zone][0];$('#sliders').replaceChildren();
 ['Character','Decay','Level'].forEach((s,j)=>{let l=document.createElement('label'),v=p.zones[zone][j+1];l.className='sl';l.innerHTML=s+'<input type=range value='+v+'><output>'+v+' %</output>';l.querySelector('input').oninput=e=>{p.zones[zone][j+1]=+e.target.value;l.lastChild.textContent=e.target.value+' %'};$('#sliders').append(l)})
}
$('#fx').onchange=e=>p.zones[zone][0]=e.target.selectedIndex;
$('#hear').onclick=()=>hit(p,p.pick,Math.floor((p.bounds[zone]+p.bounds[zone+1]-1)/2));
$('#vel').oninput=e=>strike(+e.target.value);function strike(n){vel=n;$('#vel').value=n;$('#vout').value=vel;zone=p.bounds.findIndex(n=>n>vel)-1;zones()};
function drawPads(){
 const n=p.mode===1?p.cuts.length-1:p.mode===3?1:16;
 $('#count').textContent=(p.cuts.length-1)+' cuts';for(let id of ['#method','#sense','#equal','#count'])$(id).hidden=p.mode!==1||(id==='#sense'&&p.method)||(id==='#equal'&&!p.method);
 $('#padtitle').textContent=['VELOCITY','SLICES','CHROMATIC','LOOP'][p.mode];
 $('#tip').textContent=p.mode===0?'Soft → Hard · audition one sound at 16 velocities':p.mode===1?'Double-click to add / remove · Drag to move':'Drag the start and end markers';
 $('#reset').textContent=p.mode===1?'Reset cuts':'Full range';
 buttons('#pads',Math.min(16,n-page*16),i=>trigger(i+page*16));
 [...$('#pads').children].forEach((b,j)=>{let i=j+page*16;b.innerHTML=(p.mode===2?['G','G♯','A','A♯','B','C','C♯','D','D♯','E','F','F♯'][i%12]:p.mode===0?String(7+8*i):n===1?'▶ '+$('#padtitle').textContent:num(i))+'<small>'+keys[j].toUpperCase()+'</small>'});
 if(n>16){let b=document.createElement('button');b.textContent='→';b.onclick=()=>{page=(page+1)%Math.ceil(n/16);drawPads()};$('#pads').append(b)}
 mark('#pads',p.mode===0?Math.floor(vel/8):p.pick-page*16)
}
const keys='asdfghjkwetyuiop';
function trigger(i){if(p.mode===0){strike(7+8*i);hit(p,0);return}if(p.mode===1&&i>=p.cuts.length-1)return;p.pick=p.mode===1||p.mode===2?i:0;hit(p,p.pick)}
function render(){
 cache();$('#fileName').textContent=p.name;$('#bank').hidden=!group;mark('#bank',pad);$('h1').textContent=group?'dvd.machine':'dvd.sampler';mark('#devices',+group);mark('#modes',p.mode);
 $('#threshold').value=p.sens;$('#equal').value=p.eq;$('#method').selectedIndex=p.method;$('#reverse').classList.toggle('on',p.rev);$('#dnaSwitch').classList.toggle('on',p.dna);$('#dnaSwitch').textContent=p.dna?'DNA ON':'DNA OFF';redraw.forEach(f=>f());zones();drawPads();takes()
}
function takes(){mark('#takes',p.take);[...$('#takes').children].forEach((b,i)=>b.classList.toggle('saved',!!p.takes[i].length))}
buttons('#bank',16,i=>{pad=i;p=kit[i];page=0;render();hit(p,p.pick)});
[...$('#bank').children].forEach((b,i)=>{b.style.setProperty('--k',['#cb762e','#c378bf','#59ccce','#59ccce','#c378bf','#c378bf','#92be59','#92be59'][i%8]);b.innerHTML='<svg viewBox="0 0 32 32">'+glyphs[kinds[i%8]]+'</svg>'+labels[i%8]+(i>=8?' II':'')});
[...$('#devices').children].forEach((b,i)=>b.onclick=()=>{stop();group=!!i;p=group?kit[pad]:solo;page=0;render()});
[...$('#modes').children].forEach((b,i)=>b.onclick=()=>{stop();p.mode=i;p.pick=i===2?5:0;page=0;render()});
function reslice(){p.method=$('#method').selectedIndex;p.eq=+$('#equal').value;p.sens=+$('#threshold').value;chop();drawPads()}
$('#reset').onclick=()=>{p.lo=0;p.hi=1;if(p.mode===1)reslice()};$('#method').onchange=$('#threshold').oninput=$('#equal').onchange=reslice;
$('#play').onclick=()=>hit(p,p.pick);$('#stop').onclick=stop;$('#reverse').onclick=()=>{p.rev=!p.rev;render()};$('#dnaSwitch').onclick=()=>{p.dna=!p.dna;render()};
$('#load').onclick=()=>$('#file').click();$('#file').onchange=e=>load(e.target.files[0]);
async function load(f){if(!f)return;try{context??=new AudioContext();let target=p;const b=await context.decodeAudioData(await f.arrayBuffer());if(target!==p)return;stop();p.data=b.getChannelData(0).slice(0,30*b.sampleRate);p.sr=b.sampleRate;p.name=f.name;p.lo=0;p.hi=1;chop();render();msg('Loaded locally · first channel · up to 30 s')}catch{msg('Cannot decode audio · try WAV')}}
window.ondragover=e=>e.preventDefault();window.ondrop=e=>{e.preventDefault();load(e.dataTransfer.files[0])};
window.onkeydown=e=>{if(e.repeat||e.ctrlKey||e.altKey||e.metaKey||e.target.tagName==='SELECT')return;if(e.code==='Space'){e.preventDefault();hit(p,p.pick)}else if(keys.includes(e.key)&&e.key.length===1)trigger(keys.indexOf(e.key)+page*16);else if(/^[1-8]$/.test(e.key))recall(+e.key-1);else if(e.key==='Escape')stop()};
let access;
function midiEvent({data:[op,n,v]}){
 if((op&240)!==144||!v)return;
 if(n>=60&&n<68)return recall(n-60);
 if(n===68)return $('#live').click();
 if(n<36||n>51)return;
 strike(v);
 if(group){let k=kit[n-36];hit(k,k.pick,v);return}
 let i=p.mode===1?(n-36)%(p.cuts.length-1):p.mode===2?n-36:0;
 p.pick=i;page=0;drawPads();hit(p,i,v)
}
$('#midi').onclick=async()=>{
 if(access){for(let i of access.inputs.values())i.onmidimessage=null;access=null;$('#midi').classList.remove('on');msg('MIDI off');return}
 try{context??=new AudioContext();await context.resume();access=await navigator.requestMIDIAccess();for(let i of access.inputs.values())i.onmidimessage=midiEvent;$('#midi').classList.add('on');msg(access.inputs.size+' MIDI inputs · 36–51 play · 60–67 motion · 68 live')}
 catch{msg('MIDI unavailable · use the keyboard or pads')}
};
function recall(i){p.take=i;p.run=true;p.t0=performance.now();takes()}
buttons('#takes',8,recall);$('#live').onclick=()=>{p.run=false;p.x=p.y=.5};
const xy=$('#xy');
xy.onpointerdown=e=>{xy.setPointerCapture(e.pointerId);p.run=false;if($('#rec').checked){record=p;p.takes[p.take]=[];p.t0=performance.now()}xy.onpointermove(e)};
xy.onpointermove=e=>{if(xy.hasPointerCapture(e.pointerId)){[p.x,p.y]=pos(e)}};
xy.onlostpointercapture=()=>{if(record){record.run=true;record.t0=performance.now();record=null;takes()}};
function frame(t){
 for(let v of [solo,...kit]){let a=v.takes[v.take];if(v===record){if(t-v.t0<16000){while(a.length<=Math.floor((t-v.t0)*.06))a.push([v.x,v.y])}else{v.run=true;v.t0=t;record=null;takes()}}else if(v.run&&a.length)[v.x,v.y]=a[Math.max(0,Math.floor((t-v.t0)*.06))%a.length]}
 let [c,w,h]=canvas(xy);c.fillStyle='#3d5168';for(let i=0;i<21;i++)for(let j=0;j<15;j++)c.fillRect((i+.5)*w/21,(j+.5)*h/15,1.5,1.5);
 c.strokeStyle='#50627a';c.beginPath();c.moveTo(w*p.x,0);c.lineTo(w*p.x,h);c.moveTo(0,h*p.y);c.lineTo(w,h*p.y);c.stroke();
 c.fillStyle='#accce1';c.font='11px Consolas';['OPEN','DARK','SLOW','FAST'].forEach((v,i)=>c.fillText(v,[w/2-12,w/2-12,9,w-37][i],[16,h-9,h/2,h/2][i]));
 let a=p.takes[p.take];c.beginPath();a.forEach(([x,y])=>c.lineTo(w*x,h*y));c.strokeStyle='#ffae73';c.stroke();
 for(let r of [17,9]){c.beginPath();c.arc(w*p.x,h*p.y,r,0,7);c.fillStyle=r===17?'#ffffff30':record?'#ff643a':'#ffe6ad';c.fill()}
 $('#motion').textContent=(record?'REC':p.run&&a.length?'PLAY':'TAKE')+' '+num(p.take)+' · '+(a.length/60).toFixed(2)+' s';
 voices.forEach(mod);wave();requestAnimationFrame(frame)
}
solo.takes[0]=Array.from({length:240},(_,i)=>[.5+.32*Math.sin(i*Math.PI/120),.5+.265*Math.sin(i*Math.PI/60+.6)]);
render();requestAnimationFrame(frame);
</script>
