const types=['Burn','Spindle','Skip','Dust','Bleed','Fold'];
const params=[['Drive','Mix'],['Depth','Speed'],['Repeat','Size'],['Crush','Clock'],['Mix','Time'],['Fold','Mix']];
function processRack(v,d,velocity){
 if(v.bypass)return;
 for(let [type,x,y,on] of v.slots){
 if(!on||!x)continue;
 const a=x/100,b=y/100,s=v.sr,raw=d.slice(),n=Math.floor(s*(.012+b*.105)),step=1+Math.round(b*18);
 for(let j=0;j<d.length;j++){
 const z=raw[j];let f;
 switch(type){
 case 0:f=z+(Math.tanh(z*(1+a*8))/(1+a*.9)-z)*b;break;
 case 1:{let pos=j+s*.003*a*Math.sin(j/s*(.4+7*b)*6.283),k=Math.floor(pos);f=k+1<d.length?raw[k]+(pos-k)*(raw[k+1]-raw[k]):z;break}
 case 2:f=z+a*(raw[j%n]-z);break;
 case 3:f=z+a*(Math.round(raw[j-j%step]*48)/48-z);break;
 case 4:f=z+(raw[j-n]||0)*a*.75;break;
 case 5:f=z+(Math.sin(z*(1+a*9))*.75-z)*b;break
 }
 d[j]=f
 }
 }
}
function flash(i){$('#bank').children[i]?.animate([{filter:'brightness(1.7)'},{filter:'brightness(1)'}],180)}
const accents=['#ff9151','#8fd8fc','#ffd166'];
function scope(t,x,y,c){
 let pts='';
 for(let i=0;i<80;i++){
 let u=i/80,v=u*13,a=x/100,b=y/100;
 let f=[Math.tanh(Math.sin(v)*(1+5*a))*(.4+.55*b),Math.sin(v+2*a*Math.sin(v*(1+b))),Math.sin(v%(1+b*4))*(.4+a*.6),Math.round(4*Math.sin(Math.floor(v/(.14+b))*(.14+b)))/4,Math.sin(v)*Math.exp(-u*2)+a*Math.sin(v*2+b),Math.sin(Math.sin(v)*(1+6*a))][t];
 pts+=i+','+(19-14*f)+' '
 }
 return '<svg viewBox="0 0 80 38"><path stroke="#ffffff30" d="M0 19H80"/><polyline fill="none" stroke="'+c+'" stroke-width="1.7" points="'+pts+'"/></svg>'
}
function refreshRack(){updateInfo();
 $('#focused').textContent='PAD '+num(pad)+' / '+labels[pad%8];
 $('#bypass').classList.toggle('on',p.bypass);
 [...$('#slots').children].forEach((el,i)=>{
 const [t,x,y,on]=p.slots[i];
 el.classList.toggle('off',!on||p.bypass);el.querySelector('select').selectedIndex=t;
 el.querySelector('.scope').innerHTML=scope(t,x,y,accents[i]);
 el.querySelectorAll('.mini').forEach((k,j)=>{k.style.setProperty('--a',(-135+2.7*(j?y:x))+'deg');k.lastChild.textContent=params[t][j]+' '+(j?y:x)})
 })
}
$('#bypass').onclick=()=>{p.bypass=!p.bypass;refreshRack()};
accents.forEach((c,i)=>{
 let el=document.createElement('div');el.className='slot';el.style.setProperty('--c',c);
 el.innerHTML='<button title="Toggle slot '+num(i)+'">'+num(i)+'</button><div class=screen><div class=scope></div><select aria-label="Character '+num(i)+'">'+types.map(t=>'<option>'+t+'</option>').join('')+'</select></div>'+('<div class="knob mini" tabindex=0><div class=dial><i></i></div><small></small></div>').repeat(2);
 $('#slots').append(el);
 el.firstChild.onclick=()=>{p.slots[i][3]=!p.slots[i][3];refreshRack()};
 el.querySelector('select').onchange=e=>{p.slots[i][0]=e.target.selectedIndex;refreshRack()};
 el.querySelectorAll('.mini').forEach((k,j)=>{
 let y,val;function set(v){p.slots[i][j+1]=cl(Math.round(v),0,100);refreshRack()}
 k.onpointerdown=e=>{y=e.clientY;val=p.slots[i][j+1];k.setPointerCapture(e.pointerId)};
 k.onpointermove=e=>{if(k.hasPointerCapture(e.pointerId))set(val+(y-e.clientY)/(e.shiftKey?8:1.3))};
 k.onkeydown=e=>{if(e.key.startsWith('Arrow')){e.preventDefault();set(p.slots[i][j+1]+(/Up|Right/.test(e.key)?1:-1))}}
 k.ondblclick=()=>set([[36,55],[24,40],[18,28]][i][j])
 })
});
[...$('#bank').children].forEach((b,i)=>{b.style.order=12-4*Math.floor(i/4)+i%4;b.insertAdjacentHTML('afterbegin','<small>'+num(i)+'　'+keys[i].toUpperCase()+'</small>');b.onpointerdown=e=>{if(!e.button)b.click()};b.addEventListener('click',e=>{if(e.detail)e.stopImmediatePropagation()},true)});

const info=document.createElement('small');info.id='padinfo';$('.tools').prepend(info);
function updateInfo(){
 info.hidden=!group||p.mode===1;
 info.textContent='PAD '+num(pad)+'   /   MIDI '+(36+pad)+'   /   '+(p.data.length/p.sr).toFixed(2)+' s';
}

