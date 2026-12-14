#include "Plugin.h"
const char*MachineDNAProcessor::pkeys[PN]={"depth","memory","decay","accent","drift","pitch","length","start","level","dna","mutationOn","perhit","muted","recipeA","characterA","intensityA","recipeB","characterB","intensityB","base","width","q","rate","warp","x","y","slices","grit","reverse","take","RecipeC","CharC","MixC","OnA","OnB","OnC","Kind","Lo","Hi","Zones","Split1","Split2","Split3","Z0","Z1","Z2","Z3","Z4","Z5","Z6","Z7","Z8","Z9","Z10","Z11","Z12","Z13","Z14","Z15","F0","F1","F2","F3","F4","F5","F6","F7","F8","F9","F10","F11","F12","F13","F14","F15","F16","Cut0","Cut1","Cut2","Cut3","Cut4","Cut5","Cut6","Cut7","Cut8","Cut9","Cut10","Cut11","Cut12","Cut13","Cut14","Custom","Mx0","Mx1","Mx2","Mx3","Mx4","Mx5","Mx6","Mx7","Mx8","Mx9","Mx10","Mx11","Mx12","Mx13","Mx14","Mx15","Mx16","My0","My1","My2","My3","My4","My5","My6","My7","My8","My9","My10","My11","My12","My13","My14","My15","My16"};
const char*MachineDNAProcessor::gkeys[GN]={"bpm","swing","seed","mode","cutoff","resonance","drive","mix","output","play","host","analog","FillOn","Every","Span","Shape","masterGain","masterDrive","machineOn","power","heat","bleed","fatigue","tolerance","wow","recovery"};
static juce::String pid(int i,const char*k){return "p"+juce::String(i)+"_"+k;}
static juce::var object(){return juce::var(new juce::DynamicObject());}
static void prop(juce::var&v,const char*k,juce::var x){v.getDynamicObject()->setProperty(k,x);}
static float number(const juce::var&v,float fallback=0){return(v.isInt()||v.isInt64()||v.isDouble()||v.isBool())&&std::isfinite(double(v))?float(double(v)):fallback;}
juce::AudioProcessorValueTreeState::ParameterLayout MachineDNAProcessor::layout(){
 juce::AudioProcessorValueTreeState::ParameterLayout l;
 auto add=[&](juce::String id,juce::String name,float a,float b,float step,float d){l.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{id,1},name,juce::NormalisableRange<float>(a,b,step),d));};
 for(int i=0;i<(DVD_SINGLE?1:16);++i){const int k=i%8;const float recovery[8]={380,110,65,240,130,210,100,100};
 float lo[PN]={0,20,0,0,0,-24,25,0,0,0,0,0,0,0,0,0,0,0,0};float hi[PN]={1,1000,1,1,1,24,2000,.95f,1,1,1,1,1,10,1,1,10,1,1};float st[PN]={.001f,1,.001f,.001f,.001f,1,1,.001f,.001f,1,1,1,1,1,.001f,.001f,1,.001f,.001f};float d[PN]={.18f,recovery[k],.16f,.08f,.05f,0,k==3?950.f:450.f,0,.72f,1,1,0,0,k==0?3.f:k==1?5.f:0.f,.28f,k<2?.13f:0.f,0,.3f,0};
 float maxima[]={1,1,1,2,4,1,1,16,2,1,8},defaults[]={0,1,.09f,1,1,.5f,.5f,1,0,0,0};
 for(int j=Base;j<=Take;++j){hi[j]=maxima[j-Base];d[j]=defaults[j-Base];st[j]=j>=Slices?1:.001f;}
 lo[Rate]=lo[Warp]=.25f;lo[Slices]=1;hi[Length]=10000;
 for(int j=RecipeC;j<PN;++j){hi[j]=1;st[j]=.001f;}
 hi[RecipeA]=hi[RecipeB]=hi[RecipeC]=28;st[RecipeC]=1;d[RecipeC]=2;d[CharC]=.4f;d[MixC]=.25f;
 d[OnA]=d[OnB]=d[Hi]=1;hi[Kind]=3;st[Kind]=1;
 for(int j=Split1;j<=Split3;++j){lo[j]=1;hi[j]=127;st[j]=1;}
 d[Split1]=41;d[Split2]=86;d[Split3]=116;
 float z[]={1,.28f,.44f,.36f,0,0,.94f,.83f,2,.46f,1,.98f,3,.72f,.78f,1};
 for(int j=0;j<16;++j){d[Z0+j]=z[j];if(j%4==0){hi[Z0+j]=5;st[Z0+j]=1;}}
 for(int j=F0;j<=F16;++j)lo[j]=-1;for(int j=Mx0;j<PN;j++)lo[j]=-1;
 for(int j=0;j<15;++j)d[Cut0+j]=(j+1)/16.f;
 if(DVD_SINGLE)d[Length]=2000;
 for(int j=0;j<PN;++j)add(pid(i,pkeys[j]),"Pad "+juce::String(i+1)+" "+pkeys[j],lo[j],hi[j],st[j],d[j]);
 for(int s=0;s<16;++s){int v=0;if(i==0&&(s==0||s==6||s==8||s==11))v=s==0?2:1;if(i==1&&(s==4||s==12))v=2;if(i==2&&s%2==0)v=s%4==0?2:1;if(i==3&&s==14)v=1;if(i==6&&s==10)v=1;if(i==13&&s==15)v=1;add(pid(i,("s"+juce::String(s)).toRawUTF8()),"Pad "+juce::String(i+1)+" step "+juce::String(s+1),0,2,1,float(v));}}
 float lo[GN]={50,0,1,0,100,.5f,0,0,-24,0,0,0},hi[GN]={220,.6f,16777215,2,18000,8,24,1,0,1,1,1},st[GN]={1,.01f,1,1,1,.01f,.1f,.001f,.1f,1,1,.001f},d[GN]={126,0,4287,0,12000,.7f,3,.22f,-3,0,0,.35f};lo[Every]=1;hi[Every]=32;d[Every]=4;hi[Span]=4;d[Span]=2;hi[Shape]=4;hi[FillOn]=1;
 for(int j=FillOn;j<=Shape;++j)st[j]=1;
 lo[MasterGain]=-24;hi[MasterGain]=18;st[MasterGain]=.1f;d[MasterGain]=9;
 hi[MasterDrive]=18;st[MasterDrive]=.1f;d[MasterDrive]=1;
 const float factory[]={1,.18f,.24f,.05f,.24f,.15f,.09f,.35f};
 for(int j=MachineOn;j<GN;j++){hi[j]=1;st[j]=j==MachineOn?1.f:.001f;d[j]=factory[j-MachineOn];}
 for(int i=0;i<GN;++i)add(gkeys[i],gkeys[i],lo[i],hi[i],st[i],d[i]);return l;
}
MachineDNAProcessor::MachineDNAProcessor():AudioProcessor(BusesProperties().withOutput("Output",juce::AudioChannelSet::stereo(),true)),parameters(*this,nullptr,"MachineDNA",layout()){
 for(int i=0;i<16;++i){for(int j=0;j<PN;++j)pv[i][j]=parameters.getRawParameterValue(pid(DVD_SINGLE?0:i,pkeys[j]));for(int s=0;s<16;++s)sv[i][s]=parameters.getRawParameterValue(pid(DVD_SINGLE?0:i,("s"+juce::String(s)).toRawUTF8()));auto sample=std::make_unique<md::Sample>(md::generate(i));engine.source[i].store(sample.get());samples.push_back(std::move(sample));}for(int i=0;i<GN;++i)gv[i]=parameters.getRawParameterValue(gkeys[i]);
}
void MachineDNAProcessor::setParam(const juce::String&id,float v){if(!std::isfinite(v))return;if(auto*p=parameters.getParameter(id)){v=p->convertTo0to1(v);if(std::abs(p->getValue()-v)>1e-7f){p->beginChangeGesture();p->setValueNotifyingHost(md::clip(v,0.f,1.f));p->endChangeGesture();}}}
bool MachineDNAProcessor::enqueue(Command c){int a,b,n,m;queue.prepareToWrite(1,a,n,b,m);if(n){commands[size_t(a)]=c;queue.finishedWrite(1);return true;}return false;}
void MachineDNAProcessor::prepareToPlay(double r,int block){print.stop();sr=r;engine.prepare(r);
 masterGain.reset(r,.02);masterDrive.reset(r,.02);
 masterGain.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(gv[MasterGain]->load()));
 masterDrive.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(gv[MasterDrive]->load()));juce::dsp::ProcessSpec spec{r,juce::uint32(block),1};low1.prepare(spec);low2.prepare(spec);low1.setType(juce::dsp::StateVariableTPTFilterType::lowpass);low2.setType(juce::dsp::StateVariableTPTFilterType::lowpass);wet.reset(r,.02);output.reset(r,.02);drive.reset(r,.02);wet.setCurrentAndTargetValue(gv[Mix]->load());output.setCurrentAndTargetValue(.4f*std::pow(10.f,gv[Output]->load()/20));drive.setCurrentAndTargetValue(std::pow(10.f,gv[Drive]->load()/20));}
bool MachineDNAProcessor::isBusesLayoutSupported(const BusesLayout&l)const{return l.getMainInputChannelSet().isDisabled()&&(l.getMainOutputChannelSet()==juce::AudioChannelSet::stereo()||l.getMainOutputChannelSet()==juce::AudioChannelSet::mono());}
void MachineDNAProcessor::processBlock(juce::AudioBuffer<float>&buffer,juce::MidiBuffer&midi){juce::ScopedNoDenormals no;buffer.clear();md::Config c;for(int i=0;i<16;++i){auto&p=c.pad[i];auto&v=pv[i];p.ctl={v[Base]->load(),v[Width]->load(),v[Q]->load(),v[Rate]->load(),v[Warp]->load(),v[X]->load(),v[Y]->load(),int(v[Slices]->load()),int(v[Grit]->load()),int(v[Take]->load()),v[Reverse]->load()>.5f};
 p.slot[2]={int(v[RecipeC]->load()),v[CharC]->load(),v[MixC]->load()};
 for(int j=0;j<3;j++){p.enabled[j]=v[OnA+j]->load()>.5f;p.split[j]=int(v[Split1+j]->load());}
 p.kind=int(v[Kind]->load());p.lo=v[Lo]->load();p.hi=v[Hi]->load();p.zoned=v[Zones]->load()>.5f;
 for(int j=0;j<16;j++)p.z[j]=v[Z0+j]->load();
 for(int j=0;j<17;j++){
    p.amount[j]=v[F0+j]->load();p.mx[j]=v[Mx0+j]->load();p.my[j]=v[My0+j]->load();
    p.routeX|=std::abs(p.mx[j])>.0001f;p.routeY|=std::abs(p.my[j])>.0001f;
 }
 p.custom=v[Custom]->load()>.5f;
 for(int j=1;j<16;j++)p.cuts[j]=v[Cut0+j-1]->load();
 p.cuts[p.ctl.slices]=1;
 p.depth=v[Depth]->load();p.memory=v[Memory]->load();p.decay=v[Decay]->load();p.accent=v[Accent]->load();p.drift=v[Drift]->load();p.pitch=v[Pitch]->load();p.length=v[Length]->load();p.start=v[Start]->load();p.level=v[Level]->load();p.dna=v[Dna]->load()>.5f;p.mutation=v[Mutation]->load()>.5f;p.perhit=v[PerHit]->load()>.5f;p.mute=v[Mute]->load()>.5f;p.slot[0]={int(v[RecipeA]->load()),v[CharA]->load(),v[MixA]->load()};p.slot[1]={int(v[RecipeB]->load()),v[CharB]->load(),v[MixB]->load()};for(int s=0;s<16;++s)p.pattern[s]=int(sv[i][s]->load());}
 c.analog=gv[Analog]->load();c.seed=uint32_t(gv[Seed]->load());c.bpm=gv[Bpm]->load();c.swing=gv[Swing]->load();c.running=gv[Play]->load()>.5f;c.host=gv[Host]->load()>.5f;if(c.host||DVD_SINGLE){c.running=false;if(auto*ph=getPlayHead())if(auto pos=ph->getPosition()){c.bpm=md::clip(pos->getBpm().orFallback(c.bpm),20.,400.);c.ppq=pos->getPpqPosition().orFallback(0.);c.running=pos->getIsPlaying()&&pos->getPpqPosition().hasValue();}}if(DVD_SINGLE)c.running=false;effectiveBpm.store(c.bpm);
 auto& f=c.fill;f.bars=int(gv[Every]->load());f.shape=int(gv[Shape]->load());
 f.length=std::ldexp(1.,int(gv[Span]->load())-4);f.audition=preview.load();
 if(auto* ph=getPlayHead())if(auto pos=ph->getPosition())if(pos->getIsPlaying()&&pos->getPpqPosition()){
    double beats=4;
    if(auto sig=pos->getTimeSignature())if(sig->numerator>0&&sig->denominator>0)beats=sig->numerator*4./sig->denominator;
    f.active=true;f.bar=*pos->getPpqPosition()/beats;
    if(pos->getBarCount()&&pos->getPpqPositionOfLastBarStart())f.bar=double(*pos->getBarCount())+(*pos->getPpqPosition()-*pos->getPpqPositionOfLastBarStart())/beats;
    f.increment=pos->getBpm().orFallback(c.bpm)/(60*sr*beats);
 }
 const bool rolling=f.active;
 if(!c.running)internalBar=0;
 if(c.running&&!c.host&&!f.active){f.active=true;f.bar=internalBar;f.increment=c.bpm/(240*sr);internalBar+=f.increment*buffer.getNumSamples();}
 barPhase.store(f.active?float(f.phase(0)):-1.f);f.active=f.active&&gv[FillOn]->load()>.5f;fillValue.store(f.value(0));
 c.machine={gv[MachineOn]->load()>.5f,gv[Power]->load(),gv[Heat]->load(),gv[Bleed]->load(),gv[Fatigue]->load(),gv[Tolerance]->load(),gv[Wow]->load(),gv[Recovery]->load()};
 masterGain.setTargetValue(juce::Decibels::decibelsToGain(gv[MasterGain]->load()));
 masterDrive.setTargetValue(juce::Decibels::decibelsToGain(gv[MasterDrive]->load()));
 float blockPeak=0;
 engine.begin(c);applyAudition();engine.modulate(0);
 int a,b,n,m;queue.prepareToRead(queue.getNumReady(),a,n,b,m);auto handle=[&](int index){auto cmd=commands[size_t(index)];if(cmd.type==11||cmd.type==12){
    if(auditionPad>=0){engine.original.pad[auditionPad]=engine.cfg.pad[auditionPad]=c.pad[auditionPad];}
    auditionPad=cmd.type==11?cmd.pad:-1;
    if(auditionPad>=0){auditionPatch=cmd.patch;applyAudition();}
    engine.modulate(0);
    if(auditionPad>=0){
        for(auto& voice:engine.voices)if(voice.active&&voice.pad==cmd.pad)voice.kill=64;
        engine.noteOn(cmd.pad,cmd.velocity/16,cmd.velocity%16);
    }
 }else if(cmd.type==9)print.arm(sr,cmd.pad);else if(cmd.type==10)print.stop();else if(cmd.type==8)engine.noteOn(cmd.pad,cmd.velocity/16,cmd.velocity%16);else if(cmd.type==0)engine.noteOn(DVD_SINGLE?0:cmd.pad,cmd.velocity,DVD_SINGLE?cmd.pad:0);
 else if(cmd.type==7)engine.noteOn(cmd.pad,105,cmd.velocity);else if(cmd.type==3)engine.focus=cmd.pad;
 else if(cmd.type==4)engine.motion[cmd.pad].start(cmd.velocity&15,cmd.velocity>>4);
 else if(cmd.type==5)engine.motion[cmd.pad].finish();
 else if(cmd.type==6){auto& m=engine.motion[cmd.pad];m.finish();m.choose(cmd.velocity);}else if(cmd.type==1)engine.panic();else if(cmd.type==2){engine.panic();engine.reset();for(auto& mo:engine.motion)mo.finish();}};for(int i=0;i<n;++i)handle(a+i);for(int i=0;i<m;++i)handle(b+i);queue.finishedRead(n+m);
 const float cutoff=std::min(gv[Cutoff]->load(),float(sr*.49));low1.setCutoffFrequency(cutoff);low2.setCutoffFrequency(cutoff);low1.setResonance(gv[Resonance]->load());low2.setResonance(.707f);wet.setTargetValue(gv[Mix]->load());output.setTargetValue(.4f*std::pow(10.f,gv[Output]->load()/20));drive.setTargetValue(std::pow(10.f,gv[Drive]->load()/20));const int mode=int(gv[Mode]->load());auto it=midi.cbegin();
 for(int s=0;s<buffer.getNumSamples();++s){if(s%32==0)engine.modulate(s);while(it!=midi.cend()&&(*it).samplePosition<=s){const auto msg=(*it).getMessage();if(msg.isNoteOn())engine.midi(msg.getNoteNumber(),msg.getVelocity(),msg.getChannel());else if(msg.isAllNotesOff()||msg.isAllSoundOff())engine.panic();++it;}const float dry=engine.render(s);float x=low2.processSample(0,low1.processSample(0,dry));const float d=drive.getNextValue();if(mode==1)x=std::round(x*2048)/2048;if(mode!=2)x=std::tanh((x+(mode==0?.025f*x*x:0))*d)/std::tanh(d);const float mix=wet.getNextValue();float y=(dry*(1-mix)+x*mix)*output.getNextValue();
 const float amount=masterDrive.getNextValue();
 if(amount>1.00001f)y=std::tanh(y*amount)/std::sqrt(amount);
 y*=masterGain.getNextValue();
 if(!std::isfinite(y))y=0;
 if(std::abs(y)>.78f)y=std::copysign(.78f+.19f*std::tanh((std::abs(y)-.78f)/.19f),y);
 blockPeak=std::max(blockPeak,std::abs(y));print.push(y,rolling,f.bar+s*f.increment,f.increment);for(int ch=0;ch<buffer.getNumChannels();++ch)buffer.setSample(ch,s,y);}
 peak.store(std::max(blockPeak,peak.load()*float(std::exp(-buffer.getNumSamples()/(sr*.4)))));
 stress.store(engine.circuit.load);temperature.store(engine.circuit.warmth);
 if(print.state.load()==PrintBuffer::Recording)print.samples.store(print.pos);midi.clear();
}
bool MachineDNAProcessor::loadData(int pad,const juce::MemoryBlock&bytes,juce::String name,bool printed){if(pad<0||pad>=16||bytes.getSize()>24*1024*1024)return false;juce::AudioFormatManager fm;fm.registerBasicFormats();auto input=std::make_unique<juce::MemoryInputStream>(bytes,true);std::unique_ptr<juce::AudioFormatReader> reader(fm.createReaderFor(std::move(input)));if(!reader)return false;if(!std::isfinite(reader->sampleRate)||reader->sampleRate<8000||reader->sampleRate>192000||reader->numChannels<1||reader->numChannels>8)return false;const int n=int(std::min<int64_t>(reader->lengthInSamples,int64_t(reader->sampleRate*10)));if(n<2||reader->numChannels<1||reader->numChannels>8||!std::isfinite(reader->sampleRate)||reader->sampleRate<8000||reader->sampleRate>192000)return false;juce::AudioBuffer<float>b(int(reader->numChannels),n);if(!reader->read(&b,0,n,0,true,true))return false;auto s=std::make_unique<md::Sample>();s->printed=printed;s->rate=printed?reader->sampleRate:44100;s->name=name.toStdString();const int outputLength=printed?n:int(double(n)*44100/reader->sampleRate);if(outputLength<2)return false;s->data.resize(size_t(outputLength));for(int i=0;i<outputLength;++i){const double pos=i*reader->sampleRate/s->rate;const int a=std::min(n-1,int(pos)),next=std::min(n-1,a+1);const float f=float(pos-a);double x=0;for(int ch=0;ch<b.getNumChannels();++ch)x+=b.getSample(ch,a)*(1-f)+b.getSample(ch,next)*f;s->data[size_t(i)]=std::isfinite(x)?float(x/b.getNumChannels()):0.f;}md::waveform(*s);

 juce::MemoryBlock encoded;juce::WavAudioFormat wav;auto stream=std::make_unique<juce::MemoryOutputStream>(encoded,false);std::unique_ptr<juce::AudioFormatWriter>writer(wav.createWriterFor(stream.release(),s->rate,1,16,{},0));if(writer){const float*data=s->data.data();writer->writeFromFloatArrays(&data,1,int(s->data.size()));writer.reset();s->saved=encoded.toBase64Encoding().toStdString();}
 juce::ScopedLock lock(sampleLock);
 if(juce::ThreadPoolJob::getCurrentThreadPoolJob()!=nullptr && kitCancel.load())return false;
 for(size_t i=16;i<samples.size();){auto*old=samples[i].get();bool used=engine.hazard.load()==old;for(auto&current:engine.source)if(current.load()==old)used=true;if(old->users.load()!=0)used=true;if(!used)samples.erase(samples.begin()+std::ptrdiff_t(i));else ++i;}
 if(samples.size()>=144){status="Sample-Wechsel-Limit dieser Entwicklungsfassung erreicht. Plugin neu laden.";return false;}engine.source[pad].store(s.get());samples.push_back(std::move(s));status=name+" geladen (mono, maximal 10 s).";return true;
}
bool MachineDNAProcessor::loadSample(int pad,const juce::File&file){if(file.getSize()>20*1024*1024)return false;juce::MemoryBlock b;return file.loadFileAsData(b)&&loadData(pad,b,file.getFileName());}
void MachineDNAProcessor::command(const juce::var&data){auto type=data["type"].toString();int pad=DVD_SINGLE?0:md::clip(int(data["pad"]),0,15);
 if(type=="mutate"){mutate(data,pad);return;}
 if(type=="print"&&data["action"].toString()=="start"){
    const int bars=int(data["bars"]);enqueue({9,(bars==1||bars==2||bars==4)?bars:0,0});return;
 }
 if(type=="print"){printAction(data["action"].toString(),pad);return;}
 if(type=="corner"){
    auto& mo=engine.motion[pad];int index=md::clip(int(data["index"]),0,3);
    auto& c=mo.corners[index];c.valid.store(false);
    if(auto* values=data["values"].getArray();values&&values->size()==17){
      for(int j=0;j<17;j++)c.value[j].store(md::clip(number(values->getReference(j)),md::Motion::low(j),md::Motion::high(j)));
      c.valid.store(true);
    }
    updateHostDisplay(ChangeDetails().withNonParameterStateChanged(true));return;
 }
 if(type=="blend"){engine.motion[pad].blend.store(bool(data["value"]));updateHostDisplay(ChangeDetails().withNonParameterStateChanged(true));return;}
 if(type=="silence"){enqueue({1,0,0});return;}
 if(type=="audition"){preview.store(bool(data["value"]));return;}
 if(type=="hit"){enqueue({8,pad,md::clip(int(data["velocity"]),1,127)*16+md::clip(int(data["slice"]),0,15)});return;}
 if(type=="global"){for(int j=FillOn;j<GN;j++)if(data["key"].toString()==gkeys[j])setParam(gkeys[j],number(data["value"]));return;}
 if(type=="control"){
    auto key=data["key"].toString();
    for(int j=0;j<PN;++j)if(key==pkeys[j])setParam(pid(pad,pkeys[j]),number(data["value"]));
    return;
 }
 if(type=="xy"){setParam(pid(pad,"x"),number(data["x"]));setParam(pid(pad,"y"),number(data["y"]));return;}
 if(type=="focus"){enqueue({3,pad,0});return;}
 if(type=="record"||type=="finish"||type=="recall"){
    int slot=md::clip(int(data["slot"]),type=="record"?1:0,8);
    if(type=="record")slot|=(md::clip(int(data["mask"]),0,131071)<<4);
    enqueue({type=="record"?4:type=="finish"?5:6,pad,slot});
    if(type=="finish")updateHostDisplay(ChangeDetails().withNonParameterStateChanged(true));return;
 }
 if(type=="slice"){enqueue({7,pad,md::clip(int(data["slice"]),0,15)});return;}if(type=="trigger"){enqueue({0,md::clip(int(number(data["pad"])),0,15),md::clip(int(number(data["velocity"],105)),1,127)});return;}if(type=="panic"||type=="reset"){setParam("play",0);setParam("host",0);enqueue({type=="reset"?2:1,0,0});return;}if(type=="transport"){setParam("play",number(data["value"]));return;}
 if(type=="folderMode"){juce::ScopedLock lock(sampleLock);kitRandom=data["mode"].toString()=="random";return;}
 if(type=="cancelFolder"){kitCancel.store(true);return;}
 if(type=="life"){
    for(int i=0;i<16;++i){setParam(pid(i,"dna"),1);setParam(pid(i,"depth"),.42f);setParam(pid(i,"decay"),.35f);setParam(pid(i,"drift"),.25f);}
    setParam("analog",.55f);juce::ScopedLock lock(sampleLock);status=DVD_SINGLE?"Living · Depth 42 %, Decay 35 %, Drift 25 %, Analog 55 %":"Living kit: DNA, Depth 42 %, Decay 35 %, Drift 25 %, Analog 55 % auf allen Pads.";return;
 }
 if(type=="drop"){
    if(kitBusy.load())return;
    auto b64=data["audio"].toString();
    juce::MemoryOutputStream stream;
    auto name=juce::File::createLegalFileName(data["name"].toString()).substring(0,200);
    if(b64.length()>27962028||!juce::Base64::convertFromBase64(stream,b64)||stream.getDataSize()>20971520
       || !loadData(pad,stream.getMemoryBlock(),name)){
        juce::ScopedLock lock(sampleLock);status="Sample nicht lesbar oder zu gross (20 MB).";
    }else updateHostDisplay(ChangeDetails().withNonParameterStateChanged(true));
    return;
 }
 if(type=="folder"||type=="fillFolder"||type=="randomOne"){
    if(kitBusy.load())return;
    const bool random=DVD_SINGLE||data["mode"].toString()=="random";
    juce::File folder;{juce::ScopedLock lock(sampleLock);folder=kitFolder;}
    const int target=type=="randomOne"?pad:-1;
    if(type!="folder"&&folder.isDirectory()){startFolder(folder,random,false,target);return;}
    chooser=std::make_unique<juce::FileChooser>(type=="folder"?"Sample-Ordner wählen":(DVD_SINGLE||target>=0?"Ordner für Random Sample wählen":"Ordner für 16 Pads wählen"),folder);
    chooser->launchAsync(juce::FileBrowserComponent::openMode|juce::FileBrowserComponent::canSelectDirectories,[safe=juce::WeakReference<MachineDNAProcessor>(this),random,target,type](const juce::FileChooser&fc){
        if(!safe||safe->kitBusy.load()||!fc.getResult().isDirectory())return;
        if(type=="folder"){
            {juce::ScopedLock lock(safe->sampleLock);
             safe->kitFolder=fc.getResult();safe->status="Folder selected";safe->drawFiles.clear();}
            safe->updateHostDisplay(ChangeDetails().withNonParameterStateChanged(true));
        }else safe->startFolder(fc.getResult(),random,true,target);
    });return;
 }
 if(type=="load"){if(kitBusy.load())return;int id=md::clip(int(number(data["pad"])),0,15);chooser=std::make_unique<juce::FileChooser>("Sample laden",juce::File{},"*.wav;*.aif;*.aiff;*.flac;*.mp3;*.ogg");chooser->launchAsync(juce::FileBrowserComponent::openMode|juce::FileBrowserComponent::canSelectFiles,[safe=juce::WeakReference<MachineDNAProcessor>(this),id](const juce::FileChooser&fc){if(safe&&fc.getResult().existsAsFile())if(safe->loadSample(id,fc.getResult()))safe->updateHostDisplay(ChangeDetails().withNonParameterStateChanged(true));else{juce::ScopedLock lock(safe->sampleLock);safe->status="Sample nicht lesbar oder zu gross. WAV/AIFF/FLAC bis 20 MB verwenden.";}});return;}
 if(type!="state")return;const auto state=data["state"];if(auto*arr=state["pads"].getArray())for(int i=0;i<std::min(DVD_SINGLE?1:16,arr->size());++i){const auto&p=arr->getReference(i);for(int j=0;j<=Mute;++j)setParam(pid(i,pkeys[j]),number(p[pkeys[j]]));if(auto*slots=p["slots"].getArray())for(int j=0;j<std::min(2,slots->size());++j){const auto&s=slots->getReference(j);setParam(pid(i,pkeys[j?RecipeB:RecipeA]),number(s["recipe"]));setParam(pid(i,pkeys[j?CharB:CharA]),number(s["character"]));setParam(pid(i,pkeys[j?MixB:MixA]),number(s["intensity"]));}if(auto*ss=p["steps"].getArray())for(int j=0;j<std::min(16,ss->size());++j)setParam(pid(i,("s"+juce::String(j)).toRawUTF8()),number(ss->getReference(j)));}
 setParam("bpm",number(state["bpm"],126));setParam("swing",number(state["swing"]));setParam("seed",number(state["seed"],4287));setParam("host",number(state["host"]));const auto c=state["color"];const auto mode=c["mode"].toString();setParam("mode",mode=="clean"?2:mode=="sampler"?1:0);for(int j=Cutoff;j<=Output;++j)setParam(gkeys[j],number(c[gkeys[j]],gv[j]->load()));setParam("analog",number(c["analog"],gv[Analog]->load()));
}
juce::var MachineDNAProcessor::snapshot(){juce::ScopedLock metadataGuard(sampleLock);auto result=object();for(int j=FillOn;j<GN;j++)prop(result,gkeys[j],gv[j]->load());
 juce::Array<juce::var> peaks;for(auto& x:print.peaks)peaks.add(x.load());prop(result,"peaks",peaks);prop(result,"issue",print.issue.load());prop(result,"printState",print.state.load());prop(result,"duration",print.samples.load()/sr);prop(result,"generation",print.generation.load());
 prop(result,"peak",peak.load());prop(result,"stress",stress.load());prop(result,"temperature",temperature.load());
 if(bankRequest>=0){prop(result,"bankPad",bankRequest);prop(result,"bankJSON",banks[bankRequest]);bankRequest=-1;}
 prop(result,"fill",fillValue.load());prop(result,"bar",barPhase.load());prop(result,"single",bool(DVD_SINGLE));juce::Array<juce::var>array;for(int i=0;i<16;++i){auto p=object();
 auto& mo=engine.motion[i];prop(p,"velocity",engine.velocitySeen[i].load());prop(p,"point",mo.display.load());int active=mo.selected.load();prop(p,"active",active);
 juce::Array<juce::var> trail;
 if(active>0&&active<=8){auto& tape=mo.tapes[active-1];int n=tape.length.load();for(int k=0;k<n;k+=std::max(1,n/128))trail.add(tape.points[k].load());}
 prop(p,"trail",trail);
 int mask=active?mo.tapes[active-1].mask.load():0;prop(p,"mask",mask);
 juce::Array<juce::var> shown;if(mask||mo.blend.load())for(auto& x:mo.shown)shown.add(x.load());prop(p,"shown",shown);
 prop(p,"writing",mo.writing.load());prop(p,"blend",mo.blend.load());
 int valid=0;for(int j=0;j<4;j++)if(mo.corners[j].valid.load())valid|=1<<j;prop(p,"corners",valid);
 juce::Array<juce::var> lengths;for(auto& t:mo.tapes)lengths.add(t.length.load());prop(p,"lengths",lengths);
 for(int j=RecipeA;j<PN;++j)prop(p,pkeys[j],pv[i][j]->load());
 for(int j=0;j<=Mute;++j)prop(p,pkeys[j],pv[i][j]->load());juce::Array<juce::var>slots;for(int k=0;k<2;++k){auto slot=object();prop(slot,"recipe",int(pv[i][k?RecipeB:RecipeA]->load()));prop(slot,"character",pv[i][k?CharB:CharA]->load());prop(slot,"intensity",pv[i][k?MixB:MixA]->load());slots.add(slot);}prop(p,"slots",slots);juce::Array<juce::var>seq;for(int s=0;s<16;++s)seq.add(int(sv[i][s]->load()));prop(p,"steps",seq);if(auto*sample=engine.source[i].load()){prop(p,"duration",sample->data.size()/sample->rate);prop(p,"name",juce::String(sample->name));juce::Array<juce::var>wave;for(float value:sample->wave)wave.add(value);prop(p,"wave",wave);}array.add(p);}prop(result,"pads",array);for(int j:{Bpm,Swing,Seed,Host})prop(result,gkeys[j],gv[j]->load());auto color=object();for(int j=Cutoff;j<=Output;++j)prop(color,gkeys[j],gv[j]->load());const char*modes[]={"tape","sampler","clean"};prop(color,"mode",modes[md::clip(int(gv[Mode]->load()),0,2)]);prop(color,"analog",gv[Analog]->load());prop(result,"color",color);prop(result,"kitBusy",kitBusy.load());prop(result,"folder",kitFolder.getFileName());prop(result,"fillMode",kitRandom?"random":"match");prop(result,"playing",engine.running.load());prop(result,"step",engine.currentStep.load());prop(result,"tempo",effectiveBpm.load());prop(result,"triggers",juce::int64(engine.triggers.load()));{juce::ScopedLock lock(sampleLock);prop(result,"status",status);}return result;}
void MachineDNAProcessor::getStateInformation(juce::MemoryBlock&dest){juce::ScopedLock metadataGuard(sampleLock);auto tree=parameters.copyState();
 tree.setProperty("studio11",true,nullptr);
 for(int i=0;i<16;++i)tree.setProperty("variation"+juce::String(i),banks[i],nullptr);tree.setProperty("kitFolder",kitFolder.getFullPathName(),nullptr);tree.setProperty("kitRandom",kitRandom,nullptr);juce::ValueTree samplesTree("Samples");for(int i=0;i<16;++i)if(auto*s=engine.source[i].load())if(!s->saved.empty()){juce::ValueTree child("Sample");child.setProperty("pad",i,nullptr);child.setProperty("name",juce::String(s->name),nullptr);child.setProperty("printed",s->printed,nullptr);child.setProperty("wav",juce::String(s->saved),nullptr);samplesTree.addChild(child,-1,nullptr);}juce::ValueTree motions("Gestures");
 for(int i=0;i<16;++i)for(int j=0;j<8;++j){
    auto& t=engine.motion[i].tapes[j];int n=t.length.load();if(!n)continue;
    juce::MemoryOutputStream bytes;bytes.writeInt(-n);for(int k=0;k<n;++k)bytes.writeInt(t.points[k].load());
    bytes.writeInt(t.mask.load());
    if(t.mask.load())for(int k=0;k<n;k++)for(int j2=0;j2<17;j2++)bytes.writeInt(t.dials[k][j2].load());
    motions.setProperty("m"+juce::String(i*8+j),bytes.getMemoryBlock().toBase64Encoding(),nullptr);
 }
 for(int i=0;i<16;i++){
    juce::MemoryOutputStream bytes;auto& mo=engine.motion[i];bytes.writeBool(mo.blend.load());
    for(auto& c:mo.corners){bytes.writeBool(c.valid.load());for(auto& x:c.value)bytes.writeFloat(x.load());}
    motions.setProperty("c"+juce::String(i),bytes.getMemoryBlock().toBase64Encoding(),nullptr);
 }
 tree.addChild(motions,-1,nullptr);tree.addChild(samplesTree,-1,nullptr);if(auto xml=tree.createXml())copyXmlToBinary(*xml,dest);}
void MachineDNAProcessor::setStateInformation(const void*data,int size){if(size<=0||size>128*1024*1024)return;if(auto xml=getXmlFromBinary(data,size)){auto tree=juce::ValueTree::fromXml(*xml);if(!tree.hasType("MachineDNA"))return;kitCancel.store(true);auto motions=tree.getChildWithName("Gestures");
 for(int i=0;i<128;++i){
    auto& t=engine.motion[i/8].tapes[i%8];t.length.store(0);
    juce::MemoryBlock bytes;if(bytes.fromBase64Encoding(motions.getProperty("m"+juce::String(i)).toString())){
        juce::MemoryInputStream stream(bytes,false);int tag=stream.readInt();
        const int n=tag<0?int(std::min<int64_t>(512,-int64_t(tag))):std::min(512,int(bytes.getSize()/4));
        if(tag>=0)stream.setPosition(0);
        for(int k=0;k<n;++k)t.points[k].store(stream.readInt()&0xffffff);
        t.mask.store(tag<0?stream.readInt()&131071:0);
        if(t.mask.load())for(int k=0;k<n;++k)for(int j=0;j<17;j++)t.dials[k][j].store((unsigned short)stream.readInt());
        t.length.store(n);
    }
 }
 for(int i=0;i<16;i++){
    juce::MemoryBlock bytes;bytes.fromBase64Encoding(motions.getProperty("c"+juce::String(i)).toString());
    juce::MemoryInputStream stream(bytes,false);auto& mo=engine.motion[i];mo.blend.store(stream.readBool());
    for(auto& c:mo.corners){bool valid=stream.readBool();int j=0;for(auto& x:c.value){float v=stream.readFloat();x.store(std::isfinite(v)?md::clip(v,md::Motion::low(j),md::Motion::high(j)):0.f);j++;}c.valid.store(valid);}
 }
 tree.removeChild(motions,nullptr);auto saved=tree.getChildWithName("Samples");tree.removeChild(saved,nullptr);if(!tree.hasProperty("studio11")){
   for(int j=MasterGain;j<=MachineOn;++j){
     auto node=tree.getChildWithProperty("id",gkeys[j]);
     if(!node.isValid()){node=juce::ValueTree("PARAM");node.setProperty("id",gkeys[j],nullptr);tree.addChild(node,-1,nullptr);}
     node.setProperty("value",0.f,nullptr);
   }
 }
 parameters.replaceState(tree);
 enqueue({12,0,0});
 {juce::ScopedLock guard(sampleLock);
 for(int i=0;i<16;++i)banks[i]=tree["variation"+juce::String(i)].toString().substring(0,80000);
 bankRequest=0;kitFolder=juce::File(tree["kitFolder"].toString());kitRandom=bool(tree["kitRandom"]);for(int i=0;i<16;++i)engine.source[i].store(samples[size_t(i)].get());}for(int i=0;i<saved.getNumChildren()&&i<16;++i){auto item=saved.getChild(i);juce::MemoryBlock bytes;if(bytes.fromBase64Encoding(item["wav"].toString()))loadData(int(item["pad"]),bytes,item["name"].toString(),bool(item["printed"]));}enqueue({2,0,0});}}
juce::AudioProcessor*JUCE_CALLTYPE createPluginFilter(){return new MachineDNAProcessor();}

juce::File MachineDNAProcessor::makeDragFile(){
    juce::MemoryBlock bytes;if(!print.wav(bytes))return {};
    auto file=juce::File::getSpecialLocation(juce::File::tempDirectory).getChildFile("dvd-print-"+juce::Uuid().toString()+".wav");
    if(file.replaceWithData(bytes.getData(),bytes.getSize()))return file;
    return {};
}
void MachineDNAProcessor::printAction(juce::String action,int pad){
    if(action=="start"){enqueue({9,0,0});return;}
    if(action=="stop"){enqueue({10,0,0});return;}
    juce::MemoryBlock bytes;if(!print.wav(bytes))return;
    auto name="dvd-print-"+juce::String(print.generation.load())+".wav";
    if(action=="load"){
        if(!kitBusy.load()&&loadData(pad,bytes,name,true)){
            setParam(pid(pad,"take"),0);
            for(auto key:{"pitch","reverse","grit","Custom"})setParam(pid(pad,key),0);
            for(auto key:{"rate","warp"})setParam(pid(pad,key),1);
            for(auto key:{"x","y"})setParam(pid(pad,key),.5f);
            enqueue({6,pad,0});
            setParam(pid(pad,"length"),float(print.samples.load()*1000./sr));
            setParam(pid(pad,"slices"),1);setParam(pid(pad,"Kind"),0);
            setParam(pid(pad,"Lo"),0);setParam(pid(pad,"Hi"),1);setParam(pid(pad,"start"),0);updateHostDisplay(ChangeDetails().withNonParameterStateChanged(true));
        }
        return;
    }
    if(action!="save")return;
    chooser=std::make_unique<juce::FileChooser>("WAV exportieren",juce::File::getSpecialLocation(juce::File::userMusicDirectory).getChildFile(name),"*.wav");
    chooser->launchAsync(juce::FileBrowserComponent::saveMode|juce::FileBrowserComponent::canSelectFiles|juce::FileBrowserComponent::warnAboutOverwriting,
      [safe=juce::WeakReference<MachineDNAProcessor>(this),bytes=std::move(bytes)](const juce::FileChooser& fc){
        if(!safe||fc.getResult()==juce::File())return;
        auto file=fc.getResult();if(!file.hasFileExtension("wav"))file=file.withFileExtension("wav").getNonexistentSibling();
        auto ok=file.replaceWithData(bytes.getData(),bytes.getSize());
        juce::ScopedLock lock(safe->sampleLock);safe->status=ok?"WAV / "+file.getFileName():juce::String("WAV export failed");
      });
}

#include "Variations.inc"
