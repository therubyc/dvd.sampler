$('header').insertAdjacentHTML('afterend',`<section id="library">
 <b id=destination></b><span id=importHere></span>
 <button id=draw>Random</button>
 <button id=choose>Folder…</button><span id=rootName></span>
 <button id=cancelKit hidden>Cancel</button>
 ${group?'<div id=whole><select id=match aria-label="Fill method"><option value="match">Match names</option><option value="random">Random kit</option></select><button id=fillKit>Fill 16</button></div>':'<small>C3 = MIDI 60</small>'}
 <div id=tune><label for=pitch>Pitch</label><button id=down>−</button><input id=pitch type=range min=-24 max=24 step=1 value=0><button id=up>+</button><button id=zero title="Reset pitch">0 st</button></div>
</section>`);
$('#importHere').replaceWith($('#load'));
$('#load').title='Open one audio file on the selected pad';
$('#draw').title='One random sample on this pad. Choose a folder on first use.';
$('#choose').title='Change the source folder without replacing sounds';
function mode(){return group?$('#match').value:'random'}
if(group){
 $('#match').onchange=()=>send('folderMode',{mode:mode()});
 $('#fillKit').onclick=()=>send('fillFolder',{mode:mode()});
 $('#fillKit').title='Replace the kit from this folder using the selected method';
}
$('#choose').onclick=()=>send('folder',{mode:mode()});
$('#draw').onclick=()=>send('randomOne',{mode:mode()});
$('#cancelKit').onclick=()=>send('cancelFolder');
function showPitch(n){
 $('#pitch').value=n;$('#zero').textContent=(n>0?'+':'')+n+' st'
}
let tuningUntil=0;
function tune(n){
 n=Math.min(24,Math.max(-24,n));showPitch(n);
 send('control',{key:'pitch',value:n});tuningUntil=performance.now()+240
}
$('#pitch').oninput=e=>tune(+e.target.value);
$('#down').onclick=()=>tune(+$('#pitch').value-1);
$('#up').onclick=()=>tune(+$('#pitch').value+1);
$('#pitch').ondblclick=$('#zero').onclick=()=>tune(0);
function library(s){
 if(group&&document.activeElement!==$('#match'))$('#match').value=s.fillMode;
 if(group)$('#fillKit').disabled=!!s.kitBusy;
 $('#destination').textContent=group?'PAD '+num(pad):'SAMPLE';
 $('#rootName').textContent=s.folder||'No folder selected';
 $('#rootName').title=s.folder||'Choose a folder for Random';
 $('#draw').disabled=$('#choose').disabled=$('#load').disabled=!!s.kitBusy;
 $('#cancelKit').hidden=!s.kitBusy;
 if(!dragging&&performance.now()>tuningUntil)showPitch(s.pads[pad].pitch);
 if(s.status&&s.status!==library.last){msg(s.status);library.last=s.status}
}
function dropTarget(e){return group&&e.target.closest('#bank button')||$('#wave')}
function clearTarget(){document.querySelectorAll('.dropTarget').forEach(el=>el.classList.remove('dropTarget'))}
window.addEventListener('dragover',e=>{
 if(!e.dataTransfer.types.includes('Files'))return;
 e.preventDefault();e.stopPropagation();clearTarget();
 e.dataTransfer.dropEffect=latest?.kitBusy||labPad>=0?'none':'copy';
 dropTarget(e).classList.add('dropTarget')
},true);
window.addEventListener('dragleave',e=>{if(!e.relatedTarget)clearTarget()});
window.addEventListener('drop',async e=>{
 if(!e.dataTransfer.types.includes('Files'))return;
 e.preventDefault();e.stopPropagation();clearTarget();
 if(!ready||latest.kitBusy||labPad>=0)return;
 const target=[...$('#bank').children].indexOf(dropTarget(e));
 const first=target<0?pad:target;
 const files=Array.from(e.dataTransfer.files).slice(0,group?16-first:1);
 for(const [i,file] of files.entries()){
   if(!file.size||file.size>20971520){msg('Use audio up to 20 MB');continue}
   const r=new FileReader();
   try{
    await new Promise((ok,fail)=>{r.onload=ok;r.onerror=fail;r.readAsDataURL(file)});
    send('drop',{pad:first+i,name:file.name,audio:r.result.split(',')[1]});
   }catch{msg('Cannot read this file')}
 }
},true);
const box=document.createElement('div');box.id='xybox';xy.replaceWith(box);box.append(xy);
const corners=['REV','PLAY','REC','STOP'];
corners.forEach((v,i)=>{
 const b=document.createElement('button');b.textContent=v;
 b.onclick=()=>[$('#reverse'),$('#play'),$('#rec'),$('#stop')][i].click();
 b.title=['Reverse sample','Play selection','Enable gesture recording on touch','Stop voices'][i];box.append(b)
});
function drawTouch(){
 const [g,w,h]=canvas(xy),u=w/2,v=h/2,x=p.x*w,y=p.y*h;
 const ink='#141c43',blue='#172fa6';
 for(let i=0;i<4;i++){
  const on=i===0?p.rev:i===2?$('#rec').checked:false;
  box.children[i+1].classList.toggle('active',on);
  g.save();g.translate(i%2?w:0,i>1?h:0);g.scale(i%2?-1:1,i>1?-1:1);
  g.beginPath();g.moveTo(1,1);g.lineTo(u*.84,1);g.lineTo(u*.84,6);
  g.bezierCurveTo(u*.38,v*.12,u*.24,v*.42,u*.19,v*.82);
  g.lineTo(1,v*.82);g.closePath();g.fillStyle=on?blue:'#e7e7e2';g.fill();
  g.strokeStyle=on?blue:ink;g.lineWidth=2;g.stroke();g.restore()
 }
 g.fillStyle='#858eab';
 for(let i=-14;i<=14;i++)for(let j=-9;j<=9;j++)if((i/14)**2+(j/9)**2<=1.01)g.fillRect(u-1+i*w/31,v-1+j*h/21,2.4,2.4);
 g.fillStyle=ink;g.fillRect(x-1,0,2,h);g.fillRect(0,y-1,w,2);
 const a=p.takes[p.take];g.beginPath();for(const [ax,ay] of a)g.lineTo(ax*w,ay*h);g.strokeStyle='#ed5926';g.lineWidth=2;g.stroke();
 g.fillStyle=record?'#ed5926':blue;
 for(let j=-6;j<=6;j++){const r=Math.round(Math.sqrt(42-j*j));g.fillRect(x-r*2,y+j*2,4*r,2)}
 g.fillStyle='#fff';g.fillRect(x-2,y-2,4,4);
}

