/* Live API adapter: low-priority only; target is deliberately never persisted. */
autowatch=0;inlets=1;outlets=1;
var target=null,baseline=0,lastWritten=null,enabled=false,blocked=false;
function status(s){outlet(0,'set',s);post('[Machine DNA] '+s+'\n');}
function api(path){return new LiveAPI(function(){},path);}
function val(o,k){var v=o.get(k);return v instanceof Array?v[0]:v;}
function ids(a){var r=[];for(var i=0;i<a.length;i++)if(a[i]==='id'&&Number(a[i+1])>0)r.push(Number(a[++i]));return r;}
function decayName(n){return /^(decay|ve decay|vol env decay|amp decay|volume env decay)$/i.test(String(n));}
function supported(d){return /^(OriginalSimpler|Simpler|DrumCell|DrumSampler)$/.test(String(val(d,'class_name')));}
function release(){
if(target&&lastWritten!==null){try{if(Number(target.id)>0&&Math.abs(Number(val(target,'value'))-lastWritten)<1e-6&&Number(val(target,'automation_state'))===0)target.set('value',baseline);}catch(e){}}
target=null;lastWritten=null;
}
function candidate(p){
if(!Number(p.id))throw Error('Parameter nicht mehr vorhanden');
var d=api('id '+p.id+' canonical_parent');
if(!supported(d))throw Error('Nur Simpler / Drum Sampler unterstuetzt');
if(!decayName(val(p,'name')))throw Error('Kein erkannter Amplitude-Decay: '+val(p,'name')+' (Console: Scan)');
if(Number(val(p,'is_quantized'))||!Number(val(p,'is_enabled'))||Number(val(p,'state'))!==0)throw Error('Decay inaktiv, quantisiert oder gesperrt');
if(Number(val(p,'automation_state'))!==0)throw Error('Decay hat Automation. Mapping abgebrochen');
return p;
}
function bind(p){release();target=candidate(p);baseline=Number(val(target,'value'));lastWritten=null;status('Bereit: '+val(target,'name')+' | Basis '+baseline+' | '+(enabled?'Mapping EIN':'Mapping EIN aktivieren'));}
function selected(){try{var p=api('live_set view selected_parameter');candidate(p);bind(p);}catch(e){release();status('Kein Mapping: '+e.message);}}
function next(){
var self=api('this_device'),parent=api('this_device canonical_parent'),list=ids(parent.get('devices')),idx=-1;
for(var i=0;i<list.length;i++)if(list[i]===Number(self.id))idx=i;
if(idx<0||idx+1>=list.length)throw Error('Kein folgendes Device in derselben Chain');
var d=api('id '+list[idx+1]);if(!supported(d))throw Error('Direkt danach muss Simpler / Drum Sampler stehen; keine Rack-Suche');return d;
}
function scan(){try{var d=next(),ps=ids(d.get('parameters'));post('[Machine DNA] Parameter '+val(d,'name')+'\n');for(var i=0;i<ps.length;i++){var p=api('id '+ps[i]);post(ps[i]+' | '+val(p,'name')+' | '+val(p,'min')+' .. '+val(p,'max')+'\n');}status('Scan: Parameternamen in Max Console');}catch(e){status('Scan: '+e.message);}}
function auto(){try{var d=next(),ps=ids(d.get('parameters')),found=[];for(var i=0;i<ps.length;i++){var p=api('id '+ps[i]);if(decayName(val(p,'name')))found.push(p);}if(found.length!==1)throw Error(found.length+' Decay-Kandidaten: manuell waehlen / Scan');candidate(found[0]);bind(found[0]);}catch(e){release();status('Kein Auto-Mapping: '+e.message);}}
function enable(v){enabled=!!v;if(!enabled){release();status('Mapping AUS; Ziel freigegeben. Zum Aktivieren erneut mappen');}else status(target?'Mapping EIN (API zeitlich ungenau)':'Mapping EIN, aber kein Ziel. Auto / Auswahl benutzen');}
function bypass(v){blocked=!!v;if(blocked){release();status('Bypass: Ziel freigegeben. Nach Bypass erneut mappen');}}
function clear(){enabled=false;release();status('Ziel freigegeben');}
function hit(r){
if(!enabled||blocked||!target)return;
try{
candidate(target);
var current=Number(val(target,'value'));
if(lastWritten!==null&&Math.abs(current-lastWritten)>1e-6)throw Error('Decay extern geaendert: erneut mappen');
var lo=Number(val(target,'min')),hi=Number(val(target,'max'));
var v=Math.max(lo,Math.min(hi,baseline+(Number(r)-1)*0.15*(hi-lo)));
target.set('value',v);lastWritten=v;
}catch(e){target=null;lastWritten=null;enabled=false;status('Mapping gestoppt: '+e.message);}
}
function notifydeleted(){release();}
