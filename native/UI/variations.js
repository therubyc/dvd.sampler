// 16 relatives, generated from one parent. Pinned slots survive subsequent generations.
const families=[
 ['Speed','rate','warp','pitch'],['Attack','start','length'],['Tone','base','width','q'],
 ['DNA','depth','memory','decay','accent','drift'],['Texture','grit','reverse','perhit','mutationOn'],
 ['A',...slotKeys[0]],['B',...slotKeys[1]],['C',...slotKeys[2]]
];
const mutable=[...families.flatMap(a=>a.slice(1)),'dna'];
function variationSet(parent,amount,seed,locks){
 let bits=seed>>>0;
 const rand=()=>((bits=Math.imul(bits,1664525)+1013904223>>>0)/4294967296);
 const signed=()=>rand()*2-1;
 const pick=a=>a[Math.floor(rand()*a.length)];
 const recipes=[[4,11,12,25],[1,19,24,28],[3,6,14,18,27],[2,10,15,16,23,26]];
 return Array.from({length:16},(_,i)=>{
    const v={...parent},row=i>>2,column=i%4;
    const strength=amount*(.4+.2*row);
    const bend=(k,a,l,h)=>v[k]=cl(parent[k]+a*strength,l,h);
    const multiply=(k,r,l,h)=>v[k]=cl(parent[k]*2**(strength*r),l,h);
    multiply('rate',signed()*(column===0?.85:.22),.25,2);
    multiply('warp',signed()*(column===0?1.4:.38),.25,4);
    bend('pitch',signed()*(column===0?7:2),-24,24);v.pitch=Math.round(v.pitch);
    multiply('length',signed()*(column===1?1.8:.6),25,10000);v.length=Math.round(v.length);
    bend('start',signed()*.015+(column===1?.1:.016)*rand(),0,.95);
    bend('base',signed()*.075+rand()*.1,0,1);bend('width',signed()*.25-.08,.15,1);bend('q',signed()*.24,0,.68);
    bend('depth',signed()*.35+.12,0,1);multiply('memory',signed()*1.5,20,1000);v.memory=Math.round(v.memory);
    for(const k of ['decay','accent','drift'])bend(k,signed()*.26+.12,0,1);
    if(rand()<strength*.65)v.grit=pick([0,1,2]);
    if(row===3&&column===0&&rand()<strength)v.reverse=1-parent.reverse;
    if(column===2&&strength>.28)v.perhit=1;
    const selected=column===3?2:column%3;
    slotKeys.forEach(([mode,character,mix,on],j)=>{
       if(j===selected||rand()<strength*.25){
         v[mode]=pick(recipes[row]);v[on]=1;
         v[mix]=cl(parent[mix]+strength*(.18+rand()*.63),0,.92);
       }else bend(mix,signed()*.22,0,1);
       bend(character,signed()*.62,0,1);
    });
    if(strength>0)v.mutationOn=1;
    if(!strength)return {...parent};
    for(const k of mutable)if(locks.includes(k))v[k]=parent[k];
    return v
 })
}
const labHTML=`<section id=lab hidden>
<div class="row"><b id=labName></b><small id=generation></small>
<button class=push id=original>Original</button><button id=undoVar>Undo keep</button>
<button id=newSet>New 16</button><button id=breed>Evolve</button><button id=keep class=on>Keep</button></div>
<div class=labGrid><div id=variations></div><aside>
<div class=row><b>Variation</b><output class=push id=strengthOut></output></div>
<input aria-label="Mutation amount" id=strength type=range min=1 max=100 value=55>
<div id=inspect></div><div class=row><b>Locks</b><button id=unlock class=push>Unlock all</button></div>
<div id=locks></div>
</aside></div>
<div class=row><span id=varHelp>Play a variation · ★ pins it · Evolve uses your selection as the next parent</span><button class=push id=back>Back to Play</button></div></section>`;
$('article').insertAdjacentHTML('afterend',labHTML);
let bank=null,selected=-1,labPad=-1;
function labSend(action,data={}){send('mutate',{action,pad:labPad,...data})}
function storeBank(){labSend('store',{json:JSON.stringify(bank)})}
function currentPatch(){
 const src=latest.pads[labPad];
 return Object.fromEntries(mutable.map(k=>[k,src[k]]))
}
function exitLab(){
 if(labPad>=0)labSend('exit');labPad=-1;bank=null;
 $('#lab').hidden=true;$('article').hidden=false
}
function openLab(){
 if(!ready)return;
 flush();labPad=pad;bank=null;selected=-1;
 $('#lab').hidden=false;$('article').hidden=true;
 $('#labName').textContent='Loading…';$('#variations').replaceChildren();
 $('#lab').inert=true;labSend('fetch')
}
function restoreBank(s){
 if(labPad<0||s.bankPad!==labPad)return;
 const name=s.pads[labPad].name;
 let old=null;
 try{old=JSON.parse(s.bankJSON)}catch{}
 const ok=o=>o&&mutable.every(k=>Number.isFinite(o[k]));
 if(old&&old.name===name&&ok(old.parent)&&ok(old.original)&&Array.isArray(old.items)&&old.items.length===16&&old.items.every(ok)&&Array.isArray(old.stars)&&Array.isArray(old.locks)){
   bank=old;bank.original=currentPatch();renderBank()
 }else{
   const parent=currentPatch();bank={name,original:parent,parent,stars:[],items:[],locks:[],amount:55,generation:0};
   generateSet(false)
 }
 $('#lab').inert=false;fit()
}
function generateSet(evolve){
 if(!bank)return;
 if(evolve&&selected>=0)bank.parent={...bank.items[selected]};
 else bank.parent=currentPatch();
 const seed=(latest.seed+Math.imul(++bank.generation,7919)+labPad*31991)>>>0;
 const next=variationSet(bank.parent,bank.amount/100,seed,bank.locks);
 bank.items=next.map((p,i)=>bank.stars.includes(i)?bank.items[i]:p);
 selected=-1;labSend('exit');storeBank();renderBank();
}
function audition(i){
 if(!bank)return;
 selected=i;
 labSend('listen',{patch:i<0?bank.original:bank.items[i],velocity:vel,slice:p.pick});
 renderBank()
}
function renderBank(){
 if(!bank)return;
 $('#labName').textContent=(group?'Pad '+num(labPad)+' / ':'')+bank.name;
 $('#generation').textContent='GEN '+bank.generation+' · '+bank.stars.length+' pinned';
 $('#strength').value=bank.amount;$('#strengthOut').textContent=bank.amount+'%';
 $('#undoVar').disabled=!bank.undo;$('#keep').disabled=$('#breed').disabled=selected<0;
 $('#original').classList.toggle('on',selected<0);
 const opts=$('#variations');opts.replaceChildren();
 bank.items.forEach((v,i)=>{
   const el=document.createElement('div'),b=document.createElement('button'),star=document.createElement('button');
   const modes=slotKeys.map(([m,c,k,on])=>v[on]&&v[k]&&v[m]?types[v[m]]:'');
   const title=v.mutationOn?(modes[Math.min(2,i%4)]||modes.find(Boolean)||'Dry'):'Bypass';
   const bars=[v.rate/2,v.warp/4,v.depth,v.width,v.q,v.drift,v.accent,v.characterA,v.intensityA,v.characterB,v.intensityB,v.CharC,v.MixC];
   b.innerHTML='<small>'+num(i)+' / '+keys[i].toUpperCase()+'</small><div class=barcode>'+bars.map(a=>'<i style="height:'+Math.round(3+32*cl(a))+'px"></i>').join('')+'</div><strong>'+title+'</strong><small>'+v.rate.toFixed(2)+'× · '+Math.round(v.length)+' ms</small>';
   b.classList.toggle('on',selected===i);b.onclick=()=>audition(i);
   star.textContent=bank.stars.includes(i)?'★':'☆';star.title='Pin across generations';
   star.onclick=()=>{bank.stars=bank.stars.includes(i)?bank.stars.filter(k=>k!==i):[...bank.stars,i];storeBank();renderBank()};
   el.append(b,star);opts.append(el)
 });
 const v=selected<0?bank.original:bank.items[selected];
 $('#inspect').innerHTML='<b>'+(selected<0?'ORIGINAL':'VAR '+num(selected))+'</b>　'+v.rate.toFixed(2)+'×　'+v.pitch+' st　'+(v.grit?['','26 kHz','13 kHz'][v.grit]:'Hi-Fi')+
 slotKeys.map(([m,c,k,on],i)=>'<div>'+'ABC'[i]+'　'+(v[on]?types[v[m]]:'Off')+'<span>'+Math.round(v[c]*100)+' / '+Math.round(v[k]*100)+'</span></div>').join('');
 const panel=$('#locks');panel.replaceChildren();
 for(const [label,...controls] of families){
   const row=document.createElement('div');panel.append(row);
   for(const k of [label,...controls]){
      const groupKey=k===label,targets=groupKey?controls:[k],locked=targets.every(t=>bank.locks.includes(t));
      const button=document.createElement('button');button.textContent=groupKey?label:({mutationOn:'FX on',perhit:'Hits',characterA:'Char',characterB:'Char',CharC:'Char',intensityA:'Mix',intensityB:'Mix',MixC:'Mix',recipeA:'Mode',recipeB:'Mode',RecipeC:'Mode',OnA:'On',OnB:'On',OnC:'On'})[k]||k;
      button.title='Lock '+k+' for the next generation';button.classList.toggle('on',locked);
      button.onclick=()=>{bank.locks=bank.locks.filter(n=>!targets.includes(n));if(!locked)bank.locks.push(...targets);storeBank();renderBank()};
      row.append(button)
   }
 }
}
$('#strength').oninput=e=>{bank.amount=+e.target.value;$('#strengthOut').textContent=bank.amount+'%'};
$('#strength').onchange=storeBank;
$('#newSet').onclick=()=>generateSet(false);
$('#breed').onclick=()=>generateSet(true);
$('#original').onclick=()=>audition(-1);
$('#unlock').onclick=()=>{bank.locks=[];storeBank();renderBank()};
$('#keep').onclick=()=>{
 if(!bank||selected<0)return;
 bank.undo={...bank.original};bank.original={...bank.items[selected]};
 labSend('keep',{patch:bank.original});selected=-1;storeBank();renderBank();
};
$('#undoVar').onclick=()=>{
 if(!bank?.undo)return;
 bank.original=bank.undo;bank.undo=null;labSend('keep',{patch:bank.original});selected=-1;storeBank();renderBank()
};
$('#back').onclick=()=>studioPage(0);
window.addEventListener('keydown',e=>{
 if(labPad<0||e.ctrlKey||e.altKey||e.metaKey)return;
 e.stopImmediatePropagation();if(e.repeat)return;
 if(e.key==='Escape')studioPage(0);
 else if(e.code==='Space'){e.preventDefault();audition(selected)}
 else if(keys.includes(e.key)&&e.key.length===1)audition(keys.indexOf(e.key))
},true);
