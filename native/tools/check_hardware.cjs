const fs=require('node:fs'),{spawn}=require('node:child_process');
const path=require('node:path'); const build=path.resolve(process.argv[2]||'build/native'); const verification=path.resolve(__dirname,'../verification/sampler151');
const exe=build+'/MachineDNAProbe_artefacts/Release/MachineDNAProbe.exe';
const one=process.argv[3]==='single',suffix=one?'single':'group';
const bundle=build+(one?'/Single_artefacts/Release/VST3/dvd.sampler.vst3':'/MachineDNA_artefacts/Release/VST3/dvd.machine.vst3');
fs.mkdirSync(verification,{recursive:true});
// Give this test its own WebView2 profile so an open DAW instance cannot share the debug port.
const profile=fs.mkdtempSync(path.join(require('node:os').tmpdir(),'dvd-ui-'));
const proc=spawn(exe,[bundle,'--ui'],{windowsHide:true,env:{...process.env,TMP:profile,TEMP:profile,WEBVIEW2_USER_DATA_FOLDER:profile,WEBVIEW2_ADDITIONAL_BROWSER_ARGUMENTS:'--remote-debugging-port=9226 --disable-gpu'},stdio:['ignore','pipe','pipe']});
let log='';proc.stdout.on('data',d=>log+=d);proc.stderr.on('data',d=>log+=d);const exited=new Promise(r=>proc.on('exit',r));
(async()=>{let ws;try{
let target;for(let i=0;i<220;i++){try{const targets=await(await fetch('http://127.0.0.1:9226/json/list')).json();target=targets.find(t=>t.type==='page'&&t.url.includes('juce.backend'));if(target)break;}catch{}if(proc.exitCode!==null)break;await new Promise(r=>setTimeout(r,120));}if(!target)throw Error('No WebView2 plugin page: '+log);
ws=new WebSocket(target.webSocketDebuggerUrl);await new Promise((r,j)=>{ws.addEventListener('open',r,{once:true});ws.addEventListener('error',j,{once:true});});let id=0;const queue=new Map();const errors=[];
ws.addEventListener('message',e=>{let v=JSON.parse(e.data);if(v.method==='Runtime.exceptionThrown')errors.push(v.params.exceptionDetails);if(v.id){const p=queue.get(v.id);if(p){queue.delete(v.id);v.error?p.reject(Error(JSON.stringify(v.error))):p.resolve(v.result);}}});
const call=(method,params={})=>new Promise((resolve,reject)=>{const n=++id;queue.set(n,{resolve,reject});ws.send(JSON.stringify({id:n,method,params}));});
await call('Runtime.enable');const evaluate=async expression=>{const r=await call('Runtime.evaluate',{expression,returnByValue:true,awaitPromise:true});if(r.exceptionDetails)throw Error(JSON.stringify(r.exceptionDetails));return r.result.value;};
const pause=ms=>new Promise(r=>setTimeout(r,ms));
let ready=false;
for(let attempt=0;attempt<35&&!ready;attempt++){
 await pause(140);
 ready=await evaluate('typeof latest!=="undefined"&&!!latest');
}
if(!ready)throw Error('No snapshot '+JSON.stringify(errors));
if(process.argv[4]==='unit'){
 if(errors.length)throw Error(JSON.stringify(errors).slice(0,600))
 const canvas=await evaluate("(()=>{const r=document.querySelector('#unit15 canvas').getBoundingClientRect();return [r.x,r.y,r.width/640]})()")
 const mouse=async(type,x,y,modifiers=0)=>call('Input.dispatchMouseEvent',{type,x:canvas[0]+x*canvas[2],y:canvas[1]+y*canvas[2],modifiers,button:'left',buttons:type==='mouseReleased'?0:1,clickCount:1})
 async function click(x,y,u=x,v=y,m=0){await mouse('mousePressed',x,y,m);if(u!==x||v!==y)await mouse('mouseMoved',u,v,m);await mouse('mouseReleased',u,v,m);await pause(95)}
 const page=i=>click(235+i*69,28)
 const shot=async n=>{await pause(210);fs.writeFileSync(verification+'/'+n+'.png',Buffer.from((await call('Page.captureScreenshot',{format:'png'})).data,'base64'))}
 const check=async expr=>{await pause(260);if(!await evaluate(expr))throw Error(expr+' failed '+JSON.stringify(errors).slice(0,480))}
 await shot('play')
 await click(574,473);await click(363,85);await click(152,211,152,188);await check("latest.pads[0].Lfo1>.2")
 await shot('matrix');await click(430,86);await check("Math.abs(latest.pads[0].Lfo1)<.01")
 await click(236,85);await click(165,175);await click(68,211,68,170)
 await check("latest.pads[0].LWear>.4&&latest.pads[0].Node15>0")
 await click(430,86);await click(574,473)
 await click(177,28);await click(160,84);await check("latest.pads[0].dna===0")
 await click(313,84);await check("latest.pads[0].dna===1&&Math.abs(latest.pads[0].depth-.42)<.001&&Math.abs(latest.color.analog-.55)<.001")
 await click(151,473);await check("latest.pads[0].hits>0&&Math.abs(latest.pads[0].dnaPitch)>0")
 await click(177,28);await shot('dna')
 await click(160,118,160,103);await check("latest.pads[0].depth>.5")
 await click(237,84);await check("Math.abs(latest.pads[0].depth-.18)<.001")
 await click(465,85)
 await click(105,376);await shot('modes')
 await click(321,125);await check("latest.pads[0].Style===4")
 await click(471,355);await click(355,419,355,385);await check("latest.pads[0].FAtk>50")
 await click(75,132);await click(555,166);await check("latest.pads[0].GrainOn&&latest.pads[0].PingPong")
 await click(404,211,404,195);await check("latest.pads[0].GrainMs>50")
 await click(75,97);await click(555,99)
 await click(208,418,208,440);await check("latest.pads[0].Freq<6000")
 await click(304,418,304,395);await click(318,85);await check("latest.pads[0].Sweep>2&&latest.pads[0].Gate===2")
 await shot('envelope');await click(250,86);await check("latest.pads[0].Gate===1")
 await page(5);await click(56,217);await click(217,375);await click(72,405,72,379);await check("latest.pads[0].Zones&&latest.pads[0].ChokeRule===3&&latest.pads[0].Choke>.1");await shot('trigger')
 await page(2);await click(351,81);await click(52,179,52,134,1);await click(152,348,152,318);await check("Math.abs(latest.pads[0].ArcA0)>.2&&latest.pads[0].LCut>.1");await shot('mod')
 await click(117,84);await click(53,150,53,183,1);await check("Math.abs(latest.pads[0].ArcB0)>.2")
 await page(1);await click(60,144,200,215);await shot('motion')
 await page(3);await click(77,154);await shot('mutate');await check("latest.pads[0].Style===4");await click(490,431)
 await check("latest.pads[0].Style===5")
 await page(4);await click(532,107,532,83);await click(159,474);await shot('master')
 await click(66,429);await click(66,429);await click(66,429)
 await click(189,427);await pause(200);await click(153,472);await pause(520)
 console.log(await evaluate("JSON.stringify([latest.printState,latest.duration,latest.issue])"))
 await click(189,427)
 await check("latest.printState===3&&latest.duration>0")
 await check("latest.masterDrive>1.5")
 await click(287,473);await check("document.querySelector('#unit15').hidden")
 await evaluate("document.querySelector('#back15').click();true")
 await check("!document.querySelector('#unit15').hidden")
 if(errors.length)throw Error(JSON.stringify(errors).slice(0,800))
 console.log('PASS resample, non-destructive audition and sampler editor modes ADSR grain pingpong choke velocity Alt curves motion mutation master tools')
 return
}
if(one)await evaluate("document.querySelector('#unit15').hidden=true;document.body.classList.remove('newSampler');true");
if(process.argv[4]==='layout'){
 for(const [index,name] of [[0,'play'],[2,'motion'],[1,'sound'],[4,'kit'],[5,'mod'],[3,'mutate']]){
   const info=await evaluate(`(()=>{studioPage(${index});let foot=$('footer').getBoundingClientRect().top;return [...document.querySelectorAll('main>section,main>article,article>section')].filter(e=>e.getBoundingClientRect().height>0).map(e=>[e.id||e.className||e.tagName,Math.round(e.getBoundingClientRect().bottom-foot)])})()`);
   console.log(name,JSON.stringify(info));await pause(170);
   fs.writeFileSync(verification+'/'+suffix+'-initial-'+name+'.png',Buffer.from((await call('Page.captureScreenshot',{format:'png'})).data,'base64'));
   if(!one&&name==='play'){
     await evaluate("send('trigger',{pad:0,velocity:64});true");
     for(let i=0;i<7;i++){await pause(785);await evaluate("send('trigger',{pad:0,velocity:"+(70+7*i)+"});true")}
     await pause(870);
     fs.writeFileSync(verification+'/group-strike.png',Buffer.from((await call('Page.captureScreenshot',{format:'png'})).data,'base64'));
     if(!await evaluate("latest.pads[0].trace?.every(row=>row.length>40&&/[^P]/.test(row))"))throw Error("No 8 hit trace");
     await evaluate("$('#strike16').click();$('#print16').click();true");
     await pause(150);
     if(!await evaluate("!!$('#wave').offsetWidth&&!!$('#printer').offsetWidth&&$('article').getBoundingClientRect().bottom<=$('footer').getBoundingClientRect().top"))throw Error('Wave / Resample layout');
     await evaluate("$('#history16').click();$('#print16').click();true")
   }
   if(info.some(([,v])=>v>0))throw Error('Layout overflow '+name);
 }
 if(errors.length)throw Error(JSON.stringify(errors));
 await evaluate("studioPage(0);$('#midi').click();true");await pause(740);
 if(!await evaluate("document.querySelector('#audio-state')?.textContent==='Native audio'&&document.querySelector('h2')?.textContent==='"+(one?'dvd.sampler':'dvd.machine')+"'"))throw Error("More disconnected "+JSON.stringify(errors).slice(0,350));
 fs.writeFileSync(verification+'/'+suffix+'-more.png',Buffer.from((await call('Page.captureScreenshot',{format:'png'})).data,'base64'));
 return;
}
await evaluate('studioPage(2);true');await evaluate(`(()=>{
 routes[6].dispatchEvent(new KeyboardEvent('keydown',{key:'ArrowUp',bubbles:true}));
 p.values[6]=73; p.values[7]=720;flush();
 const dataTransfer=new DataTransfer();dataTransfer.setData('text/plain','dvd.fill');
 routes[0].dispatchEvent(new DragEvent('drop',{dataTransfer,bubbles:true}));
 $('#slots').children[2].firstChild.click();
 $('#play').click();
})()`);
await pause(650);
if(!await evaluate("!!$('#choose')&&!!$('#draw')&&$('#xybox').children.length===5&&!!$('#match')===group&&document.body.scrollWidth<=innerWidth&&document.body.scrollHeight<=innerHeight"))throw Error("Cobalt layout");
const state=await evaluate(`JSON.stringify({depth:latest.pads[0].depth,memory:latest.pads[0].memory,route:latest.pads[0].F0,enabled:latest.FillOn,slots:latest.pads[0].OnC,triggers:latest.triggers,graphs:document.querySelectorAll('#dna svg').length,options:$('#slots select').options.length,width:document.body.scrollWidth,height:document.body.scrollHeight})`);
const result=JSON.parse(state);
if(Math.abs(result.depth-.73)>.002||result.memory!==720||Math.abs(result.route-.35)>.002||!result.enabled||!result.slots||!result.triggers||result.graphs!==5||result.options!==29)throw Error('Hardware UI mismatch '+state);
if(!one){
 await evaluate("$('#bank').children[1].click();true");await pause(400);
 if(!await evaluate("pad===1&&p.amount[0]===0"))throw Error('Pad routing');
 await evaluate("$('#bank').children[0].click();true");await pause(400);
}
await evaluate("studioPage(0);$('#view').lastChild.click();$('#velOn').click();true");await pause(400);
if(!await evaluate("$('article .chars').getBoundingClientRect().bottom<$('footer').getBoundingClientRect().top"))throw Error("velocity overlaps footer");
if(!await evaluate("latest.pads[0].Zones&&!velocity.hidden"))throw Error('Velocity');
fs.writeFileSync(verification+'/'+suffix+'-velocity.png',Buffer.from((await call('Page.captureScreenshot',{format:'png'})).data,'base64'));
await evaluate("$('#view').firstChild.click();true");await pause(250);
if(errors.length)throw Error(JSON.stringify(errors));
const shot=await call('Page.captureScreenshot',{format:'png'});fs.mkdirSync(verification,{recursive:true});fs.writeFileSync(verification+'/'+suffix+'.png',Buffer.from(shot.data,'base64'));
fs.writeFileSync(verification+'/'+suffix+'-UI-CHECK.json',JSON.stringify(result,null,2));console.log(state);
await evaluate('studioPage(2);true');await pause(150);
const rect=await evaluate("JSON.stringify(xy.getBoundingClientRect())");
const {left,top,width,height}=JSON.parse(rect);
const pointer=async(type,x,y)=>call("Input.dispatchMouseEvent",{type,x:left+x*width,y:top+y*height,button:'left',buttons:type==='mouseReleased'?0:1,clickCount:1});
await pointer("mousePressed",.25,.4);
for(let i=0;i<16;i++){await pause(42);await pointer('mouseMoved',.25+i*.031,.5+.28*Math.sin(i*.4))}
await pointer("mouseReleased",.715,.42);await pause(520);
const verify=async (expr)=>{if(!await evaluate(expr))throw Error(expr+" "+await evaluate("JSON.stringify([latest.pads[0].lengths,latest.pads[0].active,p.x,p.y,record?.take,latest.printState,innerHeight,document.body.scrollHeight])"))};
await verify("latest.pads[0].lengths[0]>2&&!latest.pads[0].active&&!p.run&&p.x>.63");
await evaluate("$('#storeCorner').click();$('#scenes').firstChild.click();$('#takes').firstChild.click();true");
await pause(480);
await verify("latest.pads[0].active===1&&p.run&&latest.pads[0].corners===1&&document.body.scrollHeight<=innerHeight");
fs.writeFileSync(verification+'/'+suffix+'-morph.png',Buffer.from((await call('Page.captureScreenshot',{format:'png'})).data,'base64'));
await evaluate("$('#live').click();$('.rail15 button').click();true");
await pause(220);await verify("Math.abs(p.x-.5)<.002&&Math.abs(p.y-.5)<.002&&!p.run");
await pointer("mousePressed",.52,.5);await pointer("mouseReleased",.52,.5);
await pause(240);await verify("Math.abs(p.x-.5)<.002&&!record");
await evaluate("$('#autoDial').click();true");
const dial=JSON.parse(await evaluate("JSON.stringify(routes[1].getBoundingClientRect())"));
const dragDial=(type,dy)=>call('Input.dispatchMouseEvent',{type,x:dial.x+dial.width/2,y:dial.y+35+dy,button:'left',buttons:type==='mouseReleased'?0:1,clickCount:1});
await dragDial('mousePressed',0);for(let i=1;i<=8;i++){await dragDial('mouseMoved',-i*3);await pause(45)}await dragDial('mouseReleased',-24);
await pause(430);await verify("!latest.pads[0].active&&latest.pads[0].lengths[1]>1");
await evaluate("$('#takes').children[1].click();true");await pause(370);await verify("latest.pads[0].mask===2&&latest.pads[0].active===2");
await evaluate("$('#live').click();studioPage(0);if(group)$('#print16').click();$('#syncLength').value=0;$('#armPrint').click();$('#play').click();true");
await pause(840);
await verify("latest.printState===2");
await evaluate("$('#armPrint').click();true");await pause(340);
await verify("latest.printState===3&&latest.duration>0");
await evaluate("$('#loadPrint').click();true");await pause(440);
await verify("latest.pads[0].name==='dvd-print-1.wav'");
if(errors.length)throw Error(JSON.stringify(errors));
console.log('PASS XY release, take click, snapshot, print, resample');
await evaluate('studioPage(1);true');await pause(360);
await verify("$('#pages').children.length===4 && $('#mStyle').options.length===9 && !$('#voicePanel').hidden");
await evaluate("$('#mStyle').value=1;$('#mStyle').onchange();$('#p_Choke').value=350;$('#p_Choke').oninput();$('#strike13').click();true");
await pause(400);await verify("$('#p_FAtk')&&$('#p_Routing')&&latest.pads[0].Style===1&&Math.abs(latest.pads[0].Choke-.35)<.002");
await evaluate("$('#p_FAtk').dispatchEvent(new PointerEvent('pointerover',{bubbles:true}));true");
await pause(700);await verify("!$('#help13').hidden&&$('#help13').textContent.includes('Filterhub')");
await evaluate("$('#p_FAtk').dispatchEvent(new KeyboardEvent('keydown',{key:'Escape',bubbles:true}));true");
console.log('PASS Voice, style, chance, filter ADSR tooltip, four workspaces');
await verify("latest.machineOn===1&&latest.masterGain===9&&latest.masterDrive===1&&document.body.scrollHeight<=innerHeight");
fs.writeFileSync(verification+'/'+suffix+'-machine.png',Buffer.from((await call('Page.captureScreenshot',{format:'png'})).data,'base64'));
await evaluate("studioPage(3);true");await pause(420);
await verify("bank.items.length===16&&new Set(bank.items.map(v=>JSON.stringify(v))).size===16&&document.body.scrollHeight<=innerHeight");
await evaluate("window.pinned=JSON.stringify(bank.items[0]);$('#variations button+button').click();$('#locks button').click();audition(3);window.parentRate=bank.items[3].rate;$('#breed').click();true");
await pause(250);
await verify("bank.generation===2&&JSON.stringify(bank.items[0])===window.pinned&&bank.items.slice(1).every(v=>v.rate===window.parentRate)");
await evaluate("audition(6);true");await pause(300);
fs.writeFileSync(verification+'/'+suffix+'-mutate.png',Buffer.from((await call('Page.captureScreenshot',{format:'png'})).data,'base64'));
await evaluate("$('#keep').click();true");await pause(340);
await verify("Math.abs(latest.pads[0].rate-window.parentRate)<.001");
await evaluate("$('#undoVar').click();studioPage(0);true");await pause(380);
await verify("Math.abs(latest.pads[0].depth-.73)<.002");
await evaluate("studioPage(3);true");await pause(360);
await verify("bank.generation===2&&bank.stars.includes(0)");
await evaluate("studioPage(0);true");
if(errors.length)throw Error(JSON.stringify(errors));
console.log('PASS master, machine, sixteen variants, lock, pin, evolve, keep, undo, bank reload');
await evaluate(`$('#modes').children[1].click();$('#method').selectedIndex=1;$('#method').dispatchEvent(new Event('change',{bubbles:true}));true`);await pause(450);
if(!await evaluate("latest.pads[0].slices===16&&latest.pads[0].Kind===1"))throw Error("Chop failed");
await evaluate("studioPage(0);if(group)$('#print16').click();$('#syncLength').value=1;$('#up').click();true");await pause(380);
await verify("latest.pads[0].pitch===1&&document.body.scrollWidth<=innerWidth");
await evaluate("$('#zero').click();true");await pause(340);
await verify("latest.pads[0].pitch===0");
fs.writeFileSync(verification+'/'+suffix+'-resample.png',Buffer.from((await call('Page.captureScreenshot',{format:'png'})).data,'base64'));
const wav=Buffer.alloc(4410*2+44);
wav.write('RIFF');wav.writeUInt32LE(wav.length-8,4);wav.write('WAVEfmt ',8);wav.writeUInt32LE(16,16);
wav.writeUInt16LE(1,20);wav.writeUInt16LE(1,22);wav.writeUInt32LE(44100,24);wav.writeUInt32LE(88200,28);wav.writeUInt16LE(2,32);wav.writeUInt16LE(16,34);wav.write('data',36);wav.writeUInt32LE(wav.length-44,40);
for(let i=0;i<4410;i++)wav.writeInt16LE(Math.round(10000*Math.sin(i*.07)),44+2*i);
await evaluate(`(()=>{const dt=new DataTransfer();dt.items.add(new File([Uint8Array.from(atob('${wav.toString('base64')}'),x=>x.charCodeAt(0))],'probe.wav',{type:'audio/wav'}));
(group?$('#bank').children[2]:$('#wave')).dispatchEvent(new DragEvent('drop',{bubbles:true,cancelable:true,dataTransfer:dt}));return true})()`);
await pause(600);await verify("latest.pads[group?2:0].name==='probe.wav'");
// Exercise an actual local path through Chromium's drag handling as well as a JS File.
const wavPath=path.join(profile,'on-disk.wav');
fs.writeFileSync(wavPath,wav);
const point=await evaluate("(()=>{const r=(group?$('#bank').children[3]:$('#wave')).getBoundingClientRect();return {x:r.x+r.width/2,y:r.y+r.height/2}})()");
for(const type of ['dragEnter','dragOver','drop'])
 await call('Input.dispatchDragEvent',{type,...point,data:{items:[],files:[wavPath],dragOperationsMask:1}});
await pause(580);await verify("latest.pads[group?3:0].name==='on-disk.wav'");
console.log("PASS on-disk WAV via WebView drag events");
console.log("PASS pitch and WebView file drop to "+(one?'wave':'pad 3'));
const layout14=async name=>{
 const info=await evaluate(`(()=>{const foot=$('footer').getBoundingClientRect().top;return [...document.querySelectorAll('main>section,main>article,article>section')].filter(e=>e.getBoundingClientRect().height>0).map(e=>[e.id||e.className||e.tagName,Math.round(e.getBoundingClientRect().bottom-foot)])})()`);
 console.log(name,JSON.stringify(info));
 if(info.some(([k,v])=>v>0))throw Error('Footer overlap '+name);
};
await layout14('play');
for(let i of [4,5,0]){
 await evaluate("studioPage("+i+");true");await pause(215);
 if(i===4){
 await evaluate("$('#colours14').children[1].click();$('#allNorm').click();if(group)$('#splitOut').click();true");await pause(420);
 await verify("latest.pads[0].Norm===1&&latest.masterGain===10&&latest.splitPost===1&&(!group||latest.splitOut===1)");
 }
 if(i===5){
 await evaluate("$('#mods14').children[3].click();$('#stab14').click();true");await pause(310);
 await verify("latest.pads[0].Fixed===1&&latest.pads[0].Steps===1&&latest.pads[0].LStart>.84&&latest.pads[0].BCut>.37&&latest.pads[0].length===155");
 }
 await call('Input.dispatchMouseEvent',{type:'mouseMoved',x:3,y:3});
 await evaluate("document.dispatchEvent(new KeyboardEvent('keydown',{key:'Escape',bubbles:true}));true");
 if(i)fs.writeFileSync(verification+'/'+suffix+(i===4?'-kit':'-mod')+'.png',Buffer.from((await call('Page.captureScreenshot',{format:'png'})).data,'base64'));
 await layout14(i);
 if(i===5){
   await evaluate("$('#lanes14').lastChild.click();true");await pause(230);
   await verify("lane14===1&&$('#bars14').value==='3'&&$('#steps14').value==='0'");
   fs.writeFileSync(verification+'/'+suffix+'-curveB.png',Buffer.from((await call('Page.captureScreenshot',{format:'png'})).data,'base64'));
 }

}
await evaluate("$('#fixed14').click();$('#offNorm').click();if(group)$('#splitOut').click();true");await pause(310);
await evaluate("$('#midi').click();true");await pause(800);
await verify("document.querySelector('#audio-state')?.textContent==='Native audio'&&document.querySelector('h2')?.textContent==='"+(one?'dvd.sampler':'dvd.machine')+"'");
if(!await evaluate('!!document.querySelector("#folder")&&!!document.querySelector("#help13")'))throw Error("More editor inaccessible");
ws.close();const code=await exited;console.log(log);fs.writeFileSync(verification+'/'+suffix+'-VST3-UI-LOG.txt',log);if(code!==0)throw Error('VST3 UI host exited '+code);
}finally{ws?.close();proc.kill();}})().catch(e=>{console.error(e);console.error(log);process.exitCode=1;});
