// One editor for voice processing and shared electronics.
const machines13=['00','12','60','95','08','404','90','DUB','FAULT'];
const flavours=['Neutral · unity at 0 dB','12 bit · 26.04 kHz clock','12 bit · accentuated attack','Dark rack · low boost','8 bit · folded clock','Cassette · soft drift','Digital · bright interpolation','Wow · short feedback','Clock skips · held values'];
const specs13=[["Style",0,8,1],["VCF",0,6,1],["Gate",0,2,1],["Condition",0,1,0.001],["Input",-12,18,0.1],["Freq",20,20000,1],["Push",0,1,0.001],["Sweep",-7,7,0.01],["Fall",3,4000,1],["Attack",0.1,1500,0.1],["DecayMs",3,4000,1],["Sustain",0,1,0.001],["Release",2,3000,1],["Choke",0,1,0.001],["Short",3,600,1],["Edge",1,100,1]];
specs13.push(['FAtk',.1,1500,.1],['FSus',0,1,.001],['FRel',2,3000,1],['Routing',0,1,.001],['q',0,1,.001],['length',25,10000,1],['level',0,1,.001]);
const soundRows=[
 ['Conversion','Style','Condition','Input','level'],
 ['Filter','VCF','Freq','q','Push','Routing'],
 ['Amplitude','Gate','Attack','DecayMs','Sustain','Release','length'],
 ['Short hits',null,'Choke','Short','Edge'],
 ['Filter ADSR',null,'FAtk','Fall','FSus','FRel','Sweep']
];
const menu13={Style:machines13.map(x=>'DVD.'+x),VCF:['Dry','Low pass 12','Band pass 12','High pass 12','Hat LP 6','Hat HP 6','Legacy 1.2'],Gate:['Classic','One shot','MIDI gate']};
const names13={FAtk:'Attack',FSus:'Sustain',FRel:'Release',Routing:'Mix',Push:'Drive',q:'Resonance',Freq:'Cutoff',DecayMs:'Decay',Choke:'Chance',Short:'After',Edge:'Fade',Fall:'Decay',Sweep:'Envelope',length:'Hold',level:'Level'};
const tips13={
 FAtk:'Zeit bis zum vollen Filterhub ab dem Anschlag.',FSus:'Verbleibender Anteil des Filterhubs während der Haltephase.',FRel:'Zeit bis zum ursprünglichen Cutoff nach Note Off oder Hold.',Routing:'Stufenlos zwischen dem direkten Signal und dem Filterausgang mischen. Legacy folgt der alten Filterkette.',
 Style:'Wandlung pro Stimme. DVD.00 bei Input 0 ist neutral.',VCF:'Filter vor dem VCA. Hat nutzt eine flache 6-dB-Flanke. Legacy verwendet den bisherigen Filter.',Gate:'Classic nutzt den alten Verlauf. One Shot hält bis Hold. MIDI Gate startet Release bei Note Off. Die Datei muss noch spielen.',
 Condition:'Alterung der gewählten Maschine. Bei DVD.00 ohne Wirkung.',Input:'Pegel vor Wandlung und Sättigung. 0 dB entspricht dem Originalpegel.',level:'Lautstärke dieser Stimme vor dem Master.',
 Freq:'Grenzfrequenz in Hz. Width auf Play begrenzt die obere Frequenz.',q:'Betonung an der Grenzfrequenz der 12-dB-Filter. Entspricht Q auf Play.',Push:'Sättigung am Filtereingang und nichtlineare Resonanzdämpfung.',Sweep:'Filterhub beim Anschlag in Oktaven. Negative Werte öffnen den Filter während des Ausklangs.',Fall:'Zeitkonstante der exponentiellen Filterbewegung.',
 Attack:'Zeit bis zum oberen Pegel. Sehr kurze Attack lässt mehr Transienten durch.',DecayMs:'Übergang vom höchsten Pegel zum Sustain-Wert.',Sustain:'Pegel nach Decay, bis die Taste losgelassen wird oder Hold endet.',Release:'Ausklang nach Note Off oder Hold, maximal bis zum Sample-Ende.',length:'Zeit ab dem Anschlag bis zum Release bei One Shot. DNA kann diese Dauer variieren.',
 Choke:'Wahrscheinlichkeit, dass dieser einzelne Schlag vorzeitig ausklingt. 0 % schaltet das ab.',Short:'Zeit ab Anschlag bis zum vorzeitigen Schließen des VCA.',Edge:'Wie schnell der kurze Schlag verstummt. Längere Werte machen die Kante weicher.'
};
$('article').insertAdjacentHTML('beforebegin','<section hidden id=voicePanel><div class=row><b id=voiceName></b><div id=voicePads></div><button id=strike13 class=push>▶ Trigger</button></div><section id=blocks13></section></section>');
$('#voicePanel').append($('#circuit'));
$('#strike13').onclick=()=>hit(p,p.pick);
if(group)for(let i=0;i<16;i++){
 const btn=document.createElement('button');btn.textContent=num(i);btn.title='Pad '+num(i)+' auswählen und spielen';
 btn.onclick=()=>$('#bank').children[i].click();$('#voicePads').append(btn)
}
const updates13=[],v13={};
for(const [heading,select,...knobs] of soundRows){
 const row=document.createElement('div');row.innerHTML='<b>'+heading+'</b><canvas width=480 height=140></canvas><div class=params13></div>';
 $('#blocks13').append(row);
 if(select){
   const menu=document.createElement('select');menu.title=tips13[select];menu.id='m'+select;
   menu13[select].forEach((label,i)=>menu.add(new Option(label,i)));
   row.firstChild.append(menu);
   menu.onchange=()=>{v13[select]=+menu.value;send('control',{key:select,value:+menu.value});lockUntil=performance.now()+230;plot13()};
   updates13.push(a=>{menu.value=v13[select]=a[select]})
 }else row.firstChild.insertAdjacentHTML('beforeend',heading==='Short hits'?'<small>Self choke</small>':'<small>Cutoff modulation</small>');
 for(const key of knobs){
   const [,low,high,step]=specs13.find(r=>r[0]===key),log=low>0;
   const l=document.createElement('label');l.title=tips13[key];
   l.innerHTML='<span>'+(names13[key]||key)+'</span><output></output><input type=range min=0 max=1000 step=1 id=p_'+key+'>';
   const slider=l.lastChild;slider.title=tips13[key];slider.setAttribute('aria-label',names13[key]||key);
   function show(value){
     v13[key]=value;
     l.children[1].textContent=high===1?Math.round(value*100)+'%':(key==='Freq'?Math.round(value)+' Hz':key==='Sweep'?value.toFixed(2)+' oct':key==='Input'?value.toFixed(1)+' dB':+value.toFixed(1)+' ms')
   }
   slider.oninput=()=>{
     const f=slider.value/1000,n=log?low*Math.pow(high/low,f):low+(high-low)*f;
     const value=Math.round(n/step)*step;
     show(value);send('control',{key,value});lockUntil=performance.now()+230;plot13()
   };
   updates13.push(a=>{show(a[key]);slider.value=1000*(log?Math.log(a[key]/low)/Math.log(high/low):(a[key]-low)/(high-low))});
   row.lastChild.append(l)
 }
}
function plot13(){
 const v=v13;
 document.querySelectorAll('#blocks13 canvas').forEach((el,i)=>{
  const g=el.getContext('2d');g.clearRect(0,0,480,140);
  g.fillStyle='#b2bbd4';for(let x=0;x<480;x+=24)for(let y=10;y<140;y+=24)g.fillRect(x,y,3,3);
  const [atk,dec,sus,rel]=i===4?[v.FAtk,v.Fall,v.FSus,v.FRel]:[v.Attack,v.DecayMs,v.Sustain,v.Release];
  const dur=atk+dec+rel+160;
  for(let x=0;x<480;x+=3){
    const t=x/480,ms=t*dur;
    let h=0;
    if(i===0){const n=[96,44,55,32,14,39,65,23,11][v.Style];h=.5+.46*Math.tanh(Math.sin(12*Math.floor(t*n)/n)*Math.pow(2,v.Input/6))}
    if(i===1){
      let r=20*Math.pow(1000,t)/v.Freq;
      if(v.VCF===3||v.VCF===5)r=1/r;
      h=v.VCF===0||v.VCF===6?.5:v.VCF>=4?.74/Math.sqrt(1+r*r):Math.min(1,.52*(v.VCF===2?r:1)/Math.hypot(1-r*r,r*2*Math.pow(40,-v.q)));
    }
    if(i===2||i===4)h=ms<atk?1-Math.exp(-6*ms/atk):ms<atk+dec?sus+(1-sus)*Math.exp(-6*(ms-atk)/dec):sus*Math.exp(-6*Math.max(0,ms-dur+rel)/rel);
    if(i===4)h=.5+.5*h*v.Sweep/7;
    if(i===3){const j=Math.floor(t*16);h=(j*7%16)/16<v.Choke?Math.min(.9,.08+(v.Short+v.Edge*.3)/800):.9;if(x%30<6)continue}
    g.fillStyle=i===3&&h<.9?'#e65321':'#1836ae';g.fillRect(x,128-115*h,3,i===3?115*h:5)
  }
  el.title=[flavours[v.Style],'Schematische Filterkurve ohne Hüllkurve und Drive','ADSR-Skizze mit beispielhafter Haltedauer','Beispiel für 16 Hits. Orange zeigt verkürzte Schläge.','Filterhub relativ zur Grundfrequenz. Die Mittellinie entspricht null Oktaven.'][i]
 });
 $('#voiceName').textContent=(group?num(pad)+' · ':'')+flavours[v.Style]
}
function voiceSync(a){
 if($('#voicePanel').hidden||dragging||performance.now()<lockUntil)return;
 updates13.forEach(f=>f(a));if(group)mark('#voicePads',pad);plot13()
}


