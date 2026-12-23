// Pixel surfaces use a logical half-resolution grid. The browser draws all text separately.
const bayer15=[0,8,2,10,12,4,14,6,3,11,1,9,15,7,13,5];
function shade15(x,y,n){return 16*n>bayer15[(x&3)+4*(y&3)]+.5}
function pixelLine15(g,x,y,u,v){
 if(![x,y,u,v].every(Number.isFinite))return;
 let dx=Math.abs(u-x),sx=x<u?1:-1,dy=-Math.abs(v-y),sy=y<v?1:-1,e=dx+dy;
 for(;;){
   g.fillRect(x,y,1,1);if(x===u&&y===v)break;
   let d=2*e;if(d>=dy){e+=dy;x+=sx}if(d<=dx){e+=dx;y+=sy}
 }
}
function raster15(w,h,painter){
 const c=document.createElement('canvas');c.width=w;c.height=h;
 painter(c.getContext('2d'));return c
}
const logo15=raster15(24,24,g=>{
 for(let y=0;y<24;y++)for(let x=0;x<24;x++){
  const r=Math.hypot(x-11.5,y-11.5),a=Math.atan2(y-11.5,x-11.5);
  if(r>12||r<2)continue;
  if(r>11||r<4||Math.sin(4*a)<-.3||shade15(x,y,.44)){g.fillStyle='white';g.fillRect(x,y,1,1)}
 }
 g.fillStyle='#ff5555';pixelLine15(g,13,10,23,0)
});
$('.disc').replaceChildren(logo15);
const cross15=document.createElement('div');cross15.className='surface15';
xy.replaceWith(cross15);cross15.append(xy);
for(let i=0;i<4;i++){const lab=document.createElement('span');lab.textContent='ABCD'[i];cross15.append(lab)}
const side15=document.createElement('div');side15.className='rail15';
side15.innerHTML='<strong>XY</strong><output></output><output></output><button type=button>Center</button>';
box.insertAdjacentElement('afterend',side15);
const plane15=document.createElement('div');plane15.className='plane15';box.before(plane15);plane15.append(box,side15);
function center15(){
 $('#live').click();p.x=p.y=.5;send('xy',{x:.5,y:.5});drawTouch()
}
side15.lastChild.onclick=center15;side15.lastChild.title='Return both axes to the centre and stop take playback.';
const trail15=[];
let back15=null,last15=null;
function drawTouch(){
 if(!xy.clientWidth)return;
 const n=Math.max(16,Math.round(xy.clientWidth/2));
 if(!back15||back15.width!==n){
   xy.width=xy.height=n;
   back15=raster15(n,n,g=>{
     g.fillStyle='#fff';g.fillRect(0,0,n,n);
     for(let j=0;j<n;j++)for(let i=0;i<n;i++){
       let u=2*i/(n-1)-1,v=2*j/(n-1)-1;
       if(shade15(i,j,.25*Math.hypot(u,v))){
         g.fillStyle=u>0&&v>0?'#aa0000':'#b4b4b4';g.fillRect(i,j,1,1)
       }
     }
     g.fillStyle='#888';for(let j=0;j<n;j+=2){g.fillRect(n>>1,j,1,1);g.fillRect(j,n>>1,1,1)}
   })
 }
 if(last15!==p){trail15.length=0;last15=p}
 const g=xy.getContext('2d'),point=t=>Math.round(cl(t)*(n-1)),x=point(p.x),y=point(p.y);
 g.drawImage(back15,0,0);
 if(p.run||record||p.savedLengths?.[p.take]&&p.takes[p.take].length){
   const path=p.takes[p.take];g.fillStyle='#000';
   for(let i=0;i<path.length;i++){
     let [a,b]=path[i];
     if(i)pixelLine15(g,point(path[i-1][0]),point(path[i-1][1]),point(a),point(b));
     else g.fillRect(point(a),point(b),1,1)
   }
 }
 trail15.push([x,y]);if(trail15.length>48)trail15.shift();
 g.fillStyle='#a00';
 for(let i=0;i<trail15.length;i+=2)g.fillRect(...trail15[i],1,1);
 for(let i=1;i<n;i+=3){g.fillRect(i,y,1,1);g.fillRect(x,i,1,1)}
 g.fillStyle='#000';g.fillRect(x-4,y-4,9,9);g.fillStyle='#fff';g.fillRect(x-3,y-3,7,7);
 g.fillStyle='#a00';g.fillRect(x-2,y-2,5,5);
 const current=latest?.pads?.[pad],saved=current?.corners||0;
 for(let i=0;i<4;i++){
   cross15.children[i+1].classList.toggle('stored',!!(saved&(1<<i)));
   box.children[i+1].classList.toggle('active',i===0?p.rev:i===2?$('#rec').checked:false)
 }
 const show=(el,t)=>{if(el.textContent!==t)el.textContent=t};
 show(side15.firstChild,record?'● REC':p.run?'▶ LOOP':current?.blend?'BLEND':Math.hypot(p.x-.5,p.y-.5)<.005?'NEUTRAL':'MORPH');
 show(side15.children[1],'X '+Math.round(p.x*100).toString().padStart(3,'0'));
 show(side15.children[2],'Y '+Math.round(p.y*100).toString().padStart(3,'0'))
}
function steer15(e){
 let [x,y]=pos(e);
 if(Math.hypot(x-.5,y-.5)<.055)x=y=.5;
 p.x=x;p.y=y;send('xy',{x,y})
}
// A second click recentres without writing another take.
xy.onpointerdown=e=>{
 if(e.detail>=2){center15();return}
 xy.setPointerCapture(e.pointerId);
 if(!manualTake){p.run=false;send('recall',{slot:0})}
 steer15(e)
};
xy.onpointermove=e=>{
 if(!xy.hasPointerCapture(e.pointerId)||!e.buttons)return;
 if(!manualTake&&!record&&$('#rec').checked)beginTake(0,e.shiftKey);
 steer15(e)
};
xy.ondblclick=center15;
function wave(){
 const el=$('#wave');if(!el.clientWidth||!peaks.length)return;
 const [a,b]=range(),ch=p.mode===1,w=el.clientWidth,h=el.clientHeight;
 const signature=[w,h,a,b,p.mode,p.pick,p.values[2],p.cuts.join(','),p.duration].join('/');
 if(wave.sig!==signature||wave.data!==peaks){
  wave.sig=signature;wave.data=peaks;
  const cols=Math.floor(w/2),rows=Math.floor((h-23)/2),mid=rows>>1;
  wave.surface=raster15(cols,rows,g=>{
    g.fillStyle='#fff';g.fillRect(0,0,cols,rows);
    for(let i=0;i<cols;i++){
      const t=i/cols,inside=t>=a&&t<b;
      if(!inside){g.fillStyle='#c0c0c0';for(let j=0;j<rows;j++)if(shade15(i,j,.4))g.fillRect(i,j,1,1)}
      if(i%Math.round(cols/16)===0){
        g.fillStyle='#aaa';for(let j=2;j<rows;j+=3)g.fillRect(i,j,1,1)
      }
      const [lo,hi]=peaks[Math.floor(t*peaks.length)],top=mid-Math.round(hi*mid*.92),base=mid-Math.round(lo*mid*.92);
      g.fillStyle=inside?'#000':'#777';
      for(let j=top;j<=base;j++)if(j===top||j===base||shade15(i,j,.9-.5*Math.abs(j-mid)/mid))g.fillRect(i,j,1,1);
      g.fillRect(i,mid,1,1)
    }
  })
 }
 const [g]=canvas(el);g.imageSmoothingEnabled=false;g.drawImage(wave.surface,0,0,w,h-23);
 g.font='12px Consolas';g.fillStyle='#333';
 for(let i=0;i<8;i++){g.fillText((i/8*(p.duration||p.data.length/p.sr)).toFixed(2)+'s',i*w/8+5,h-6);g.fillRect(i*w/8,h-22,1,10)}
 const m=ch?p.cuts:[a,b];m.forEach((v,i)=>{
   let x=Math.round(cl(v*w,1,w-2));g.fillStyle=v===a||v===b?'#a00':'#555';g.fillRect(x,0,2,h-22);
   if(i<m.length-1&&(m[i+1]-v)*w>25){g.fillRect(x,0,25,16);g.fillStyle='white';g.fillText(ch?num(i):'IN',x+5,12)}
 });
 if(p.values[2]>0){let x=Math.round(w*(a+(b-a)*p.values[2]/100));g.fillStyle='#a00';g.fillRect(x,0,2,h-22);g.fillRect(x-4,h-29,10,7)}
 if(playhead?.v===p){let t=(context.currentTime-playhead.t)/playhead.d;if(t<1||playhead.loop){g.fillStyle='#a00';g.fillRect(w*(playhead.a+(playhead.b-playhead.a)*(t%1)),0,2,h)}}
}

// Apply a single dithered coating to the physical control faces.
const knobFace15=raster15(32,32,g=>{
 g.fillStyle='white';g.fillRect(0,0,32,32);
 for(let y=0;y<32;y++)for(let x=0;x<32;x++){
   const r=Math.hypot(x-15.5,y-15.5);
   if(r<3||shade15(x,y,Math.max(0,(x+y-20)/64)*(r>12?1.5:.6))){
     g.fillStyle=r<3?'black':'#777';g.fillRect(x,y,1,1)
   }
 }
});
main.style.setProperty('--coat','url('+knobFace15.toDataURL()+')');
const hover15=document.createElement('span');hover15.id='helpLine15';hover15.hidden=true;
$('#msg').after(hover15);
const tip15=$('#help13');
new MutationObserver(()=>{
 const text=tip15.textContent;
 hover15.hidden=tip15.hidden||!text;
 $('#msg').hidden=!hover15.hidden;
 hover15.textContent='> '+text;
}).observe(tip15,{attributes:true,attributeFilter:['hidden'],childList:true});
function drawMapping15(a){
 const c=grid14,w=576,h=150;
 if(c.width!==w||c.height!==h){c.width=w;c.height=h}
 const g=c.getContext('2d'),prefix=lane14?'BNode':'Node',step=lane14?a.StepsB:a.Steps,bend=lane14?a.BendB:a.Bend;
 g.fillStyle='#fff';g.fillRect(0,0,w,h);
 for(let i=0;i<16;i++){
   g.fillStyle=i%4?'#b4b4b4':'#777';
   for(let y=0;y<h;y+=3)g.fillRect(i*36,y,1,1);
   for(let y=15;y<h;y+=30){
     g.fillStyle=i%4?'#aaa':'#000';g.fillRect(i*36-1,y,3,1);g.fillRect(i*36,y-1,1,3)
   }
 }
 let last=0;
 for(let x=0;x<w;x++){
   const i=Math.floor(x/36),t=x/36-i,v=a[prefix+i],u=a[prefix+((i+1)%16)];
   const y=Math.round(75-72*(v+(step?0:(u-v)*(t+bend*t*(1-t)))));
   g.fillStyle='#555';
   for(let j=y;j<h;j++)if(shade15(x,j,.05+.25*(h-j)/h))g.fillRect(x,j,1,1);
   g.fillStyle='#000';
   if(x%2===0)g.fillRect(x,75,1,1);
   if(x)pixelLine15(g,x-1,last,x,y);
   if(x%36===0)g.fillRect(x-2,y-2,5,5);
   last=y
 }
 const play=Math.round((lane14?a.phaseB:a.phase14)*(w-1));
 g.fillStyle='#a00';g.fillRect(play,0,1,h);g.fillRect(play-3,0,7,5)
}
