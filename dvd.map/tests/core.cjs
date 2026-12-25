const C=require('../src/topo-core.js'),fs=require('fs'),A=require('assert');
const M=C.parse(fs.readFileSync(__dirname+'/../src/genres.txt','utf8')),lib=JSON.parse(fs.readFileSync(__dirname+'/../src/edits.json'));
let steps=0,fills=0,moves=0,pats=0;const seen=new Map(),count=o=>o.reduce((a,r)=>a+r.filter(Boolean).length,0);
for(const g in M){const m=M[g];A.equal(m.rows.length,6,g);A.equal(m.fills.length,7,g);A(lib[g]);
 m.rows.forEach((r,y)=>{if(r.line.length)A.equal(r.line.length,64,r.name);let less=0;r.cols.forEach((c,x)=>{pats++;let sig='';
  for(let v=0;v<12;v++)if(c[v]){A(/^[.Xxo23468abc]+$/.test(c[v]),[g,r.name,v,c[v]].join());A(c[v].length===16||c[v].length===32,[g,r.name,C.VOICES[v],x,c[v].length].join());}
  const voices=new Set();let hits=0;
  for(let h=0;h<8;h++){const o=C.bar(m,{x,y,vary:0,seed:1},h);sig+=JSON.stringify(o);hits+=count(o);for(let v=0;v<12;v++)for(let t=0;t<16;t++){steps++;if(o[v][t])voices.add(v);
    if(!r.line.length){const p=c[v]||'.',ch=p[(h*16+t)%p.length];A.equal(!!o[v][t],ch!=='.'&&!(v===6&&o[7][t]),[g,x,y,v,t].join());if(o[v][t])A.equal(o.rat[v][t],({a:-2,b:-3,c:-4}[ch]||+ch||1));}
    else{const q=r.line[(h*16+t)%64];if(q&&q.v===v&&q.col<=x+1&&!(v===6&&o[7][t]))A.equal(o[v][t],q.vel);if(o[v][t]&&r.mono)A(q&&q.v===v&&q.col<=x+1);}}
    if(r.mono)for(let t=0;t<16;t++)A(o.filter(q=>q[t]).length<=1);}
  if(r.line.length){A(hits>less);less=hits;if(x===3){A(voices.size>=8,r.name+voices.size);console.log(g,r.name,'voices',voices.size,'hits/bar',hits/8);}}
  A(!seen.has(sig),g+' '+r.name+' '+x+' = '+seen.get(sig));seen.set(sig,g+' '+r.name+' '+x);});});
 let prev=0;for(const d of[0,.25,.5,.75,1]){const k=count(C.bar(m,{x:1.5,y:1.5,vary:0,mono:1,density:Array(12).fill(d)},0));if(!d)A.equal(k,0);A(k>=prev,g+d);prev=k;}
 m.fills.forEach(f=>{if(f.line)A.equal(f.line.length,16,f.name);else A(f.v.some(Boolean),f.name);f.v.forEach(p=>p&&A.equal(p.length,16,g+f.name));f.keep.forEach(k=>A(!f.v[k],g+f.name));});
 m.edits=lib[g];
 const s={x:1,y:0,vary:.6,seed:3,fill:{every:4,size:0}},plain={x:1,y:0,vary:.6,seed:3},used=new Set();
 for(let n=0;n<128;n++){const o=C.bar(m,s,n);A.deepEqual(o,C.bar(m,s,n));const q=C.bar(m,{...plain,vary:0},n),z=C.bar(m,{...s,vary:0},n);
  const u=C.bar(m,{...s,mono:2,x:3,y:2},n);for(let t=0;t<16;t++)A(u.filter(r=>r[t]).length<=1);
  if(n%4===3){A(o.fill);used.add(o.fill);fills++;if(n%8===3)for(let v=0;v<12;v++)if(v!==9)A.deepEqual(z[v].slice(0,8),q[v].slice(0,8));
   for(let t=0;t<16;t++)A(!(o[6][t]&&o[7][t]));}
  else{A.equal(o.fill,null);for(let v=0;v<12;v++)if(v!==9)A.deepEqual(z[v],q[v]);moves+=o.moves.length;}}
 A.equal(used.size,7,g);
 A(C.bar(m,{...plain,fill:{every:0,now:5}},5).fill);A.equal(C.bar(m,{...plain,fill:{every:0,now:5}},4).fill,null);
 const mute=C.bar(m,{...s,density:Array(12).fill(0)},7);A(mute.every(r=>r.every(q=>!q)));
}
console.log('ok',pats,'patterns',steps,'steps',fills,'fills played',moves,'moves');
