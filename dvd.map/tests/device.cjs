// Runs the real patch cords and the real script against small stand-ins for the Max objects. Not a test in Max or Live.
const A=require('assert/strict'),fs=require('fs'),path=require('path'),vm=require('vm');
const D=path.resolve(__dirname,'../device'),raw=fs.readFileSync(D+'/dvd.map.amxd');
A.equal(raw.toString('latin1',0,4),'ampf');A.equal(raw.toString('latin1',8,12),'mmmm');A.equal(raw.readUInt32LE(28),raw.length-32);
const P=JSON.parse(raw.toString('utf8',32,raw.length-1)).patcher,box={},cords={};
P.boxes.forEach(b=>box[b.box.id]=b.box);P.lines.forEach(l=>{const s=l.patchline.source,d=l.patchline.destination;(cords[s[0]+':'+s[1]]=cords[s[0]+':'+s[1]]||[]).push([d[0],d[1],box[d[0]].patching_rect[0]]);});
function world(){
 let time=0;const st={},notes=[],ui=[],timers=[],T={on:0,ticks:0,bpm:120};
 const ev=(s,v)=>{const names=Object.keys(v);return Function(...names,'floor','int','return '+s)(...names.map(n=>v[n]),Math.floor,x=>Math.trunc(x));};
 const out=(id,o,m)=>{(cords[id+':'+o]||[]).slice().sort((a,b)=>b[2]-a[2]).forEach(c=>recv(c[0],c[1],m));};
 const js={outlet:(o,...a)=>out('js',o,Array.isArray(a[0])?a[0]:a),patcher:{filepath:'/x y/dvd.map.amxd'},Task:function(f,o){this.schedule=ms=>{this.t={at:time+ms,f:()=>f.call(o)};timers.push(this.t);};this.cancel=()=>{const i=timers.indexOf(this.t);if(i>=0)timers.splice(i,1);};}};
 vm.createContext(js);vm.runInContext('Math.imul=undefined;'+fs.readFileSync(D+'/dvd.map.js','utf8'),js);
 function recv(id,i,m){const b=box[id],s=st[id]=st[id]||{},n=typeof m[0]==='number';if(b.maxclass==='message')return out(id,0,b.text.split(' ').map(x=>isNaN(x)?x:+x));
  if(b.maxclass==='jweb'){ui.push(m);return;}
  if(b.maxclass.startsWith('live.')){const p=b.saved_attribute_attributes.valueof;if(s.v===undefined)s.v=p.parameter_initial[0];if(n)s.v=Math.max(p.parameter_mmin,Math.min(p.parameter_mmax,m[0]));return out(id,0,[s.v]);}
  const [c,...a]=b.text.split(' ');switch(c){
  case't':for(let k=a.length-1;k>=0;k--)out(id,k,a[k]==='b'?['bang']:m);return;
  case'metro':s.on=m[0];world.metro=()=>out(id,0,['bang']);return;
  case'transport':out(id,7,[T.ticks]);out(id,6,[T.on]);out(id,4,[T.bpm]);return;
  case'sel':return n&&m[0]===+a[0]?out(id,0,['bang']):out(id,1,m);
  case'float':if(i)s.v=m[0];else out(id,0,[n?m[0]:s.v]);return;
  case'expr':return out(id,0,[ev(b.text.slice(5).replace(/\$f1/g,'f1'),{f1:m[0]})]);
  case'change':if(s.v===undefined)s.v=+(a[0]||0);if(m[0]==='set'){s.v=m[1];return;}if(m[0]!==s.v){s.v=m[0];out(id,0,m);}return;
  case'if':if(i){s.f2=m[0];return;}if(ev(b.text.slice(3).split(' then ')[0].replace(/\$i1/g,'i1').replace(/\$f2/g,'f2'),{i1:m[0],f2:s.f2||0}))out(id,0,m);return;
  case'%':return out(id,0,[m[0]%+a[0]]);
  case'coll':if(m.length>1){A(m.length<250,'list '+m.length);(s.d=s.d||{})[m[0]]=m.slice(1);}else if(s.d&&s.d[m[0]])out(id,0,s.d[m[0]]);return;
  case'zl':for(let k=0;k<m.length;k+=3)out(id,0,m.slice(k,k+3));return;
  case'route':{const k=a.findIndex(x=>String(m[0])===x);return k<0?out(id,a.length,m):out(id,k,m.length>1?m.slice(1):['bang']);}
  case'unpack':for(let k=2;k>=0;k--)out(id,k,[m[k]]);return;
  case'*':if(i)s.f=m[0];else out(id,0,[m[0]*(s.f===undefined?+a[0]:s.f)]);return;
  case'pipe':if(m[0]==='clear'){timers.filter(t=>t.pipe).forEach(t=>timers.splice(timers.indexOf(t),1));return;}if(i){s[i]=m[0];return;}{const e=[m[0],s[1]];timers.push({at:time+s[2],pipe:1,f:()=>{out(id,1,[e[1]]);out(id,0,[e[0]]);}});}return;
  case'makenote':if(m[0]==='stop')return;if(i){s[i]=m[0];return;}out(id,1,[s[1]]);out(id,0,m);return;
  case'noteout':if(i)s.v=m[0];else notes.push([time,m[0],s.v,T.ticks]);return;
  case'prepend':return out(id,0,[...a,...m]);case'deferlow':return out(id,0,m);
  case'js':{const f=m[0];return typeof js[f]==='function'?js[f](...m.slice(1)):js.anything();}
  default:throw Error(c);}}
 const run=(ms,h)=>{for(let k=0;k<ms;k++){time++;for(let g=0;g<2000;g++){timers.sort((x,y)=>x.at-y.at);if(!timers.length||timers[0].at>time)break;timers.shift().f();}if(T.on){T.ticks+=T.bpm*480/60000;if(h)h(T);}world.metro&&world.metro();}};
 out('loaded',0,['bang']);run(400);
 return{T,run,notes,ui,js,send:(...m)=>recv('js',0,m),out,st,play:t=>{T.ticks=t;T.on=1;},stop:()=>{T.on=0;}};
}
let n=0;const test=(t,f)=>{f();n++;console.log('PASS',t);};
const want=(w,from,to)=>{const l=[],d=w.st.table.d;for(let s=from;s<to;s++){const e=d[s%1024];for(let k=0;k<e.length;k+=3)if(e[k])l.push([e[k],e[k+1],(s+e[k+2])*120]);}return l;};
const same=(w,from,to)=>{const a=w.notes.map(x=>[x[1],x[2],x[3]]),b=want(w,from,to);A.equal(a.length,b.length,a.length+' notes, expected '+b.length);
 const key=x=>x[0]+':'+x[1];A.deepEqual(a.map(key).sort(),b.map(key).sort());const srt=q=>q.slice().sort((x,y)=>x[2]-y[2]);const p=srt(a),q=srt(b);p.forEach((x,i)=>A(Math.abs(x[2]-q[i][2])<4,'late by '+(x[2]-q[i][2])));};
test('64 bars are in the table shortly after loading, UI file is asked for next to the device',()=>{const w=world();A.equal(Object.keys(w.st.table.d).length,1024);A(w.ui.some(m=>m[0]==='readfile'&&m[1]==='/x y/dvd.map.html'));});
test('from the first bar every note comes once and within 4 ticks (about 4 ms)',()=>{const w=world();w.play(-.96);w.run(16000);w.stop();w.run(50);same(w,0,128);});
test('start in the middle of a bar and jump while playing',()=>{const w=world();w.play(16*120*5+6*120-.96);w.run(1000);w.T.ticks=16*120*40-.96;w.run(1000);w.stop();w.run(5);const a=want(w,86,94).concat(want(w,640,648));A.equal(w.notes.length,a.length);});
test('one-bar loop: no double and no missing notes over eight rounds',()=>{const w=world();w.play(16*120*2-.96);w.run(16000,T=>{if(T.ticks>=16*120*3-.001)T.ticks-=16*120;});const per=want(w,32,48).length;A(Math.abs(w.notes.length-per*8)<=1,w.notes.length+' '+per);});
test('stop drops waiting notes and the next start plays the first sixteenth again',()=>{const w=world();w.play(-.96);w.run(20);const k=w.notes.length;A(k>0);w.stop();w.run(300);A.equal(w.notes.length,k);w.play(-.96);w.run(20);A.equal(w.notes.length,2*k);});
test('every genre plays, also at 174 BPM with full swing',()=>{const w=world();for(let g=0;g<10;g++){w.send('control','genre',g);w.send('control','swing',1);w.send('control','x',1);w.run(300);w.notes.length=0;w.T.bpm=174;w.play(-.96);w.run(3000);w.stop();w.run(50);A(w.notes.length>20,g+':'+w.notes.length);A(w.notes.every(e=>e[1]>=36&&e[1]<=47&&e[2]>=1&&e[2]<=127));}});
test('choosing a genre loads its swing; recall of a Set does not touch swing',()=>{const w=world();w.send('control','genre',1);A.equal(w.js.S.swing,.55);w.send('control','swing',.1);w.send('state','genre',2);A.equal(w.js.S.swing,.1);});
test('mute, density 0 and MONO reach the notes',()=>{const w=world();w.send('control','m1',1);w.send('control','hats',0);w.run(300);let l=want(w,0,1024);A(!l.some(e=>e[0]===36||e[0]===42||e[0]===43));w.send('control','m1',0);w.send('control','mono',2);w.run(300);for(let s=0;s<1024;s++)A(new Set(w.st.table.d[s].filter((x,i)=>i%3===0)).size<=1);});
test('FILL NOW changes only the current bar and is gone afterwards',()=>{const w=world();w.send('control','every',0);w.run(300);const before=JSON.stringify(w.st.table.d);w.play(16*120*3-.96);w.run(500);w.send('control','now',1);w.send('control','now',0);const d=JSON.parse(before),c=w.st.table.d;let ch=0;for(let s=0;s<1024;s++)if(JSON.stringify(c[s])!==JSON.stringify(d[s])){ch++;A(s>=48&&s<=64);}A(ch>0);w.run(2200);A(JSON.stringify(w.st.table.d)===before);});
test('script stays inside the old JavaScript dialect of Max',()=>{const s=fs.readFileSync(D+'/dvd.map.js','utf8').split('\n').filter(l=>!l.startsWith('var GENRES')&&!l.startsWith('var EDITS')).join('\n');A(!/=>|\blet\b|\bconst\b|`|\.\.\.\w|\?\.|\?\?/.test(s.replace(/\/\/.*$/gm,'')));});
test('the replacement for Math.imul gives the same variations as the real one',()=>{const w=world(),r=vm.runInContext('Math.imul',w.js);A.notEqual(r,Math.imul);for(let i=0;i<20000;i++){const a=Math.random()*2**32|0,b=Math.random()*2**32|0;A.equal(r(a,b),Math.imul(a,b));}});
console.log(n,'device tests passed (stand-ins, not Max)');
