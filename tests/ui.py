"""Offline UI/MaxBridge contract checks using an installed Chromium executable."""
from pathlib import Path
import subprocess,os,re,html,tempfile
ROOT=Path(__file__).resolve().parents[1]
def browser():
 explicit=os.environ.get('MACHINE_DNA_BROWSER')
 if explicit:return explicit
 base=Path(os.environ.get('LOCALAPPDATA',str(Path.home()/'AppData'/'Local')))/'ms-playwright'
 found=list(base.glob('chromium_headless_shell-*/chrome-headless-shell-win64/chrome-headless-shell.exe'))
 if found:return str(sorted(found)[-1])
 raise RuntimeError('Set MACHINE_DNA_BROWSER to an installed headless Chromium executable.')
mock='''<script>
window.testCalls=[];window.testInlets={};window.max={bindInlet:(n,f)=>testInlets[n]=f,outlet:(...a)=>{testCalls.push(a);if(a[0]==='ready'){testInlets.state('amount',.18);testInlets.state('memory',380);testInlets.diag('Test bridge ready');}if(a[0]==='control'){if(a[1]==='preset'){testInlets.state('memory',240);testInlets.state('decay',.22);testInlets.state('drift',.07);}testInlets.state(a[1],a[2]);}}};
</script>'''
qa='''<script>setTimeout(()=>{const root=document.getElementById('md-field'),checks=[],ck=(n,v)=>{if(!v)throw Error(n);checks.push(n)};try{
ck('one-way startup handshake',testCalls.length===1&&testCalls[0][0]==='ready');
ck('five reference motifs and segmented meters',root.querySelectorAll('.graph').length===5&&root.querySelectorAll('.meter span').length===35);
ck('all eight voice glyphs retained',root.querySelectorAll('.drum-glyph').length===8);
root.querySelector('[data-voice="3"]').click();ck('voice -> native parameter route',testCalls.at(-1).join(',')==='control,preset,3');
ck('native recall -> view without feedback',root.querySelector('[data-selected]').textContent==='Open HH');
let r=root.querySelector('input[type=range]');r.value=76;r.dispatchEvent(new Event('input'));ck('Depth percent -> normalized engine value',testCalls.at(-1).join(',')==='control,amount,0.76'&&root.querySelector('output').textContent==='76 %');
root.querySelector('[data-action=reset]').click();ck('reset is a sequence action',testCalls.at(-1).join(',')==='action,reset'&&r.value==='76');
root.querySelector('[data-action=bypass]').click();ck('bypass and humanize agree',testCalls.at(-1).join(',')==='control,bypass,1'&&!root.querySelector('.humanize input').checked);
let seed=root.querySelector('.seed-label input');seed.value=-10;seed.dispatchEvent(new Event('change'));ck('bounded seed',testCalls.at(-1).join(',')==='control,seed,1');
let n=testCalls.length;testInlets.state('amount',.18);testInlets.state('preset',0);testInlets.state('memory',380);testInlets.state('decay',.16);testInlets.state('drift',.05);testInlets.state('bypass',0);testInlets.state('seed',4287);ck('automation does not echo back',testCalls.length===n);
ck('no document overflow',document.documentElement.scrollWidth<=innerWidth&&document.documentElement.scrollHeight<=innerHeight);
if(innerHeight<=230){let d=root.querySelector('.unit').getBoundingClientRect();ck('169px compact surface',Math.round(d.height)===169);root.querySelector('[data-action=editor]').click();ck('editor open routed to Max',testCalls.at(-1).join(',')==='action,editor');}
root.querySelector('[data-status]').textContent='Offline MaxBridge test · kein Audio-Test';document.documentElement.setAttribute('data-checks',JSON.stringify(checks));
}catch(e){document.documentElement.setAttribute('data-failed',e.message)}},100)</script>'''
source=(ROOT/'device/ui.html').read_text(encoding='utf8');outputs=[]
with tempfile.TemporaryDirectory(prefix='machine-dna-ui-') as tmp:
 f=Path(tmp)/'test.html';f.write_text(source.replace('<script>',mock+'<script>',1).replace('</html>',qa+'</html>'),encoding='utf8')
 for name,w,h in [('editor',1100,560),('compact',1030,169)]:
  dest=ROOT/'design'/('ui-'+name+'.png')
  r=subprocess.run([browser(),'--headless','--disable-gpu','--no-sandbox','--hide-scrollbars','--allow-file-access-from-files',f'--window-size={w},{h}','--virtual-time-budget=1000','--dump-dom','--screenshot='+str(dest),f.as_uri()],capture_output=True,text=True,encoding='utf8')
  m=re.search('data-checks="([^"]*)"',r.stdout)
  if r.returncode or not m:
   fail=re.search('data-failed="([^"]*)"',r.stdout);raise AssertionError((name,html.unescape(fail[1]) if fail else r.stderr))
  result=name+': '+html.unescape(m[1]);print(result);outputs.append(result)
(ROOT/'design/UI-CHECKS.txt').write_text('\n'.join(outputs)+'\nBrowser bridge mock only; not a Max/Live acceptance test.\n',encoding='utf8')
