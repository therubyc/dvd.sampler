from pathlib import Path
d=Path(__file__).resolve().parent
src=(d.parent/'play06/index.html').read_text(encoding='utf8')
style,body=src.split('</style>')
body,js=body.split('<script>')
head=body[:body.index('<div id=bank')]
def part(a,b):
 return body[body.index(a):body.index(b,body.index(a))]
def sec(a):
 return part(a,'</section>')
head=head.replace('<nav class=push id=devices>','<nav hidden id=devices>').replace('<button id=midi','<div class="push vents"></div><button id=midi').replace('0.6 / PLAY','PLAY   •   06')
areas={
'bankbox':'<div class=row><b>PAD BANK</b><small class=push id=focused></small></div>'+part('<div id=bank','<div class=grid'),
'morph':sec('<div class=row><b>MORPH'),
'sound':part('<div class=row><span id=fileName','<div id=engine>'),
'enginebox':'<div id=engine></div>',
'genebox':sec('<div class=row><b>MACHINE DNA'),
'velocity':sec('<div class=row><b>VELOCITY ZONES'),
'chars':'<div class=row><b>CHARACTER</b><small class=push>01 → 02 → 03</small><button id=bypass>Bypass</button></div><div id=slots></div>',
'keysbox':part('<div class=row style','<footer>').replace(' style="margin-top:14px;border-top:1px solid var(--line)"','')}
js=js.replace('mode:i<0','slots:[[0,36,55,true],[1,24,40,true],[2,18,28,false]],bypass:false,mode:i<0').replace(' let src=context',' processRack(v,d,velocity);\n let src=context').replace(' cache();',' refreshRack();cache();').replace('page=0;render();hit(p,p.pick)','page=0;strike(vel);render();hit(p,p.pick)').replace('trigger(keys.indexOf(e.key)+page*16)',"group?$('#bank').children[keys.indexOf(e.key)].click():trigger(keys.indexOf(e.key)+page*16)").replace('let k=kit[n-36];','let k=kit[n-36];flash(n-36);').replace(' if(!context)context=new AudioContext();',' if(group)flash(kit.indexOf(v));if(!context)context=new AudioContext();').replace('render();requestAnimationFrame(frame);',(d/'rack.js').read_text(encoding='utf8')+'\nrender();requestAnimationFrame(frame);')
for machine in [False,True]:
 name='machine' if machine else 'sampler'
 markup=head.replace('<main>',f'<main class="{name}">').replace('dvd.sampler','dvd.'+name)
 order='bankbox morph sound enginebox genebox chars velocity' if machine else 'sound enginebox morph keysbox genebox chars velocity'
 markup+='<article>'+''.join(f'<section class="{k}">{areas[k]}</section>' for k in order.split())+'</article>'
 if not machine: markup+='<div hidden>'+areas['bankbox']+'</div>'
 else: markup+='<div hidden>'+areas['keysbox']+'</div>'
 markup+=body[body.index('<footer>'):].replace('PLAY STUDY','HARDWARE STUDY')
 out=style+(d/'panel.css').read_text(encoding='utf8')+'</style>'+markup+'<script>'+js.replace('render();requestAnimationFrame(frame);',('group=true;p=kit[0];kit[0].takes[0]=solo.takes[0].slice();' if machine else '')+'render();requestAnimationFrame(frame);')
 (d/f'dvd.{name}.html').write_text(out,encoding='utf8')
