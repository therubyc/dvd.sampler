const $=s=>document.querySelector(s),cl=(v,a=0,b=1)=>Math.max(a,Math.min(b,v)),num=i=>String(i+1).padStart(2,'0'),msg=t=>$('#msg').textContent=t;
function beat(){
 const sr=44100,data=new Float32Array(sr*2);
 [0,2,1,6,0,3,1,2,0,2,4,0,5,6,1,3].forEach((k,i)=>{
 const d=sample(kinds[k],+(i>7)).data;
 for(let j=0;j<d.length&&j+i*5512<data.length;j++)data[j+i*5512]+=d[j]*(k===2?.62:1);
 });return {data,sr,name:'Blue Room  /  120 BPM.wav'}
}
function voice(i){
 const s=i<0?beat():sample(kinds[i%8],+(i>=8));
 return {...s,mode:i<0?1:0,cuts:[0,1],pick:0,lo:0,hi:1,rev:false,dna:true,values:[1,1,0,0,1,.09,18,380,16,8,5],bounds:[1,41,86,116,128],zones:[[1,28,44,36],[0,0,94,83],[2,46,100,98],[3,72,78,100]],takes:Array.from({length:8},()=>[]),take:0,x:.5,y:.5,run:false,last:0,drift:0,method:0,eq:16,sens:68}
}
let solo=voice(-1),kit=Array.from({length:16},(_,i)=>voice(i)),p=solo,group=false,pad=0,zone=2,context,voices=[],drag,record,playhead,peaks=[],vel=96;
const buttons=(s,n,click)=>{const a=$(s);a.replaceChildren();for(let i=0;i<n;i++){let b=document.createElement('button');b.textContent=num(i);b.onclick=()=>click(i);a.append(b)}};
const mark=(s,i)=>[...$(s).children].forEach((b,k)=>b.classList.toggle('on',i===k));
function chop(){
 let cuts=[0],d=p.data;
 if(p.method){for(let i=1;i<p.eq;i++)cuts.push(i/p.eq)}
 else{
 const n=Math.max(1,Math.floor(p.sr*.005)),env=[];
 for(let i=0;i<d.length;i+=n){let e=0;for(let j=i;j<Math.min(d.length,i+n);j++)e+=d[j]*d[j];env.push(Math.sqrt(e/n))}
 let avg=0,peak=0;for(let e of env)peak=Math.max(peak,e);
 for(let i=0;i<env.length-1;i++){let e=env[i];if(e>peak*(.012+.16*(1-p.sens/100))&&e>avg*(3.8-p.sens*.029)&&e>env[i-1]*1.35&&i*n/d.length-cuts.at(-1)>.055*p.sr/d.length&&cuts.length<64)cuts.push(i*n/d.length);avg=.81*avg+.19*e}
 }
 p.cuts=[...cuts,1];p.pick=0;page=0
}
let page=0;chop();
function range(v=p,i=v.pick){return v.mode===1?[v.cuts[i],v.cuts[i+1]]:[v.lo,v.hi]}
function canvas(el){const w=el.clientWidth,h=el.clientHeight;if(el.width!==w*2||el.height!==h*2){el.width=w*2;el.height=h*2}let c=el.getContext('2d');c.setTransform(2,0,0,2,0,0);c.clearRect(0,0,w,h);return [c,w,h]}
function cache(){peaks=[];const d=p.data;for(let i=0;i<1800;i++){let lo=0,hi=0;for(let j=Math.floor(i*d.length/1800);j<(i+1)*d.length/1800&&j<d.length;j++){lo=Math.min(lo,d[j]);hi=Math.max(hi,d[j])}peaks.push([lo,hi])}}
function wave(){
 let [c,w,h]=canvas($('#wave')),[a,b]=range(),ch=p.mode===1;
 c.fillStyle='#ff783421';c.fillRect(a*w,0,(b-a)*w,h);
 c.font='11px Consolas';c.fillStyle='#91b6d2';
 for(let i=0;i<8;i++){c.fillText((i/8*p.data.length/p.sr).toFixed(2)+'s',i*w/8+5,h-7);c.fillRect(i*w/8,h-20,1,10)}
 c.fillStyle='#435266';c.fillRect(0,h/2,w,1);
 for(let i=0;i<1800;i++){let [lo,hi]=peaks[i];c.fillStyle=i/1800>=a&&i/1800<b?'#ff9654':'#a0d4ea';c.fillRect(i*w/1800,h/2-hi*h*.47,1,(hi-lo)*h*.47)}
 let m=ch?p.cuts:[a,b];m.forEach((v,i)=>{let x=cl(v*w,1,w-2);c.fillStyle=v===a||v===b?'#ff864a':'#597084';c.fillRect(x,0,1,h-22);c.fillRect(x-3,0,7,6);if(i<m.length-1&&(m[i+1]-v)*w>22)c.fillText(ch?num(i):'IN',x+5,16)});
 if(playhead?.v===p){let t=(context.currentTime-playhead.t)/playhead.d;if(t<1||playhead.loop){c.fillStyle='#fff';c.fillRect(w*(playhead.a+(playhead.b-playhead.a)*(t%1)),0,2,h)}}
}
const pos=e=>{let r=e.currentTarget.getBoundingClientRect();return [cl((e.clientX-r.left)/r.width),cl((e.clientY-r.top)/r.height)]};
$('#wave').onpointerdown=e=>{
 const x=pos(e)[0],ch=p.mode===1,arr=ch?p.cuts:[p.lo,p.hi],i=arr.findIndex(t=>Math.abs(t-x)<9/e.currentTarget.clientWidth);
 if(i>=0&&(!ch||i&&i<arr.length-1)){drag=i;e.currentTarget.setPointerCapture(e.pointerId)}
 else if(ch){p.pick=cl(p.cuts.findIndex(t=>t>x)-1,0,p.cuts.length-2);page=Math.floor(p.pick/16);drawPads();hit(p,p.pick)}
 else hit(p,0)
};
$('#wave').onpointermove=e=>{if(drag==null)return;let x=pos(e)[0];if(p.mode===1)p.cuts[drag]=cl(x,p.cuts[drag-1]+.0001,p.cuts[drag+1]-.0001);else if(drag===0)p.lo=Math.min(x,p.hi-.001);else p.hi=Math.max(x,p.lo+.001)};
$('#wave').onlostpointercapture=()=>drag=null;
$('#wave').ondblclick=e=>{if(p.mode!==1)return;let x=pos(e)[0],i=p.cuts.findIndex(t=>Math.abs(t-x)<8/e.currentTarget.clientWidth);if(i>0&&i<p.cuts.length-1)p.cuts.splice(i,1);else if(i<0&&p.cuts.length<65)p.cuts.push(x);p.cuts.sort((a,b)=>a-b);p.pick=0;page=0;drawPads()};
function stop(){voices.forEach(o=>{try{o.src.stop()}catch{}});voices=[];playhead=null}
function hit(v,i=0,velocity=vel){
 if(!context)context=new AudioContext();context.resume();
 if(v.mode===3)for(const o of voices)if(o.v===v)o.src.stop();
 let [a,b]=range(v,i),[rate,warp,offset,base,width,q,depth,memory,decay,accent,drift]=v.values;
 const z=v.bounds.findIndex(n=>n>velocity)-1,[fx,amount,tail,level]=v.zones[z],amt=amount/100;
 a+=(b-a)*offset/100;
 const t=context.currentTime,history=v.last?Math.exp(-(t-v.last)*1000/memory):0,r=Math.random()*2-1;
 v.last=t;v.drift=.85*v.drift+.15*r;depth=v.dna?depth/100:0;
 const ratio=rate*2**((v.mode===2?(i-5)/12:0)+depth*v.drift*drift/100);
 let n=Math.max(1,Math.floor((b-a)*v.data.length)),buf=context.createBuffer(1,Math.max(1,Math.round(n*warp)),v.sr),d=buf.getChannelData(0);
 let start=Math.floor(a*v.data.length),g=Math.max(8,Math.min(Math.round(v.sr*.042),Math.floor(n/4)));
 function read(k){if(k<0||k>=n)return 0;return v.data[start+((v.rev!==(fx===5))?n-1-k:k)]||0}
 for(let j=0;j<d.length;j++){
 const u=j%g/g,f=j/warp,h=1-1/warp,w=.5-.5*Math.cos(u*2*Math.PI);
 let x=warp===1?read(j):w*read(Math.round(f+u*g*h))+(1-w)*read(Math.round(f+(u<.5?u+.5:u-.5)*g*h));
 if(fx===5&&warp===1)x=x*amt+read(n-1-j)*(1-amt);if(fx===1)x=x*(1-amt)+amt*Math.round(x*32)/32;
 if(fx===2)x=Math.tanh(x*(1+amt*3*Math.exp(-j/v.sr/.025)));
 if(fx===3)x=x*(1-amt)+amt*read(j%Math.max(1,Math.round(v.sr*(.09-.07*amt))));
 d[j]=x*Math.min(1,j/16,(d.length-1-j)/60);
 }
 let src=context.createBufferSource(),hp=context.createBiquadFilter(),lp=context.createBiquadFilter(),gain=context.createGain();
 src.buffer=buf;src.loop=v.mode===3;src.playbackRate.value=ratio;hp.type='highpass';hp.frequency.value=20*900**base;lp.type='lowpass';lp.Q.value=hp.Q.value=q*12-3;
 if(fx===4){src.detune.setValueAtTime(amt*1200,t);src.detune.linearRampToValueAtTime(0,t+.09)}
 const dur=buf.duration/ratio,volume=.72*level/100*(velocity/127)**.55*(1+depth*(.31*r-.15*history+(velocity>=100?accent/100:0)));
 gain.gain.value=volume;
 if(!src.loop)gain.gain.setTargetAtTime(0,t+dur*.008,Math.max(.003,dur*tail/180*(1+depth*r*decay/140)));
 src.connect(hp).connect(lp).connect(gain).connect(context.destination);
 let o={src,v,lp,ratio};voices.push(o);if(voices.length>24)voices.shift().src.stop();src.onended=()=>voices=voices.filter(k=>k!==o);mod(o);src.start();playhead={v,a,b,t,d:dur,loop:src.loop};
 if(v===p){mark('#pads',v.mode===0?Math.floor(velocity/8):i-page*16);$('#msg').textContent=['Ghost','Body','Hard','Break'][z]+'  /  velocity '+velocity+'  /  '+$('#fx').options[fx].text}
}
function mod(o){const v=o.v; o.src.playbackRate.setTargetAtTime(o.ratio*2**((v.x-.5)*1.5),context.currentTime,.01);o.lp.frequency.setTargetAtTime(Math.min(20000,20*900**v.values[3]*2**(10*cl(v.values[4]+(.5-v.y)*1.6))),context.currentTime,.012)}

