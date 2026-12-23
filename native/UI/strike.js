// The eight grooves are captured audio. Before the first hit the white line
// is a preview of the source's min/max pairs, not a simulated history.
const scope16=document.createElement('canvas'),face16=$('.sound');
scope16.id='strike16';scope16.width=384;scope16.height=126;
scope16.title='Pad output before master · last eight hits, up to 256 ms each. Click to edit the sample.';
$('#wave').before(scope16);
$('#view').insertAdjacentHTML('beforebegin','<button id="history16" class="on">Strike</button>');
$('#history16').title=scope16.title;
function memory16(on){
 face16.classList.toggle('memory16',on);
 $('#history16').classList.toggle('on',on);
 if(on){velocity.hidden=true;$('#wave').hidden=$('.tools').hidden=false;mark('#view',-1)}
 else requestAnimationFrame(wave)
}
$('#history16').onclick=()=>memory16(true);
$('#view').addEventListener('click',()=>memory16(false));
scope16.onclick=()=>$('#view').firstChild.click();
$('#modes').addEventListener('click',()=>{if(p.mode===1)scope16.click()});
memory16(true);
$('#library').insertAdjacentHTML('beforeend','<button id="print16" title="Show the synced resampling deck">Resample</button>');
$('#print16').onclick=()=>$('#print16').classList.toggle('on',main.classList.toggle('print16'));
for(const corner of ['tl','tr','bl','br'])main.insertAdjacentHTML('beforeend','<i class="bolt16 '+corner+'"></i>');
let sig16='';
function strikeDisplay(s){
 if(!scope16.offsetWidth)return;
 const voice=s.pads[pad],data=voice.trace||[],n=voice.hits||0;
 const key=[pad,n,voice.name,voice.wave?.slice(0,12),data.join('|')].join(':');
 if(key===sig16)return;
 sig16=key;
 const g=scope16.getContext('2d'),red='#ff5555',sky='#aaaaff';
 function line(x,y,u,v,col='white'){g.fillStyle=col;pixelLine15(g,Math.round(x),Math.round(y),Math.round(u),Math.round(v))}
 function rect(x,y,w,h,k){g.fillStyle=k;g.fillRect(x,y,w,h)}
 rect(0,0,384,126,'#0000aa');
 for(let i=0;i<384;i+=5)for(let j=0;j<126;j+=5)rect(i,j,1,1,'#3333cc');
 // Angled tape bed with eight read heads and perforated rails.
 for(let i=0;i<2;i++){
   const x=66+278*i;
   line(x,22,x-50,96);line(x+8,22,x-42,96);
   for(let j=0;j<8;j++){
    const u=x-j*6-1,y=31+j*9;
    rect(u,y-2,7,5,'black');rect(u+1,y-1,5,3,j>=8-n?'white':sky)
   }
 }
 line(75,21,344,21);line(24,105,289,105);
 for(let i=0;i<65;i++)line(24+i*4,107,24+i*4,i%8?109:112,sky);
 const idle=!n||!data.length;
 for(let j=0;j<8;j++){
  const row=data[(n+j)%8]||'',x=81-j*6,y=31+j*9;
  let prev=0;
  for(let i=0;i<256;i++){
   let z=0;
   if(!idle&&j>=8-n&&i<row.length)z=(row.charCodeAt(i)-80)*.58;
   if(idle&&j===7&&voice.wave?.length){
     const w=voice.wave,m=Math.floor(i*w.length/512)*2;
     z=20*(w[m+(i%2)]||0)
   }
   z=Math.round(Math.max(-28,Math.min(28,z)));
   const top=y-z;
   rect(x+i,top,1,122-top,'#0000aa');
   for(let k=top+1;k<y;k++)if(shade15(x+i,k,.33))rect(x+i,k,1,1,sky);
   if(i)line(x+i-1,y-prev,x+i,top,j===7?'white':(j>=8-n?sky:'#5555cc'));
   prev=z
  }
  line(x+257,y,x+263,y,sky)
 }
 // Moving stylus tracks the recorded extent. No transport animation at rest.
 const tip=39+Math.max(0,(data[(n+7)%8]?.length||0)-1);
 line(39,7,295,7);line(39,11,295,11,sky);
 rect(tip-5,4,11,11,'black');rect(tip-4,5,9,8,'white');
 rect(tip-2,6,5,5,'#aa0000');
 if(!idle)for(let y=15;y<99;y+=3)rect(tip,y,1,2,red);
 // Side-mounted numbered-by-position drum.
 for(let j=0;j<8;j++){
  const x=353,y=29+j*9;
  rect(x,y,21,7,'black');rect(x+1,y,18,5,j===(n+7)%8?'white':sky);
  for(let k=0;k<6;k++)rect(x+2+k*3,y+1,1,4,'#0000aa');
  if(n&&j===(n+7)%8)rect(x+7,y,5,5,'#aa0000')
 }
}
