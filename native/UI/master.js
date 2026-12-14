const circuitLabels=[
 ['power','Supply','Loud signals pull down the shared output.'],
 ['heat','Heat','Sustained energy gradually increases saturation.'],
 ['bleed','Crosstalk','Adjacent pads bleed into each other before filtering. Single uses one-sample bleed.'],
 ['fatigue','Fatigue','Repeated hits soften and change pitch and decay.'],
 ['tolerance','Tolerance','Stable voice differences follow the seed.'],
 ['wow','Clock','A shared slow drift changes playback speed.'],
 ['recovery','Recovery','Longer recovery keeps a voice fatigued between strikes.']
];
$('#pages').insertAdjacentHTML('beforeend','<button>Machine</button><button>Mutate</button>');
$('#pages').children[4].onclick=()=>studioPage(4);
$('#pages').children[5].onclick=()=>studioPage(5);
$('article').insertAdjacentHTML('beforebegin','<section hidden id=circuit><div class=row><button id=circuitOn>Machine</button><small id=explain>Shared supply and clock · fatigue follows each voice</small><span class=push>LOAD</span><meter id=loadMeter max=1></meter><span>HEAT</span><meter id=heatMeter max=1></meter></div><div id=circuits></div></section>');
$('footer').lastElementChild.remove();
$('footer').insertAdjacentHTML('beforeend','<div class=push id=masterBus></div><meter id=levelMeter max=1 high=".81" optimum=".4"></meter><output id=db>−∞</output>');
const faders=[];
function addFader(key,label,tip,min=0,max=100,step=1){
 const el=document.createElement('label');
 el.title=tip;el.innerHTML='<span>'+label+'</span><input id="'+key+'" type=range min="'+min+'" max="'+max+'" step="'+step+'"><output></output>';
 const master=key.startsWith('master');$(master?'#masterBus':'#circuits').append(el);
 const input=el.querySelector('input'),out=el.lastChild;
 function show(){out.textContent=master?(+input.value).toFixed(1)+' dB':input.value+'%'}
 input.oninput=()=>{show();globalSet(key,+input.value/(master?1:100))};
 input.ondblclick=()=>{input.value=master?(key==='masterGain'?9:1):[18,24,5,24,15,9,35][circuitLabels.findIndex(r=>r[0]===key)];input.oninput()};
 if(!master){el.onmouseenter=()=>$('#explain').textContent=tip;el.onmouseleave=()=>$('#explain').textContent='Shared supply and clock · fatigue follows each voice';}
 faders.push(s=>{input.value=s[key]*(master?1:100);show()});
}
circuitLabels.forEach(row=>addFader(...row));
addFader('masterDrive','Drive','Full mix saturation before gain',0,18,.1);
addFader('masterGain','Gain','Master trim · double-click for +9 dB',-24,18,.1);
$('#circuitOn').onclick=()=>globalSet('machineOn',+!latest.machineOn);
function syncMaster(s){
 restoreBank(s);
 $('#levelMeter').value=s.peak;
 $('#db').textContent=(s.peak>.0001?(20*Math.log10(s.peak)).toFixed(1):'−∞')+' dB';
 $('#loadMeter').value=s.machineOn?s.stress:0;
 $('#heatMeter').value=s.machineOn?Math.min(1,s.temperature*4):0;
 if(dragging||performance.now()<lockUntil)return;
 $('#circuitOn').classList.toggle('on',!!s.machineOn);$('#circuitOn').textContent=s.machineOn?'Machine on':'Machine off';
 faders.forEach(f=>f(s))
}
function changeLab(index){
 if(labPad>=0)exitLab();
 $('#library').hidden=index===5;
 $('#circuit').hidden=index!==4;
 if(index===5)openLab();
 for(const id of ['#choose','#draw','#load','#midi'])$(id).disabled=index===5;
}

