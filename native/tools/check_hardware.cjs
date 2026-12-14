const fs=require('node:fs'),{spawn}=require('node:child_process');
const path=require('node:path'); const build=path.resolve(process.argv[2]||'build/native'); const verification=path.resolve(__dirname,'../verification');
const exe=build+'/MachineDNAProbe_artefacts/Release/MachineDNAProbe.exe';
const one=process.argv[3]==='single',suffix=one?'single':'group';
const bundle=build+(one?'/Single_artefacts/Release/VST3/dvd.sampler.vst3':'/MachineDNA_artefacts/Release/VST3/dvd.machine.vst3');
const proc=spawn(exe,[bundle,'--ui'],{windowsHide:true,env:{...process.env,WEBVIEW2_ADDITIONAL_BROWSER_ARGUMENTS:'--remote-debugging-port=9226 --disable-gpu'},stdio:['ignore','pipe','pipe']});
let log='';proc.stdout.on('data',d=>log+=d);proc.stderr.on('data',d=>log+=d);const exited=new Promise(r=>proc.on('exit',r));
(async()=>{let ws;try{
let target;for(let i=0;i<80;i++){try{const targets=await(await fetch('http://127.0.0.1:9226/json/list')).json();target=targets.find(t=>t.type==='page'&&t.url.includes('juce.backend'));if(target)break;}catch{}await new Promise(r=>setTimeout(r,120));}if(!target)throw Error('No WebView2 plugin page: '+log);
ws=new WebSocket(target.webSocketDebuggerUrl);await new Promise((r,j)=>{ws.addEventListener('open',r,{once:true});ws.addEventListener('error',j,{once:true});});let id=0;const queue=new Map();const errors=[];
ws.addEventListener('message',e=>{let v=JSON.parse(e.data);if(v.method==='Runtime.exceptionThrown')errors.push(v.params.exceptionDetails);if(v.id){const p=queue.get(v.id);if(p){queue.delete(v.id);v.error?p.reject(Error(JSON.stringify(v.error))):p.resolve(v.result);}}});
const call=(method,params={})=>new Promise((resolve,reject)=>{const n=++id;queue.set(n,{resolve,reject});ws.send(JSON.stringify({id:n,method,params}));});
await call('Runtime.enable');const evaluate=async expression=>{const r=await call('Runtime.evaluate',{expression,returnByValue:true,awaitPromise:true});if(r.exceptionDetails)throw Error(JSON.stringify(r.exceptionDetails));return r.result.value;};
const pause=ms=>new Promise(r=>setTimeout(r,ms));
await pause(900);
const ready=await evaluate('typeof latest!=="undefined"&&!!latest');
if(!ready)throw Error('No snapshot '+JSON.stringify(errors));
await evaluate(`(()=>{
 routes[6].dispatchEvent(new KeyboardEvent('keydown',{key:'ArrowUp',bubbles:true}));
 p.values[6]=73; p.values[7]=720;flush();
 const dataTransfer=new DataTransfer();dataTransfer.setData('text/plain','dvd.fill');
 routes[0].dispatchEvent(new DragEvent('drop',{dataTransfer,bubbles:true}));
 $('#slots').children[2].firstChild.click();
 $('#play').click();
})()`);
await pause(650);
const state=await evaluate(`JSON.stringify({depth:latest.pads[0].depth,memory:latest.pads[0].memory,route:latest.pads[0].F0,enabled:latest.FillOn,slots:latest.pads[0].OnC,triggers:latest.triggers,graphs:document.querySelectorAll('#dna svg').length,options:$('#slots select').options.length,width:document.body.scrollWidth,height:document.body.scrollHeight})`);
const result=JSON.parse(state);
if(Math.abs(result.depth-.73)>.002||result.memory!==720||Math.abs(result.route-.35)>.002||!result.enabled||!result.slots||!result.triggers||result.graphs!==5||result.options!==13)throw Error('Hardware UI mismatch '+state);
if(!one){
 await evaluate("$('#bank').children[1].click();true");await pause(400);
 if(!await evaluate("pad===1&&p.amount[0]===0"))throw Error('Pad routing');
 await evaluate("$('#bank').children[0].click();true");await pause(400);
}
await evaluate("$('#view').lastChild.click();$('#velOn').click();true");await pause(400);
if(!await evaluate("latest.pads[0].Zones&&!velocity.hidden"))throw Error('Velocity');
fs.writeFileSync(verification+'/'+suffix+'-velocity.png',Buffer.from((await call('Page.captureScreenshot',{format:'png'})).data,'base64'));
await evaluate("$('#view').firstChild.click();true");await pause(250);
if(errors.length)throw Error(JSON.stringify(errors));
const shot=await call('Page.captureScreenshot',{format:'png'});fs.mkdirSync(verification,{recursive:true});fs.writeFileSync(verification+'/'+suffix+'.png',Buffer.from(shot.data,'base64'));
fs.writeFileSync(verification+'/'+suffix+'-UI-CHECK.json',JSON.stringify(result,null,2));console.log(state);
await evaluate(`$('#modes').children[1].click();$('#method').selectedIndex=1;$('#method').dispatchEvent(new Event('change',{bubbles:true}));true`);await pause(450);
if(!await evaluate("latest.pads[0].slices===16&&latest.pads[0].Kind===1"))throw Error("Chop failed");
await evaluate("$('#midi').click();true");await pause(800);
if(!await evaluate('!!document.querySelector("#folder")'))throw Error("More editor inaccessible");
ws.close();const code=await exited;console.log(log);fs.writeFileSync(verification+'/'+suffix+'-VST3-UI-LOG.txt',log);if(code!==0)throw Error('VST3 UI host exited '+code);
}finally{ws?.close();proc.kill();}})().catch(e=>{console.error(e);console.error(log);process.exitCode=1;});
