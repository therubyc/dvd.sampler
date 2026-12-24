#include "Plugin.h"
const char*MachineDNAProcessor::pkeys[PN]={"depth","memory","decay","accent","drift","pitch","length","start","level","dna","mutationOn","perhit","muted","recipeA","characterA","intensityA","recipeB","characterB","intensityB","base","width","q","rate","warp","x","y","slices","grit","reverse","take","RecipeC","CharC","MixC","OnA","OnB","OnC","Kind","Lo","Hi","Zones","Split1","Split2","Split3","Z0","Z1","Z2","Z3","Z4","Z5","Z6","Z7","Z8","Z9","Z10","Z11","Z12","Z13","Z14","Z15","F0","F1","F2","F3","F4","F5","F6","F7","F8","F9","F10","F11","F12","F13","F14","F15","F16","Cut0","Cut1","Cut2","Cut3","Cut4","Cut5","Cut6","Cut7","Cut8","Cut9","Cut10","Cut11","Cut12","Cut13","Cut14","Custom","Mx0","Mx1","Mx2","Mx3","Mx4","Mx5","Mx6","Mx7","Mx8","Mx9","Mx10","Mx11","Mx12","Mx13","Mx14","Mx15","Mx16","My0","My1","My2","My3","My4","My5","My6","My7","My8","My9","My10","My11","My12","My13","My14","My15","My16","Style","VCF","Gate","Condition","Input","Freq","Push","Sweep","Fall","Attack","DecayMs","Sustain","Release","Choke","Short","Edge","FAtk","FSus","FRel","Routing","Norm","Fixed","CurveBars","Steps","Period","Bend","Node0","Node1","Node2","Node3","Node4","Node5","Node6","Node7","Node8","Node9","Node10","Node11","Node12","Node13","Node14","Node15","DWear","DCut","DStart","DPitch","DDrive","DHold","DVol","LWear","LCut","LStart","LPitch","LDrive","LHold","LVol","BarsB","StepsB","BendB","BNode0","BNode1","BNode2","BNode3","BNode4","BNode5","BNode6","BNode7","BNode8","BNode9","BNode10","BNode11","BNode12","BNode13","BNode14","BNode15","BWear","BCut","BStart","BPitch","BDrive","BHold","BVol","ArcA0","ArcA1","ArcA2","ArcA3","ArcA4","ArcA5","ArcA6","ArcA7","ArcA8","ArcA9","ArcA10","ArcA11","ArcA12","ArcA13","ArcA14","ArcA15","ArcB0","ArcB1","ArcB2","ArcB3","ArcB4","ArcB5","ArcB6","ArcB7","ArcB8","ArcB9","ArcB10","ArcB11","ArcB12","ArcB13","ArcB14","ArcB15","PingPong","GrainMs","Overlap","FineTune","ModeOff","GrainOn","ChokeRule","LfoRate","Lfo0","Lfo1","Lfo2","Lfo3","Lfo4","Lfo5","Lfo6","Life","Hat","Tight","Turn","HatGroup","LifeMode"};
const char*MachineDNAProcessor::gkeys[GN]={"bpm","swing","seed","mode","cutoff","resonance","drive","mix","output","play","host","analog","FillOn","Every","Span","Shape","masterGain","masterDrive","machineOn","power","heat","bleed","fatigue","tolerance","wow","recovery","splitPost","splitOut"};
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
 for(int j=F0;j<=F16;++j)lo[j]=-1;for(int j=Mx0;j<Style;j++)lo[j]=-1;
 lo[Style]=0;hi[Style]=8;st[Style]=1;d[Style]=0;
 lo[VCF]=0;hi[VCF]=6;st[VCF]=1;d[VCF]=(k==2||k==3)?5:1;
 lo[Gate]=0;hi[Gate]=2;st[Gate]=1;d[Gate]=1;
 lo[Condition]=0;hi[Condition]=1;st[Condition]=0.001;d[Condition]=0.2;
 lo[Input]=-12;hi[Input]=18;st[Input]=0.1;d[Input]=0;
 lo[Freq]=20;hi[Freq]=20000;st[Freq]=1;d[Freq]=(k==2||k==3)?3400:7500;
 lo[Push]=0;hi[Push]=1;st[Push]=0.001;d[Push]=0.32;
 lo[Sweep]=-7;hi[Sweep]=7;st[Sweep]=0.01;d[Sweep]=(k==2||k==3)?-.5:1.6;
 lo[Fall]=3;hi[Fall]=2500;st[Fall]=1;d[Fall]=95;
 lo[Attack]=0.1;hi[Attack]=1500;st[Attack]=0.1;d[Attack]=0.6;
 lo[DecayMs]=3;hi[DecayMs]=4000;st[DecayMs]=1;d[DecayMs]=DVD_SINGLE?650:260;
 lo[Sustain]=0;hi[Sustain]=1;st[Sustain]=0.001;d[Sustain]=DVD_SINGLE?.85f:.26f;
 lo[Release]=2;hi[Release]=3000;st[Release]=1;d[Release]=98;
 lo[Choke]=0;hi[Choke]=1;st[Choke]=0.001;d[Choke]=0;
 lo[Short]=3;hi[Short]=600;st[Short]=1;d[Short]=55;
 lo[Edge]=1;hi[Edge]=100;st[Edge]=1;d[Edge]=8;
 lo[FAtk]=.1f;hi[FAtk]=1500;st[FAtk]=.1f;d[FAtk]=.2f;
 lo[Fall]=3;hi[Fall]=4000;d[Fall]=420;
 lo[FRel]=2;hi[FRel]=3000;st[FRel]=1;d[FRel]=90;
 d[Routing]=1;
 for(int j=0;j<15;++j)d[Cut0+j]=(j+1)/16.f;
 st[Norm]=st[Fixed]=st[CurveBars]=st[Steps]=st[Period]=1;
 hi[Period]=32;d[Period]=1;lo[Period]=1;
 hi[CurveBars]=4;d[CurveBars]=2;
 for(int j=Bend;j<PN;j++)lo[j]=-1;
 lo[BarsB]=lo[StepsB]=0;hi[BarsB]=4;d[BarsB]=2;st[StepsB]=st[BarsB]=1;
 if(DVD_SINGLE){d[Length]=2000;d[Dna]=0;d[Choke]=.5f;} // LIFE is the default variation in the sampler
 for(int j=0;j<ArcA0;++j)add(pid(i,pkeys[j]),"Pad "+juce::String(i+1)+" "+pkeys[j],lo[j],hi[j],st[j],d[j]);
 for(int s=0;s<16;++s){int v=0;if(i==0&&(s==0||s==6||s==8||s==11))v=s==0?2:1;if(i==1&&(s==4||s==12))v=2;if(i==2&&s%2==0)v=s%4==0?2:1;if(i==3&&s==14)v=1;if(i==6&&s==10)v=1;if(i==13&&s==15)v=1;add(pid(i,("s"+juce::String(s)).toRawUTF8()),"Pad "+juce::String(i+1)+" step "+juce::String(s+1),0,2,1,float(v));}}
 float lo[GN]={50,0,1,0,100,.5f,0,0,-24,0,0,0},hi[GN]={220,.6f,16777215,2,18000,8,24,1,0,1,1,1},st[GN]={1,.01f,1,1,1,.01f,.1f,.001f,.1f,1,1,.001f},d[GN]={126,0,4287,0,12000,.7f,3,.22f,-3,0,0,.35f};lo[Every]=1;hi[Every]=32;d[Every]=4;hi[Span]=4;d[Span]=2;hi[Shape]=4;hi[FillOn]=1;
 for(int j=FillOn;j<=Shape;++j)st[j]=1;
 lo[MasterGain]=-24;hi[MasterGain]=18;st[MasterGain]=.1f;d[MasterGain]=9;
 hi[MasterDrive]=18;st[MasterDrive]=.1f;d[MasterDrive]=1;
 const float factory[]={1,.18f,.24f,.05f,.24f,.15f,.09f,.35f};
 for(int j=MachineOn;j<=Recovery;j++){hi[j]=1;st[j]=j==MachineOn?1.f:.001f;d[j]=factory[j-MachineOn];}
 hi[SplitPost]=st[SplitPost]=d[SplitPost]=1;hi[SplitOut]=st[SplitOut]=1;
 for(int i=0;i<(DVD_SINGLE?SplitOut:GN);++i)add(gkeys[i],gkeys[i],lo[i],hi[i],st[i],d[i]);
 if(DVD_SINGLE){
   for(int j=ArcA0;j<=ArcB15;++j)add(pid(0,pkeys[j]),pkeys[j],-1,1,.001f,0);
   add(pid(0,"PingPong"),"Ping pong",0,1,1,0);
   add(pid(0,"GrainMs"),"Grain ms",10,150,.1f,46);
   add(pid(0,"Overlap"),"Grain overlap",.05f,1,.001f,1);
   add(pid(0,"FineTune"),"Fine tune",-100,100,.1f,0);
   add(pid(0,"ModeOff"),"Bypass conversion",0,1,1,0);
   add(pid(0,"GrainOn"),"Grain playback",0,1,1,0);
   add(pid(0,"ChokeRule"),"Choke rule",0,4,1,0);
   add(pid(0,"LfoRate"),"LFO sync",0,5,1,3);
   for(int k=0;k<7;k++)add(pid(0,pkeys[Lfo0+k]),juce::String("LFO ")+(pkeys[DWear+k]+1),-1,1,.001f,0);
   add(pid(0,"Life"),"Life",0,1,.001f,.4f);
   add(pid(0,"Hat"),"Choke hat",0,1,1,0);
   add(pid(0,"Tight"),"Choke tight",0,1,.001f,0);
   add(pid(0,"Turn"),"Choke turn",0,3,1,0);
   add(pid(0,"HatGroup"),"Choke slice group",0,65535,1,65535);
   add(pid(0,"LifeMode"),"Life groove",0,1,1,0);
 }
 return l;
}
MachineDNAProcessor::BusesProperties MachineDNAProcessor::makeBuses(){
 BusesProperties buses;
 buses.addBus(false,DVD_SINGLE?"Output":"Mix / Pad 01",juce::AudioChannelSet::stereo(),true);
 if(!DVD_SINGLE)for(int i=2;i<=16;++i)
    buses.addBus(false,"Pad "+juce::String(i).paddedLeft('0',2),juce::AudioChannelSet::stereo(),false);
 return buses;
}
MachineDNAProcessor::MachineDNAProcessor():AudioProcessor(makeBuses()),parameters(*this,nullptr,"MachineDNA",layout()){
 for(int i=0;i<16;++i){for(int j=0;j<(DVD_SINGLE?PN:ArcA0);++j)pv[i][j]=parameters.getRawParameterValue(pid(DVD_SINGLE?0:i,pkeys[j]));for(int s=0;s<16;++s)sv[i][s]=parameters.getRawParameterValue(pid(DVD_SINGLE?0:i,("s"+juce::String(s)).toRawUTF8()));auto sample=std::make_unique<md::Sample>(md::generate(i));engine.source[i].store(sample.get());samples.push_back(std::move(sample));}for(int i=0;i<GN;++i)gv[i]=parameters.getRawParameterValue(gkeys[i]);
}
void MachineDNAProcessor::setParam(const juce::String&id,float v){if(!std::isfinite(v))return;if(auto*p=parameters.getParameter(id)){v=p->convertTo0to1(v);if(std::abs(p->getValue()-v)>1e-7f){p->beginChangeGesture();p->setValueNotifyingHost(md::clip(v,0.f,1.f));p->endChangeGesture();}}}
bool MachineDNAProcessor::enqueue(Command c){int a,b,n,m;queue.prepareToWrite(1,a,n,b,m);if(n){commands[size_t(a)]=c;queue.finishedWrite(1);return true;}return false;}
void MachineDNAProcessor::prepareToPlay(double r,int block){print.stop();sr=r;engine.prepare(r);
 masterGain.reset(r,.02);masterDrive.reset(r,.02);
 masterGain.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(gv[MasterGain]->load()));
 masterDrive.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(gv[MasterDrive]->load()));juce::dsp::ProcessSpec spec{r,juce::uint32(block),DVD_SINGLE?1u:16u};low1.prepare(spec);low2.prepare(spec);low1.setType(juce::dsp::StateVariableTPTFilterType::lowpass);low2.setType(juce::dsp::StateVariableTPTFilterType::lowpass);wet.reset(r,.02);output.reset(r,.02);drive.reset(r,.02);wet.setCurrentAndTargetValue(gv[Mix]->load());output.setCurrentAndTargetValue(.4f*std::pow(10.f,gv[Output]->load()/20));drive.setCurrentAndTargetValue(std::pow(10.f,gv[Drive]->load()/20));}
bool MachineDNAProcessor::isBusesLayoutSupported(const BusesLayout&l)const{
 if(l.outputBuses.size()!=(DVD_SINGLE?1:16))return false;
 for(int i=1;i<l.outputBuses.size();++i)
    if(!l.outputBuses[i].isDisabled()&&l.outputBuses[i]!=juce::AudioChannelSet::stereo())return false;
 return l.getMainInputChannelSet().isDisabled()&&(l.getMainOutputChannelSet()==juce::AudioChannelSet::stereo()||l.getMainOutputChannelSet()==juce::AudioChannelSet::mono());}
void MachineDNAProcessor::processBlock(juce::AudioBuffer<float>&buffer,juce::MidiBuffer&midi){juce::ScopedNoDenormals no;buffer.clear();md::Config c;for(int i=0;i<16;++i){auto&p=c.pad[i];auto&v=pv[i];p.ctl={v[Base]->load(),v[Width]->load(),v[Q]->load(),v[Rate]->load(),v[Warp]->load(),v[X]->load(),v[Y]->load(),int(v[Slices]->load()),int(v[Grit]->load()),int(v[Take]->load()),v[Reverse]->load()>.5f};
 p.slot[2]={int(v[RecipeC]->load()),v[CharC]->load(),v[MixC]->load()};
 for(int j=0;j<3;j++){p.enabled[j]=v[OnA+j]->load()>.5f;p.split[j]=int(v[Split1+j]->load());}
 p.tone={int(v[Style]->load()),int(v[VCF]->load()),int(v[Gate]->load()),v[Condition]->load(),v[Input]->load(),v[Freq]->load(),v[Push]->load(),v[Sweep]->load(),v[Fall]->load(),v[Attack]->load(),v[DecayMs]->load(),v[Sustain]->load(),v[Release]->load(),v[Choke]->load(),v[Short]->load(),v[Edge]->load(),v[FAtk]->load(),v[FSus]->load(),v[FRel]->load(),v[Routing]->load()};
 if(DVD_SINGLE){
    for(int k=0;k<16;++k){p.mod.arc[k]=v[ArcA0+k]->load();p.second.arc[k]=v[ArcB0+k]->load();}
    p.ping=v[PingPong]->load()>.5f;p.fine=v[FineTune]->load();
    p.lfoBars=std::exp2(v[LfoRate]->load()-3);
    for(int k=0;k<7;k++)p.lfo[k]=v[Lfo0+k]->load();
    p.life=v[Life]->load();p.lifeGroove=v[LifeMode]->load()>.5f;
    p.choke={v[Hat]->load()>.5f,v[Tight]->load(),int(v[Turn]->load())?1<<int(v[Turn]->load()):0,int(v[HatGroup]->load())};
    p.rule=int(v[ChokeRule]->load());p.grainOn=v[GrainOn]->load()>.5f;p.windowMs=v[GrainMs]->load();p.overlap=v[Overlap]->load();
    if(v[ModeOff]->load()>.5f){p.tone.style=0;p.tone.input=0;}
 }
 p.kind=int(v[Kind]->load());p.lo=v[Lo]->load();p.hi=v[Hi]->load();p.zoned=v[Zones]->load()>.5f;
 for(int j=0;j<16;j++)p.z[j]=v[Z0+j]->load();
 for(int j=0;j<17;j++){
    p.amount[j]=v[F0+j]->load();p.mx[j]=v[Mx0+j]->load();p.my[j]=v[My0+j]->load();
    p.routeX|=std::abs(p.mx[j])>.0001f;p.routeY|=std::abs(p.my[j])>.0001f;
 }
 p.norm=v[Norm]->load()>.5f;p.fixed=v[Fixed]->load()>.5f;
 p.mod.bars=std::exp2(v[CurveBars]->load()-2);p.mod.steps=v[Steps]->load()>.5f;
 p.mod.period=int(v[Period]->load());p.mod.bend=v[Bend]->load();
 for(int j=0;j<16;++j)p.mod.nodes[j]=v[Node0+j]->load();
 for(int j=0;j<7;++j){p.mod.random[j]=v[DWear+j]->load();p.mod.curve[j]=v[LWear+j]->load();}
 p.second.bars=std::exp2(v[BarsB]->load()-2);p.second.steps=v[StepsB]->load()>.5f;p.second.bend=v[BendB]->load();
 for(int j=0;j<16;++j)p.second.nodes[j]=v[BNode0+j]->load();
 for(int j=0;j<7;++j)p.second.curve[j]=v[BWear+j]->load();
 p.custom=v[Custom]->load()>.5f;
 for(int j=1;j<16;j++)p.cuts[j]=v[Cut0+j-1]->load();
 p.cuts[p.ctl.slices]=1;
 p.depth=v[Depth]->load();p.memory=v[Memory]->load();p.decay=v[Decay]->load();p.accent=v[Accent]->load();p.drift=v[Drift]->load();p.pitch=v[Pitch]->load();p.length=v[Length]->load();p.start=v[Start]->load();p.level=v[Level]->load();p.dna=v[Dna]->load()>.5f;p.mutation=v[Mutation]->load()>.5f;p.perhit=v[PerHit]->load()>.5f;p.mute=v[Mute]->load()>.5f;p.slot[0]={int(v[RecipeA]->load()),v[CharA]->load(),v[MixA]->load()};p.slot[1]={int(v[RecipeB]->load()),v[CharB]->load(),v[MixB]->load()};for(int s=0;s<16;++s)p.pattern[s]=int(sv[i][s]->load());}
 c.analog=gv[Analog]->load();c.seed=uint32_t(gv[Seed]->load());c.bpm=gv[Bpm]->load();c.swing=gv[Swing]->load();c.running=gv[Play]->load()>.5f;c.host=gv[Host]->load()>.5f;if(c.host||DVD_SINGLE){c.running=false;if(auto*ph=getPlayHead())if(auto pos=ph->getPosition()){c.bpm=md::clip(pos->getBpm().orFallback(c.bpm),20.,400.);c.ppq=pos->getPpqPosition().orFallback(0.);c.running=pos->getIsPlaying()&&pos->getPpqPosition().hasValue();}}if(DVD_SINGLE)c.running=false;effectiveBpm.store(c.bpm);
 double hostBeats=4;
 auto& f=c.fill;f.bars=int(gv[Every]->load());f.shape=int(gv[Shape]->load());
 f.length=std::ldexp(1.,int(gv[Span]->load())-4);f.audition=preview.load();
 if(auto* ph=getPlayHead())if(auto pos=ph->getPosition())if(pos->getIsPlaying()&&pos->getPpqPosition()){
    double beats=4;
    if(auto sig=pos->getTimeSignature())if(sig->numerator>0&&sig->denominator>0)beats=sig->numerator*4./sig->denominator;
    hostBeats=beats;
    f.active=true;f.bar=*pos->getPpqPosition()/beats;
    if(pos->getBarCount()&&pos->getPpqPositionOfLastBarStart())f.bar=double(*pos->getBarCount())+(*pos->getPpqPosition()-*pos->getPpqPositionOfLastBarStart())/beats;
    f.increment=pos->getBpm().orFallback(c.bpm)/(60*sr*beats);
 }
 const bool rolling=f.active;
 if(!c.running)internalBar=0;
 if(c.running&&!c.host&&!f.active){f.active=true;f.bar=internalBar;f.increment=c.bpm/(240*sr);internalBar+=f.increment*buffer.getNumSamples();}
 c.beats=hostBeats;c.sync=f.active;c.beatPerBar=f.active?f.increment:0;
 barPhase.store(f.active?float(f.phase(0)):-1.f);f.active=f.active&&gv[FillOn]->load()>.5f;fillValue.store(f.value(0));
 c.machine={gv[MachineOn]->load()>.5f,gv[Power]->load(),gv[Heat]->load(),gv[Bleed]->load(),gv[Fatigue]->load(),gv[Tolerance]->load(),gv[Wow]->load(),gv[Recovery]->load()};
 masterGain.setTargetValue(juce::Decibels::decibelsToGain(gv[MasterGain]->load()));
 masterDrive.setTargetValue(juce::Decibels::decibelsToGain(gv[MasterDrive]->load()));
 float blockPeak=0,levels[16]{};
 const bool post=gv[SplitPost]->load()>.5f;
 const bool split=!DVD_SINGLE&&gv[SplitOut]->load()>.5f;
 // JUCE packs enabled buses. Never infer the pad number from a channel offset.
 struct Dest{float *left=nullptr,*right=nullptr;};
 std::array<Dest,16> dest{};
 for(int i=0;i<(split?16:1);++i){
    if(getChannelCountOfBus(false,i)==0)continue;
    auto bus=getBusBuffer(buffer,false,i);
    if(bus.getNumChannels())dest[i].left=bus.getWritePointer(0);
    if(bus.getNumChannels()>1)dest[i].right=bus.getWritePointer(1);
 }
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
 else if(cmd.type==4)engine.motion[cmd.pad].start(cmd.velocity&15,(cmd.velocity>>4)&131071,cmd.velocity>>21);
 else if(cmd.type==5)engine.motion[cmd.pad].finish();
 else if(cmd.type==6){auto& m=engine.motion[cmd.pad];m.finish();m.choose(cmd.velocity);}else if(cmd.type==1)engine.panic();else if(cmd.type==2){engine.panic();engine.reset();for(auto& mo:engine.motion)mo.finish();}};for(int i=0;i<n;++i)handle(a+i);for(int i=0;i<m;++i)handle(b+i);queue.finishedRead(n+m);
 const float cutoff=std::min(gv[Cutoff]->load(),float(sr*.49));low1.setCutoffFrequency(cutoff);low2.setCutoffFrequency(cutoff);low1.setResonance(gv[Resonance]->load());low2.setResonance(.707f);wet.setTargetValue(gv[Mix]->load());output.setTargetValue(.4f*std::pow(10.f,gv[Output]->load()/20));drive.setTargetValue(std::pow(10.f,gv[Drive]->load()/20));const int mode=int(gv[Mode]->load());auto it=midi.cbegin();
 for(int s=0;s<buffer.getNumSamples();++s){engine.cursor=s;if(s%32==0)engine.modulate(s);while(it!=midi.cend()&&(*it).samplePosition<=s){const auto msg=(*it).getMessage();if(msg.isNoteOn())engine.midi(msg.getNoteNumber(),msg.getVelocity(),msg.getChannel());else if(msg.isNoteOff())engine.noteOff(msg.getNoteNumber(),msg.getChannel());else if(msg.isAllNotesOff()||msg.isAllSoundOff())engine.panic();++it;}const float dry=engine.render(s);
 // Keep one linear filter history per source. Apply the shared nonlinear
 // transfer as a common gain at each stage, including the final soft knee.
 constexpr int pads=DVD_SINGLE?1:16;
 float filtered[16]{},total=0;
 for(int i=0;i<pads;i++){
    filtered[i]=low2.processSample(i,low1.processSample(i,engine.busParts[i]));
    total+=filtered[i];
 }
 float x=total;const float d=drive.getNextValue();if(mode==1)x=std::round(x*2048)/2048;if(mode!=2)x=std::tanh((x+(mode==0?.025f*x*x:0))*d)/std::tanh(d);const float mix=wet.getNextValue();const float trim=output.getNextValue();
 const float pre=dry*(1-mix)+x*mix;
 float y=pre*trim;
 const float amount=masterDrive.getNextValue();
 if(amount>1.00001f)y=std::tanh(y*amount)/std::sqrt(amount);
 const float gain=masterGain.getNextValue();y*=gain;
 if(!std::isfinite(y))y=0;
 if(std::abs(y)>.78f)y=std::copysign(.78f+.19f*std::tanh((std::abs(y)-.78f)/.19f),y);
 const float wetRatio=std::abs(total)>1e-10f?x/total:(mode==1?0.f:mode==2?1.f:d/std::tanh(d));
 const float ratio=std::abs(pre)>1e-10f?y/pre:gain*trim*std::sqrt(amount);
 // With opposing polarities the sum can be safe while a stem clips.
 // Fade towards a same-sign allocation in that case, preserving the sum.
 float parts[16]{},largest=0;
 for(int i=0;i<pads;i++){
    parts[i]=((1-mix)*engine.busParts[i]+mix*filtered[i]*wetRatio)*ratio;
    largest=std::max(largest,std::abs(parts[i]));
 }
 if(largest>.97f){
    float compatible=0;
    for(float part:parts)if(part*y>0)compatible+=part;
    float share=compatible!=0?y/compatible:0,blend=0;
    for(float part:parts)if(std::abs(part)>.97f){
       float target=part*y>0?std::abs(part*share):0;
       blend=std::max(blend,(std::abs(part)-.97f)/std::max(1.e-12f,std::abs(part)-target));
    }
    for(float& part:parts)part+=std::min(1.f,blend)*((part*y>0?part*share:0.f)-part);
 }
 for(int i=0;i<pads;i++){
    if(post)engine.direct[i]=parts[i];
    levels[i]=std::max(levels[i],std::abs(engine.direct[i]));
 }
 if(DVD_SINGLE&&++traceClock>=16){
    traceClock=0;const auto pos=outputIndex.load(std::memory_order_relaxed);
    outputTrace[pos%256].store(y,std::memory_order_relaxed);outputIndex.store(pos+1);
 }
 blockPeak=std::max(blockPeak,std::abs(y));print.push(y,rolling,f.bar+s*f.increment,f.increment);for(int i=0;i<(split?16:1);++i){
    const float sample=split?engine.direct[i]:y;
    const float out=std::isfinite(sample)?sample:0.f;
    if(dest[i].left)dest[i].left[s]=out;
    if(dest[i].right)dest[i].right[s]=out;
 }
 }
 const float release=float(std::exp(-buffer.getNumSamples()/(sr*.26)));
 for(int i=0;i<(DVD_SINGLE?1:16);i++)meters[i].store(std::max(levels[i],meters[i].load()*release));
 peak.store(std::max(blockPeak,peak.load()*float(std::exp(-buffer.getNumSamples()/(sr*.4)))));
 for(int i=0;i<(DVD_SINGLE?1:16);++i){
    const auto& circuit=engine.circuit;
    const double age=std::max(0.,engine.clock/sr-circuit.stamps[i]);
    strain[i].store(c.machine.enabled?circuit.tired[i]*c.machine.fatigue*float(std::exp(-age/(.045+.92*c.machine.recovery))):0.f);
 }
 if(DVD_SINGLE){
    const md::Playing* last=nullptr;
    for(const auto& v:engine.voices)if(v.active&&(!last||v.age<last->age))last=&v;
    if(last){
        const bool reversed=engine.cfg.pad[0].ctl.reverse!=last->backward;
        double index=reversed?last->end-2-last->travel:last->first+last->travel;
        readHead.store(float(md::clip(index/last->sample->data.size(),0.,1.)));
        headAge.store(float(last->age/sr));
    }else readHead.store(-1);
 }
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
 if(type=="global"){for(int j=Mode;j<(DVD_SINGLE?SplitOut:GN);j++)if(data["key"].toString()==gkeys[j])setParam(gkeys[j],number(data["value"]));return;}
 if(type=="control"){
    auto key=data["key"].toString();
    for(int j=0;j<(DVD_SINGLE?PN:ArcA0);++j)if(key==pkeys[j])setParam(pid(pad,pkeys[j]),number(data["value"]));
    return;
 }
 if(type=="xy"){setParam(pid(pad,"x"),number(data["x"]));setParam(pid(pad,"y"),number(data["y"]));return;}
 if(type=="focus"){engine.tracePad.store(md::clip(pad,0,15));enqueue({3,pad,0});return;}
 if(type=="record"||type=="finish"||type=="recall"){
    int slot=md::clip(int(data["slot"]),type=="record"?1:0,8);
    if(type=="record")slot|=(md::clip(int(data["mask"]),0,131071)<<4)|(md::clip(int(data["bars"]),0,4)<<21);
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
juce::var MachineDNAProcessor::snapshot(){juce::ScopedLock metadataGuard(sampleLock);auto result=object();for(int j=FillOn;j<(DVD_SINGLE?SplitOut:GN);j++)prop(result,gkeys[j],gv[j]->load());
 juce::Array<juce::var> peaks;for(auto& x:print.peaks)peaks.add(x.load());prop(result,"peaks",peaks);prop(result,"issue",print.issue.load());prop(result,"printState",print.state.load());prop(result,"duration",print.samples.load()/sr);prop(result,"generation",print.generation.load());
 if(DVD_SINGLE){
   juce::Array<juce::var> scope;const auto pos=outputIndex.load();
   for(unsigned k=0;k<256;k++)scope.add(outputTrace[(pos+k)%256].load());
   prop(result,"outputTrace",scope);prop(result,"readHead",readHead.load());prop(result,"headAge",headAge.load());
 }
 prop(result,"peak",peak.load());prop(result,"stress",stress.load());prop(result,"temperature",temperature.load());
 if(bankRequest>=0){prop(result,"bankPad",bankRequest);prop(result,"bankJSON",banks[bankRequest]);bankRequest=-1;}
 prop(result,"fill",fillValue.load());prop(result,"bar",barPhase.load());prop(result,"single",bool(DVD_SINGLE));juce::Array<juce::var>array;for(int i=0;i<16;++i){auto p=object();
 auto& mo=engine.motion[i];prop(p,"phaseB",engine.phaseB[i].load());prop(p,"strain",strain[i].load());prop(p,"meter",meters[i].load());prop(p,"phase14",engine.phase14[i].load());
 if(!DVD_SINGLE && i==engine.tracePad.load()){
    juce::Array<juce::var> traces;
    for(const auto& row:engine.traces[i].rows){
        char encoded[std::tuple_size<decltype(row.values)>::value+1]{};
        const int n=row.length.load();
        for(int k=0;k<n;++k)encoded[k]=char(80+row.values[k].load(std::memory_order_relaxed));
        traces.add(juce::String(encoded));
    }
    prop(p,"trace",traces);
 }
 if(DVD_SINGLE){prop(p,"cutReason",engine.cutReason.load());prop(p,"dnaPitch",engine.dnaPitch[i].load());prop(p,"dnaGain",engine.dnaGain[i].load());prop(p,"dnaTime",engine.dnaTime[i].load());}
 prop(p,"wander",engine.wander[i].load());prop(p,"hits",int(engine.count14[i].load()));prop(p,"velocity",engine.velocitySeen[i].load());prop(p,"point",mo.display.load());int active=mo.selected.load();prop(p,"active",active);
 juce::Array<juce::var> trail;
 int view=mo.writing.load();if(!view)view=active; if(view>0&&view<=8){auto& tape=mo.tapes[view-1];int n=tape.length.load();for(int k=0;k<n;k+=std::max(1,n/128))trail.add(tape.points[(k+tape.offset.load())%n].load());}
 prop(p,"trail",trail);
 int mask=active?mo.tapes[active-1].mask.load():0;prop(p,"mask",mask);
 juce::Array<juce::var> shown;if(mask||mo.blend.load())for(auto& x:mo.shown)shown.add(x.load());prop(p,"shown",shown);
 prop(p,"progress",mo.progress.load());prop(p,"writing",mo.writing.load());prop(p,"blend",mo.blend.load());
 int valid=0;for(int j=0;j<4;j++)if(mo.corners[j].valid.load())valid|=1<<j;prop(p,"corners",valid);
 juce::Array<juce::var> lengths;for(auto& t:mo.tapes)lengths.add(t.length.load());prop(p,"lengths",lengths);
 for(int j=RecipeA;j<(DVD_SINGLE?PN:ArcA0);++j)prop(p,pkeys[j],pv[i][j]->load());
 for(int j=0;j<=Mute;++j)prop(p,pkeys[j],pv[i][j]->load());juce::Array<juce::var>slots;for(int k=0;k<2;++k){auto slot=object();prop(slot,"recipe",int(pv[i][k?RecipeB:RecipeA]->load()));prop(slot,"character",pv[i][k?CharB:CharA]->load());prop(slot,"intensity",pv[i][k?MixB:MixA]->load());slots.add(slot);}prop(p,"slots",slots);juce::Array<juce::var>seq;for(int s=0;s<16;++s)seq.add(int(sv[i][s]->load()));prop(p,"steps",seq);if(auto*sample=engine.source[i].load()){prop(p,"duration",sample->data.size()/sample->rate);prop(p,"name",juce::String(sample->name));juce::Array<juce::var>wave;for(float value:sample->wave)wave.add(value);prop(p,"wave",wave);}array.add(p);}prop(result,"pads",array);for(int j:{Bpm,Swing,Seed,Host})prop(result,gkeys[j],gv[j]->load());auto color=object();for(int j=Cutoff;j<=Output;++j)prop(color,gkeys[j],gv[j]->load());const char*modes[]={"tape","sampler","clean"};prop(color,"mode",modes[md::clip(int(gv[Mode]->load()),0,2)]);prop(color,"analog",gv[Analog]->load());prop(result,"color",color);prop(result,"kitBusy",kitBusy.load());prop(result,"folder",kitFolder.getFileName());prop(result,"fillMode",kitRandom?"random":"match");prop(result,"playing",engine.running.load());prop(result,"step",engine.currentStep.load());prop(result,"tempo",effectiveBpm.load());prop(result,"triggers",juce::int64(engine.triggers.load()));{juce::ScopedLock lock(sampleLock);prop(result,"status",status);}return result;}
void MachineDNAProcessor::getStateInformation(juce::MemoryBlock&dest){juce::ScopedLock metadataGuard(sampleLock);auto tree=parameters.copyState();
 tree.setProperty("voice13",true,nullptr);tree.setProperty("studio11",true,nullptr);
 for(int i=0;i<16;++i)tree.setProperty("variation"+juce::String(i),banks[i],nullptr);tree.setProperty("kitFolder",kitFolder.getFullPathName(),nullptr);tree.setProperty("kitRandom",kitRandom,nullptr);juce::ValueTree samplesTree("Samples");for(int i=0;i<16;++i)if(auto*s=engine.source[i].load())if(!s->saved.empty()){juce::ValueTree child("Sample");child.setProperty("pad",i,nullptr);child.setProperty("name",juce::String(s->name),nullptr);child.setProperty("printed",s->printed,nullptr);child.setProperty("wav",juce::String(s->saved),nullptr);samplesTree.addChild(child,-1,nullptr);}juce::ValueTree motions("Gestures");
 for(int i=0;i<16;++i)for(int j=0;j<8;++j){
    auto& t=engine.motion[i].tapes[j];int n=t.length.load();if(!n)continue;
    juce::MemoryOutputStream bytes;bytes.writeInt(-n);for(int k=0;k<n;++k)bytes.writeInt(t.points[(k+t.offset.load())%n].load());
    bytes.writeInt(t.mask.load());
    if(t.mask.load())for(int k=0;k<n;k++)for(int j2=0;j2<17;j2++)bytes.writeInt(t.dials[(k+t.offset.load())%n][j2].load());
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
    auto& t=engine.motion[i/8].tapes[i%8];t.offset.store(0);t.length.store(0);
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
 // Sessions saved before LIFE keep their sound.
 if(DVD_SINGLE&&!tree.getChildWithProperty("id",pid(0,"Life")).isValid()){
   juce::ValueTree node("PARAM");node.setProperty("id",pid(0,"Life"),nullptr);node.setProperty("value",0.f,nullptr);tree.addChild(node,-1,nullptr);
 }
 if(!tree.hasProperty("voice13")){
   for(int i=0;i<(DVD_SINGLE?1:16);++i)for(int j=Style;j<(DVD_SINGLE?PN:ArcA0);++j){
      const auto id=pid(i,pkeys[j]);
      auto node=tree.getChildWithProperty("id",id);
      if(node.isValid())continue;
      auto* param=parameters.getParameter(id);
      float def=param->convertFrom0to1(param->getDefaultValue());
      node=juce::ValueTree("PARAM");node.setProperty("id",id,nullptr);
      node.setProperty("value",j==VCF?6.f:j==Gate?0.f:def,nullptr);tree.addChild(node,-1,nullptr);
   }
 }
 if(DVD_SINGLE)for(int j=ArcA0;j<PN;++j){
    const auto id=pid(0,pkeys[j]);
    if(tree.getChildWithProperty("id",id).isValid())continue;
    auto* param=parameters.getParameter(id);
    juce::ValueTree node("PARAM");node.setProperty("id",id,nullptr);
    node.setProperty("value",param->convertFrom0to1(param->getDefaultValue()),nullptr);tree.addChild(node,-1,nullptr);
 }
 if(!DVD_SINGLE&&!tree.getChildWithProperty("id","splitOut").isValid()){
    juce::ValueTree node("PARAM");node.setProperty("id","splitOut",nullptr);node.setProperty("value",0.f,nullptr);tree.addChild(node,-1,nullptr);
 }
 // Restoring a 1.3 split session preserves its pre-master routing.
 if(!tree.getChildWithProperty("id","splitPost").isValid()){
    juce::ValueTree node("PARAM");node.setProperty("id","splitPost",nullptr);node.setProperty("value",0.f,nullptr);tree.addChild(node,-1,nullptr);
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
            setParam(pid(pad,"take"),0);setParam(pid(pad,"Gate"),0);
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
