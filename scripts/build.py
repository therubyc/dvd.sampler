from pathlib import Path
import json,struct,zipfile
ROOT=Path(__file__).resolve().parents[1];P=ROOT/'device'
SPECS={
'preset':('Voice',0,6,0,2), 'amount':('Depth',0,1,.18,0), 'memory':('Memory ms',20,1000,380,0), 'decay':('Decay variation',0,1,.16,0), 'accent':('Accent',0,1,.08,0), 'drift':('Drift',0,1,.05,0), 'seed':('Seed',1,16777215,4287,0), 'bypass':('Bypass',0,1,0,1), 'note':('Target note',-1,127,36,1), 'channel':('Channel',0,16,0,1), 'threshold':('Accent threshold',1,127,100,1), 'mapping':('Decay mapping',0,1,0,1)}
def obj(i,cls,text=None,rect=None,**kw):
 b={'id':i,'maxclass':cls,'patching_rect':rect or [20,250,160,22]};b.update(kw)
 if text is not None:b['text']=text
 return {'box':b}
def line(a,b,ao=0,bi=0):return {'patchline':{'source':[a,ao],'destination':[b,bi]}}
boxes=[];lines=[]
def add(*args,**kw):boxes.append(obj(*args,**kw))
def wire(*args):lines.append(line(*args))
add('in','newobj','midiin',[20,240,60,22]);add('engine','newobj','js dna-max.js',[20,300,150,22]);add('out','newobj','midiout',[20,360,60,22]);wire('in','engine');wire('engine','out')
add('defer','newobj','deferlow',[180,300,65,22]);add('adapter','newobj','js dna-live-adapter.js',[180,360,200,22]);wire('engine','defer',1);wire('defer','adapter')
add('controller','newobj','js dna-controller.js',[400,300,180,22],varname='dna_controller');wire('controller','engine',1);wire('controller','adapter',4)
add('diagroute','newobj','route set',[200,420,80,22]);add('diagpre','newobj','prepend diag',[200,450,110,22]);wire('adapter','diagroute');wire('diagroute','diagpre');wire('diagpre','controller')
add('web','jweb',rect=[12,12,1030,169],varname='dna_compact',presentation=1,presentation_rect=[0,0,1030,169],rendermode=0,numinlets=1,numoutlets=1)
wire('web','controller');wire('controller','web',2);wire('controller','web',3)
sub={'fileversion':1,'classnamespace':'box','rect':[80,80,1060,520],'openinpresentation':1,'boxes':[obj('subin','inlet',rect=[20,560,30,30]),obj('subout','outlet',rect=[100,560,30,30]),obj('editorweb','jweb',rect=[0,0,1060,520],presentation=1,presentation_rect=[0,0,1060,520],rendermode=0,numinlets=1,numoutlets=1)],'lines':[line('subin','editorweb'),line('editorweb','subout')]}
add('editor','newobj','p Machine-DNA-Editor',[700,300,200,22],patcher=sub)
wire('controller','editor',2);wire('controller','editor',3);wire('editor','controller')
add('open','newobj','pcontrol',[700,260,90,22]);wire('controller','open',5);wire('open','editor')
add('route','newobj','route '+' '.join(SPECS),[400,390,650,22]);wire('controller','route')
params={}
for i,(key,(label,lo,hi,initial,typ)) in enumerate(SPECS.items()):
 attrs={'parameter_longname':label,'parameter_shortname':label[:10],'parameter_type':typ,'parameter_mmin':lo,'parameter_mmax':hi,'parameter_initial':[initial],'parameter_initial_enable':1,'parameter_unitstyle':1 if key in ['amount','decay','accent','drift'] else 0,'parameter_order':i}
 if key=='preset':attrs['parameter_enum']=['Kick','Snare','Closed HH','Open HH','Clap','Tom','Perc']
 cls='live.menu' if key=='preset' else 'live.numbox'
 add(key,cls,rect=[40+i%6*170,520+i//6*180,150,22],varname=key,parameter_enable=1,saved_attribute_attributes={'valueof':attrs})
 add(key+'pre','newobj','prepend state '+key,[40+i%6*170,560+i//6*180,160,22]);wire('route',key,i);wire(key,key+'pre');wire(key+'pre','controller');params[key]=[label,label[:10],0]
add('loaded','newobj','live.thisdevice',[20,800,120,22]);add('initial','newobj','loadbang',[160,800,80,22]);add('initmsg','message','init',[270,800,60,22]);wire('loaded','initmsg');wire('initial','initmsg');wire('initmsg','controller')
for k in SPECS:wire('loaded',k)
add('guide','comment','Machine DNA v0.2 | MIDI engine stays outside jweb. Double-click editor to inspect full UI. Live parameters below retain Set state.',[20,860,1000,40])
patch={'patcher':{'fileversion':1,'classnamespace':'box','appversion':{'major':9,'minor':0,'revision':9,'architecture':'x64','modernui':1},'rect':[20,20,1070,930],'openrect':[0,0,1030,169],'openinpresentation':1,'devicewidth':1030,'title':'Machine DNA v0.2','boxes':boxes,'lines':lines,'parameters':params,'dependency_cache':[{'name':n,'type':'TEXT','implicit':1} for n in ['dna-core.js','dna-max.js','dna-controller.js','dna-live-adapter.js','ui.html']]}}
(P/'Machine DNA v0.2.maxpat').write_text(json.dumps(patch,indent=2),encoding='utf8')
payload=json.dumps(patch,indent=2).encode('utf8')+b'\0'
header=b'ampf'+struct.pack('<I',4)+b'mmmmmeta'+struct.pack('<II',4,0)+b'ptch'+struct.pack('<I',len(payload))
(P/'Machine DNA v0.2.amxd').write_bytes(header+payload)
print('Built MIDI Effect AMXD:',len(header+payload),'bytes')
