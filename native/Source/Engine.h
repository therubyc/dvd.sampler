#pragma once
#include <optional>
#include <array>
#include <memory>
#include <atomic>
#include <vector>
#include <string>
#include <cstdint>
#include <cmath>
#include <algorithm>
#include "Performance.h"
#include "Life.h"
#include "Fill.h"
namespace md {
constexpr int pads=16, steps=16, maxVoices=96;
constexpr double pi=3.14159265358979323846;
template<class T>T clip(T x,T a,T b){return std::max(a,std::min(b,x));}
struct Sample { float normGain=1; bool printed=false; std::vector<float> data; double rate=44100; std::string name; std::string saved; std::array<float,512> wave{}; mutable std::atomic<int> users{0}; Sample()=default; Sample(Sample&&s) noexcept:normGain(s.normGain),printed(s.printed),data(std::move(s.data)),rate(s.rate),name(std::move(s.name)),saved(std::move(s.saved)),wave(s.wave){} };
struct Slot { int recipe=0; float character=.3f, mix=0; };
#include "Voice13.h"
#include "Choke.h"
struct Mapping {
 float arc[16]{};float bars=1,bend=0,nodes[16]{},random[7]{},curve[7]{};
 int period=1;bool steps=false;
 float at(double bar)const{
    double pos=16*(bar/bars-std::floor(bar/bars));
    int i=int(pos)&15;
    if(steps)return nodes[i];
    float f=float(pos-std::floor(pos));f+=bend*f*(1-f);
    const float curve=arc[i];
    if(curve!=0)f=curve>0?f/(1+curve*6*(1-f)):1-(1-f)/(1-curve*6*f);
    return nodes[i]+f*(nodes[(i+1)%16]-nodes[i]);
 }
};
struct Pad { float life=0;bool lifeGroove=false;ChokeRules choke;float lfoBars=1,lfo[7]{}; int rule=0; bool ping=false,grainOn=false;float fine=0,windowMs=46,overlap=1; Mapping mod,second;bool norm=false,fixed=false; Timbre tone;Controls ctl; float depth=.18f,memory=180,decay=.16f,accent=.08f,drift=.05f,pitch=0,length=450,start=0,level=.72f; bool dna=true,mutation=true,perhit=false,mute=false; Slot slot[3]; bool enabled[3]={true,true,true},zoned=false,custom=false;
 int kind=0,split[3]={41,86,116};float z[16]{},amount[17]{},mx[17]{},my[17]{},lo=0,hi=1,cuts[17]{};bool routeX=false,routeY=false;
 std::array<int,16> pattern{}; };
struct Hit {float gain=1,decay=1,cents=0,tone=0,attack=1;};
#include "Circuit.h"
struct Config {bool sync=false;double beatPerBar=0,beats=4;MachineControls machine;Fill fill;std::array<Pad,16> pad;uint32_t seed=4287;double bpm=126,swing=0,ppq=0;float analog=.35f;bool running=false,host=false;};
struct History { uint32_t rng=1; double last=-1,charge=0,drift=0;float random(){rng=1664525u*rng+1013904223u;return float(double(rng)/4294967296.0);} };
struct Playing {float driftValue=0,volume=1;
 Contour contour,filterContour;ColourVoice colour;int key=-1,channel=0,slice=0;dvd::LifeTone lifeTone;
 Slot prior[3];int fade=0;float fxLow=0;bool oldChain=false;
 bool active=false,openHat=false;int pad=0,kill=0;const Sample* sample=nullptr;double pos=0,inc=1,age=0,duration=.5;double first=0,end=0,travel=0,grain=0;float held=0;int hold=0;float chars[3]{};bool backward=false,loop=false,sustain=false;Slot zone;float gain=1,analog=0,toneCoeff=1,toneState=0,attack=.0015f;Slot slot[3];};
class Engine {
public:
 std::vector<Motion> motion=std::vector<Motion>(16);
 std::array<Band,16> filters;
 std::array<std::atomic<float>,16> phase14{},phaseB{},wander{},dnaPitch{},dnaGain{},dnaTime{};
 std::array<std::atomic<unsigned>,16> count14{};
 std::array<float,16> busParts{};
 double freeBar=0;
 int cursor=0; // sample offset of incoming notes within the current block
 double lastHit[16]{};
 // Single audio writer. Each row publishes only completed 1 ms buckets.
 struct Trace {
    static constexpr int width=256;
    struct Row {
      std::atomic<int> length{0};
      std::array<std::atomic<int>,width> values{};
    } rows[8];
    int row=-1,column=0;
    float peak=0;
    double elapsed=0;
    void start(unsigned serial){
       row=int((serial-1)&7);column=0;elapsed=peak=0;
       rows[row].length.store(0);
    }
    void sample(float x,double sampleRate){
       if(row<0||column==width)return;
       if(std::isfinite(x)&&std::abs(x)>std::abs(peak))peak=x;
       elapsed+=1000;
       if(elapsed<sampleRate)return;
       elapsed-=sampleRate;
       rows[row].values[column].store(int(clip(peak*100.f,-31.f,31.f)),std::memory_order_relaxed);
       rows[row].length.store(++column);
       peak=0;
    }
 };
 std::unique_ptr<Trace[]> traces = DVD_SINGLE ? nullptr : std::make_unique<Trace[]>(16);
 std::atomic<int> tracePad{0};
 Circuit circuit;int focus=0;std::array<float,16> direct{};
 void noteOff(int note,int channel){
    for(auto& v:voices)if(v.active&&v.key==note&&v.channel==channel&&v.contour.byNote)
        {v.contour.off(int(v.contour.normal));v.filterContour.off(int(v.filterContour.normal));}
 }
 void midi(int note,int vel,int channel=1){
    if(DVD_SINGLE && !(channel==16 && note>=60 && note<=68)){
        if(cfg.pad[0].ctl.slices>1 && note>=36 && note<52)noteOn(0,vel,note-36,0,note,channel);
        else noteOn(0,vel,0,note-60,note,channel);
        return;
    }
    if(note>=72&&note<88){noteOn(focus,vel,note-72,std::nullopt,note,channel);return;}
    if(note>=60&&note<68){auto& m=motion[focus];m.finish();m.choose(note-59);return;}
    if(note==68){motion[focus].finish();motion[focus].choose(0);return;}
    if(note>=36&&note<52)noteOn(note-36,vel,0,0,note,channel);
 }

 std::array<std::atomic<const Sample*>,16> source{};std::atomic<const Sample*> hazard{nullptr};
 void retire(Playing&v){if(v.active&&v.sample)v.sample->users.fetch_sub(1);v.active=false;}
 std::atomic<int> cutReason{0};
 std::array<std::atomic<int>,16> velocitySeen{};std::atomic<uint64_t> triggers{0};std::atomic<int> currentStep{-1};std::atomic<bool> running{false};
 Config cfg,original;
 void modulate(int frame){
    const float f=cfg.fill.value(frame);
    for(int i=0;i<(DVD_SINGLE?1:16);++i){
        auto& p=cfg.pad[i];const auto& b=original.pad[i];
        auto apply=[&](int j,float base,float lo=0,float hi=1){auto& mo=motion[i];mo.capture(j,base);
            float knob=mo.map(j,base);
            if(mo.active||mo.blend.load())mo.shown[j].store((knob-lo)/(hi-lo),std::memory_order_relaxed);
            return clip(knob+(p.amount[j]*f+p.mx[j]*(motion[i].x-.5f)*2+p.my[j]*(motion[i].y-.5f)*2)*(hi-lo),lo,hi);};
        p.ctl.rate=apply(0,b.ctl.rate,.25f,2);p.ctl.warp=apply(1,b.ctl.warp,.25f,4);
        const auto& map=p.mod;
        double bar=cfg.sync?cfg.fill.bar+frame*cfg.beatPerBar:freeBar;
        phase14[i].store(float(bar/map.bars-std::floor(bar/map.bars)),std::memory_order_relaxed);
        const auto& other=p.second;
        phaseB[i].store(float(bar/other.bars-std::floor(bar/other.bars)),std::memory_order_relaxed);
        const float a=map.at(bar),z=other.at(bar);
        const float sine=DVD_SINGLE?float(std::sin(2*pi*bar/p.lfoBars)):0.f;
        auto depth=[&](int j){return a*map.curve[j]+z*other.curve[j]+sine*p.lfo[j];};
        p.tone.wear=clip(b.tone.wear+depth(0),0.f,1.f);
        p.tone.cut=clip(b.tone.cut*std::exp2(5*depth(1)),20.f,20000.f);
        p.start=clip(apply(2,b.start,0,.95f)+depth(2),0.f,.95f);
        p.pitch=b.pitch+12*depth(3);
        p.tone.drive=clip(b.tone.drive+depth(4),0.f,1.f);
        p.length=b.length*std::exp2(3*depth(5));
        p.level=clip(b.level+depth(6),0.f,1.f);
        p.ctl.base=apply(3,b.ctl.base);
        p.ctl.width=apply(4,b.ctl.width);p.ctl.q=apply(5,b.ctl.q);
        p.depth=apply(6,b.depth);p.memory=apply(7,b.memory,20,1000);
        p.decay=apply(8,b.decay);p.accent=apply(9,b.accent);p.drift=apply(10,b.drift);
        for(int j=0;j<3;j++){
            p.slot[j].character=apply(11+j*2,b.slot[j].character);
            p.slot[j].mix=apply(12+j*2,b.slot[j].mix);
        }
    }
 }
  std::array<History,16> history; std::array<Playing,maxVoices> voices;
 double rate=44100,countdown=0;uint64_t clock=0;uint32_t seedSeen=0;int manualStep=0;int64_t lastHost=-1;bool wasRunning=false;
 void prepare(double sr){filters={};rate=sr;clock=0;wasRunning=false;lastHost=-1;for(auto&v:voices)retire(v);reset();}
 void reset(){circuit.reset(rate);triggers.store(0);for(int i=0;i<16;++i){count14[i].store(0);if(!DVD_SINGLE){traces[i].row=-1;for(auto& r:traces[i].rows)r.length.store(0);}wander[i].store(0);lastHit[i]=-1e9;history[i]=History{};history[i].rng=(cfg.seed+uint32_t(i*7919))?cfg.seed+uint32_t(i*7919):1;}seedSeen=cfg.seed;}
 void panic(){for(auto&v:voices)if(v.active)v.kill=64;currentStep.store(-1);}
 void begin(const Config&c){cursor=0;cfg=original=c;if(seedSeen!=cfg.seed)reset();if(cfg.running&&!wasRunning){countdown=0;manualStep=0;lastHost=-1;}if(!cfg.running&&wasRunning){panic();}wasRunning=cfg.running;running.store(cfg.running);}
 Hit hit(int id,int velocity){
    auto& p=cfg.pad[id];
    if(!p.dna)return{velocity/127.f,1};
    auto& h=history[id];
    const double t=double(clock)/rate*1000,dt=h.last<0?1e9:std::max(0.,t-h.last);
    static const double memory[8]={.24,.18,.12,.22,.17,.25,.16,.16};
    h.charge*=std::exp(-dt/std::max(20.f,p.memory));
    // Time-based correlated drift retains its character across different MIDI densities.
    const double retain=std::exp(-std::min(dt,5000.)/1600.);
    h.drift=retain*h.drift+std::sqrt(1-retain*retain)*(2*h.random()-1)*.65;
    const double noise=2*h.random()-1,a=velocity>=100?p.accent:0,m=h.charge;
    const double depth=p.depth,analog=cfg.analog,charge=m*memory[id%8];
    // Keep velocity continuous internally: MIDI integer rounding hid small changes in 0.3.0.
    const float gain=float(clip(velocity/127.*(1+depth*(noise*.30+h.drift*.18-charge*.65))+a*.07,.002,1.));
    const float decay=float(clip(std::exp(depth*(noise*(.18+p.decay*1.6)+h.drift*p.drift*.8-charge*.85)+a*.08),.35,2.2));
    const float cents=float(clip(depth*(p.drift*(noise*24+h.drift*80)+analog*(noise*55+h.drift*80)),-75.,75.));
    h.charge=clip(m+.45,0.,1.);h.last=t;
    return{gain,decay,cents,float(depth*analog*(noise*.8+h.drift*.7-charge)),float(clip(1+depth*analog*(noise*.6-charge),.4,1.6))};
 }
 void noteOn(int id,int velocity,int slice=0,std::optional<int> transpose=std::nullopt,int key=-1,int channel=0){if(id<0||id>=16)return;auto p=cfg.pad[id];const Sample*s;do{s=source[id].load();hazard.store(s);}while(s!=source[id].load());if(!s||s->data.size()<2||p.mute){hazard.store(nullptr);return;}s->users.fetch_add(1);hazard.store(nullptr);auto h=hit(id,clip(velocity,1,127));
 const unsigned serial=count14[id].fetch_add(1)+1;
 if(!DVD_SINGLE)traces[id].start(serial);
 uint32_t bits=serial*0x9e3779b9u+id*173u+cfg.seed;
 bits=(bits^(bits>>16))*0x7feb352du;bits^=bits>>15;
 float r=0;
 if(serial%std::max(1,p.mod.period)==0){
    float toss=float(bits&65535u)/32767.5f-1;
    r=p.mod.period==1?clip(.55f*wander[id].load()+.73f*toss,-1.f,1.f):std::copysign(.55f+.45f*std::abs(toss),toss);
 }
 wander[id].store(r);
 p.start=clip(p.start+r*p.mod.random[2],0.f,.95f);
 p.pitch+=12*r*p.mod.random[3];
 p.length*=std::exp2(3*r*p.mod.random[5]);
 if(p.fixed){p.tone.gate=1;p.tone.chance=0;h.decay=1;h.attack=1;}
 const double songBar=cfg.sync?cfg.fill.bar+cursor*cfg.beatPerBar:freeBar;
 dvd::LifeHit life;
 if(DVD_SINGLE){
    const double now=clock/rate;
    dvd::LifeSettings knobs;
    knobs.mode=p.lifeGroove?dvd::LifeMode::groove:dvd::LifeMode::machine;
    knobs.amount=p.life;knobs.drift=p.drift;knobs.memoryMs=p.memory;knobs.seed=cfg.seed;
    dvd::LifePlace place;
    place.bar=songBar;place.beatsPerBar=cfg.beats;place.synced=cfg.sync;
    place.hit=int64_t(serial);place.gapMs=(now-lastHit[id])*1000;
    life=dvd::makeLife(knobs,place,slice*128+std::max(0,key));
    lastHit[id]=now;
    h.gain*=life.gain();h.cents+=life.cents;
    if(!p.fixed)h.decay*=life.decay;
    dnaPitch[id].store(h.cents);
    dnaGain[id].store(h.gain*127.f/std::max(1,velocity)-1.f);
    dnaTime[id].store(h.decay-1.f);
 }
 circuit.strike(cfg.machine,id,clock/rate,velocity/127.f,cfg.seed,h);velocitySeen[id].store(velocity);triggers.fetch_add(1);
 if(id%8==2||id%8==3)for(auto&v:voices)if(v.active&&v.openHat)v.kill=64;
 Playing*chosen=nullptr;int same=0;Playing*old=nullptr;for(auto&v:voices){if(!v.active&&!chosen)chosen=&v;if(v.active&&v.pad==id){++same;if(!old||v.age>old->age)old=&v;}}if(same>=(DVD_SINGLE?32:6)&&old)chosen=old;if(!chosen)chosen=&*std::max_element(voices.begin(),voices.end(),[](auto&a,auto&b){return a.age<b.age;});
 const bool stealing=chosen->active;retire(*chosen);*chosen=Playing{};auto&v=*chosen;v.active=true;v.pad=id;v.openHat=id%8==3;v.sample=s;v.pos=clip(double(p.start),0.,.95)*double(s->data.size());v.inc=s->rate/rate*std::pow(2.,(double(p.pitch)+(h.cents+p.fine)/100.)/12);v.duration=std::max(.012,std::min((double(s->data.size())-v.pos)/s->rate/std::pow(2.,(double(p.pitch)+(h.cents+p.fine)/100.)/12),p.length/1000.*h.decay));const int count=p.ctl.slices;
 const double part=double(s->data.size())/count;
 v.first=(slice%count+p.start)*part;v.end=(slice%count+1)*part;
 if(count>1&&p.custom){int k=slice%count;double left=p.cuts[k],right=p.cuts[k+1];
 if(right>left){v.first=(left+p.start*(right-left))*s->data.size();v.end=right*s->data.size();}}
 if(count==1&&p.hi>p.lo){v.first=(p.lo+p.start*(p.hi-p.lo))*s->data.size();v.end=p.hi*s->data.size();}
 if(transpose)v.inc*=std::exp2(*transpose/12.);
 else if(p.kind==2)v.inc*=std::exp2((slice-5)/12.);
 if(DVD_SINGLE){
    // Rule 1 chokes matching notes only. Rule 2 treats the whole instrument as a group.
    int reason=stealing?5:0;
    const auto& rules=p.choke;
    const bool turned=!p.fixed&&cfg.sync&&rules.turn(songBar,cfg.beats);
    const bool sliced=p.ctl.slices>1;
    const bool grouped=rules.hat&&(!sliced||((rules.group>>(slice&15))&1));
    const int edge=int(rate*.001*p.tone.edge);
    for(auto& prior:voices)if(&prior!=&v&&prior.active&&prior.pad==id){
       if(p.kind==3||p.ping||p.fixed){reason=p.fixed?4:3;continue;}
       int fade=-1;
       if(p.rule==2||(p.rule==1&&prior.channel==channel&&prior.key==key)){fade=edge;reason=p.rule;}
       else if(grouped&&(!sliced||((rules.group>>(prior.slice&15))&1))){fade=edge;reason=7;}
       else{
          const double seconds=prior.age/rate;
          const float ms=rules.fade(seconds*cfg.bpm/60,seconds,p.tone.edge);
          if(ms>=0){fade=int(rate*.001*ms);if(!reason)reason=8;}
       }
       if(fade>=0){prior.contour.off(fade);prior.filterContour.off(fade);}
    }
    const bool soft=velocity<=std::lround(127*p.tone.chance);
    // TURN swaps open and closed under HAT. Without HAT it closes the hit.
    const bool shorten=!p.fixed&&(p.rule==4||(p.rule==3&&soft)||(rules.hat&&!sliced?soft!=turned:turned));
    p.tone.chance=shorten?1.f:0.f;
    cutReason.store(turned?9:shorten?6:reason);
    v.slice=slice;v.lifeTone.start(life,rate);
 }
 if(p.kind==3||p.ping||p.fixed){v.loop=(p.kind==3||p.ping)&&!p.fixed;for(auto& prior:voices)if(&prior!=&v&&prior.active&&prior.pad==id)prior.kill=64;}
 if(DVD_SINGLE&&!v.loop&&life.offset>0)v.first+=std::min(double(life.offset)*s->rate,.02*std::max(0.,v.end-v.first));
 v.pos=v.first;v.duration=p.length/1000.*h.decay;
 if((s->printed&&p.tone.gate==0) || (DVD_SINGLE && !s->saved.empty() && p.kind==2 && !p.tone.gate))v.sustain=true;
 if(count>1&&!p.tone.gate)v.duration=std::max(.012,(v.end-v.first)/s->rate*p.ctl.warp/p.ctl.rate*h.decay);
 v.driftValue=r;v.volume=clip(p.level+r*p.mod.random[6],0.f,1.f);
 v.gain=h.gain;v.analog=p.dna?cfg.analog*p.depth:0;v.attack=.0015f*h.attack;const double hz=std::min(rate*.45,14000*std::exp(double(h.tone)*2));v.toneCoeff=float(1-std::exp(-2*pi*hz/rate));
 if(p.zoned){
    const float* z=p.z+4*((velocity>=p.split[0])+(velocity>=p.split[1])+(velocity>=p.split[2]));
    const int fx[]={0,5,4,2,3,8};
    v.zone={fx[clip(int(z[0]),0,5)],z[1],z[1]};v.duration*=std::max(.01f,z[2]);v.gain*=z[3];
 }
 if(p.fixed){v.duration=p.length*.001;v.sustain=false;}
 v.key=key;v.channel=channel;
 auto tone=p.tone;
 if(DVD_SINGLE&&p.fixed){tone.attack=p.tone.attack;h.decay=1;}
 else tone.attack*=h.attack;
 v.contour.start(tone,rate,v.duration,v.loop||v.sustain,key>=0,DVD_SINGLE?0.f:(tone.chance>0?history[id].random():1.f),h.decay);
 v.colour.start(tone,rate);
 tone.gate=tone.gate==2?2:1;
 tone.attack=tone.filterAttack;tone.decay=tone.fall;tone.sustain=tone.filterSustain;
 tone.release=tone.filterRelease;tone.chance=0;
 v.filterContour.start(tone,rate,v.duration,v.loop||v.sustain,key>=0,1,1);
 for(int j=0;j<3;++j){v.slot[j]=p.mutation&&p.enabled[j]?p.slot[j]:Slot{};if(p.perhit&&v.slot[j].recipe&&v.slot[j].mix>0)v.slot[j].character=clip(v.slot[j].character+(history[id].random()-.5f)*.24f,0.f,1.f);v.chars[j]=v.slot[j].character-p.slot[j].character;}}
 float read(const Playing&v,int stage,double index)const {const auto&s=*v.sample;const double N=double(s.data.size());if(!(index>=v.first&&index<v.end-1&&index<N-1))return 0;if(stage< -1){auto i=size_t(index);const float f=float(index-double(i));return s.data[i]*(1-f)+s.data[i+1]*f;}
 const Slot&slot=stage<0?v.zone:(v.oldChain?v.prior[stage]:v.slot[stage]);if(!slot.recipe||slot.mix<=0)return read(v,stage-1,index);const double c=slot.character,t=(index-v.first)/s.rate;const float dry=read(v,stage-1,index);float wet=dry;
 switch(slot.recipe){
 case 1:wet=read(v,stage-1,index+std::sin(2*pi*(3+c*26)*t)*(.0005+c*.008)*s.rate);break;
 case 2:{const double n=std::max(12.,std::round(s.rate*(.001+c*.024)));wet=read(v,stage-1,v.first+std::fmod(std::max(0.,index-v.first),n))*float(std::exp(-t/std::max(.06,N/s.rate*.8)));break;}
 case 3:{const double tau=.008+c*.07,phase=index+c*5*tau*s.rate*(1-std::exp(-t/tau));wet=read(v,stage-1,phase);break;}
 case 4:wet=dry*float((1+(1+c*4)*std::exp(-t/.008))/(1+c));break;
 case 5:{const double q=std::pow(2.,std::round(12-c*7)),n=std::max(1.,std::round(1+c*13));wet=float(std::round(read(v,stage-1,std::floor(index/n)*n)*q)/q);break;}
 case 6:wet=read(v,stage-1,index+std::sin(2*pi*(30+c*1100)*t)*(.0001+c*.003)*s.rate);break;
 case 7:wet=dry*float(std::sin(2*pi*(25+c*1800)*t));break;
 case 8:wet=read(v,stage-1,v.end-2-(index-v.first));break;
 case 9:{const double d=std::max(1.,std::round(s.rate*(.001+c*.018)));wet=(dry+(index>=d?read(v,stage-1,index-d)*.68f:0.f))*.72f;break;}
 case 10:{const double seg=std::max(1.,std::floor(N/(2+std::floor(c*6)))),i=v.first+std::fmod(std::max(0.,index-v.first),seg);wet=read(v,stage-1,i)*float(std::exp(-(i-v.first)/(s.rate*.045)));break;}
 case 11:wet=float(std::tanh(dry*(1+8*c))/(1+.9*c));break;
 case 12:wet=float(.68*std::sin(dry*(1+6*c)));break;
#include "Disc.h"
 default:break;
 }return clip(dry*(1-slot.mix)+wet*slot.mix,-2.f,2.f);}
 float render(int frame){
 if(cfg.running){bool trigger=false;int step=0;if(cfg.host){const double ticks=(cfg.ppq+double(frame)*cfg.bpm/(60*rate))*4,pair=std::floor(ticks/2),phase=ticks-2*pair;const int64_t absolute=int64_t(pair)*2+(phase>=1+cfg.swing?1:0);if(absolute!=lastHost){lastHost=absolute;step=int((absolute%16+16)%16);trigger=true;}}
 else{if(countdown<=0){step=manualStep;manualStep=(manualStep+1)%16;countdown+=60/cfg.bpm/4*rate*(step%2==0?1+cfg.swing:1-cfg.swing);trigger=true;}--countdown;}
 if(trigger){currentStep.store(step);for(int i=0;i<16;++i)if(cfg.pad[i].pattern[step])noteOn(i,cfg.pad[i].pattern[step]==2?120:88,0,0);}}
 constexpr int count=DVD_SINGLE?1:16;
 if(clock%32==0)circuit.tick(cfg.machine,rate);
 if(clock%32==0)for(int i=0;i<count;++i){
    auto& c=cfg.pad[i].ctl;
    motion[i].tick(c,cfg.sync?4096*cfg.beatPerBar:32*cfg.bpm*32/(60*rate));
    filters[i].update(rate,c,(motion[i].blend.load()||cfg.pad[i].routeY)?.5f:motion[i].y);
 }
 float bus[16]={};
 for(auto&v:voices)if(v.active){const double t=v.age/rate;if(v.loop&&v.first+v.travel>=v.end-1){v.travel=0;if(cfg.pad[v.pad].ping)v.backward=!v.backward;}if((!v.contour.enabled&&!v.loop&&!v.sustain&&t>=v.duration)||v.first+v.travel>=v.end-1){retire(v);continue;}float env;if(t<v.attack)env=v.gain*float(t/v.attack);else if(v.loop||v.sustain)env=v.gain;else env=v.gain*float(std::exp(std::log(.0001/std::max(.0001f,v.gain))*(t-v.attack)/std::max(.001,v.duration-v.attack)));const auto& current=cfg.pad[v.pad];auto tone=current.tone;
 const auto* mod=current.mod.random;
 tone.wear=clip(tone.wear+v.driftValue*mod[0],0.f,1.f);
 if(mod[1])tone.cut=clip(tone.cut*std::exp2(5*v.driftValue*mod[1]),20.f,20000.f);
 tone.drive=clip(tone.drive+v.driftValue*mod[4],0.f,1.f);
 v.volume+=.01f*(clip(current.level+v.driftValue*mod[6],0.f,1.f)-v.volume);
 const float level=v.contour.advance(int(v.age),int(tone.edge*.001*rate));
 if(v.contour.releaseLeft==0){retire(v);continue;}
 env=(v.contour.enabled?v.gain:env)*level;
 bool finished=false;if(v.kill>0){env*=v.kill/64.f;finished=--v.kill==0;}const auto& c=cfg.pad[v.pad].ctl;
 const auto& morph=motion[v.pad];
 const int ramp=std::max(32,int(.006*rate));
 if(!v.fade&&int(v.age)%16==0){
 bool changed=false;
 for(int j=0;j<3;++j){
    v.prior[j]=v.slot[j];
    const auto& pad=cfg.pad[v.pad];
    v.slot[j]=pad.enabled[j]&&pad.mutation?pad.slot[j]:Slot{};
    v.slot[j].character=clip(v.slot[j].character+v.chars[j]+(j==2||morph.blend.load()||(j?pad.routeY:pad.routeX)?0.f:(j?morph.y:morph.x)-.5f),0.f,1.f);
 }
 for(int j=0;j<3;++j){
    const auto& a=v.prior[j];const auto& b=v.slot[j];
    if(a.recipe!=b.recipe||a.mix!=b.mix||a.character!=b.character)changed=true;
 }
 if(changed&&v.age>0)v.fade=ramp;
 }
 const double speed=v.colour.wobble(tone.style,t)*circuit.pitch*v.inc*c.rate*std::exp2((morph.blend.load()||cfg.pad[v.pad].routeX)?0.:(morph.x-.5)*.8);
 const double step=speed/c.warp;
 // Two overlapping 46 ms grains. At unity warp both read heads coincide.
 const double span=std::max(8.,std::min(rate*.001*(current.grainOn?current.windowMs:46.),(v.end-v.first)/(4*speed)));
 auto head=[&](double phase){
    double offset=v.travel+(speed-step)*phase*span*std::min(1.,v.age/(2*span));
    if(current.grainOn)offset=clip(offset+(.5-phase)*span*speed*.22*std::min(1.,v.age/span),0.,std::max(0.,v.end-v.first-2));
    double index=(c.reverse!=v.backward)?v.end-2-offset:v.first+offset;
    float current=read(v,2,index);
    if(!v.fade)return current;
    v.oldChain=true;float before=read(v,2,index);v.oldChain=false;
    float f=float(v.fade)/ramp;
    return current+(before-current)*f*f*(3-2*f);
 };
 float x=head(v.grain);
 if(c.warp!=1||current.grainOn){
    const float w=clip(float(.5-.5*std::cos(2*pi*v.grain)/(current.grainOn?current.overlap:1.f)),0.f,1.f);
    x=x*w+head(v.grain<.5?v.grain+.5:v.grain-.5)*(1-w);
 }
 if(v.fade)--v.fade;
 // Round hard edges of clocked, folded and spliced signals only.
 float rough=0;
 for(const auto& fx:v.slot)if(fx.recipe==2||fx.recipe==5||fx.recipe==10||fx.recipe==12||fx.recipe==16||fx.recipe==17||fx.recipe==20||fx.recipe==21||fx.recipe==23)
     rough=std::max(rough,fx.mix);
 v.fxLow+=std::min(1.f,float(29200/rate))*(x-v.fxLow);
 x+=(v.fxLow-x)*rough;
 v.travel+=step;v.grain+=1/span;if(v.grain>=1)--v.grain;
 if(c.grit){
    if(--v.hold<=0){v.hold=std::max(1,int(std::round(rate/(c.grit==1?26040:13020))));v.held=std::round(x*2048)/2048;}
    x=v.held;
 }
 if(current.norm)x*=v.sample->normGain;
 x=v.colour.convert(x,tone,rate,int(v.age));
 float sweepLevel=v.filterContour.advance(int(v.age),1);
 if(tone.mode!=6)x=v.colour.filter(x,tone,c,rate,(morph.blend.load()||cfg.pad[v.pad].routeY)?.5f:morph.y,sweepLevel);
 x=v.lifeTone.process(x);
 if(v.analog>0){v.toneState+=v.toneCoeff*(x-v.toneState);x+=v.analog*(v.toneState-x);const float d=1+v.analog*(2+v.gain);const float bias=.035f*v.analog;x=std::tanh((x+bias)*d)/d-std::tanh(bias*d)/d;}env*=float(std::min(1.,std::max(0.,(v.end-v.first-v.travel)/(32*step))));bus[v.pad]+=x*env*v.volume;v.pos+=v.inc;++v.age;if(finished)retire(v);}float sum=0;const auto& mc=cfg.machine;
 const float bleed=mc.enabled?mc.bleed*.10f:0.f;
 for(int i=0;i<count;++i){
    const float neighbour=count==1?circuit.previous:bus[(i+count-1)%count];
    // Isolate each pad after its VCA, before shared crosstalk and master processing.
    direct[i]=cfg.pad[i].tone.mode==6?filters[i].process(bus[i]):bus[i];
    if(!DVD_SINGLE)traces[i].sample(direct[i],rate);
    busParts[i]=direct[i]+bleed*std::tanh((count==1?neighbour:bus[i])*1.6f);
    sum+=busParts[i];
 }
 circuit.previous=bus[0];++clock;
 freeBar+=cfg.bpm/(240*rate);
 float shaped=std::isfinite(sum)?circuit.colour(sum,mc):0.f;
 const float scale=std::abs(sum)>1.e-12f?shaped/sum:1.f;
 for(int i=0;i<count;++i)busParts[i]*=scale;
 return shaped;
 }
};
inline void waveform(Sample&s){float peak=0;for(float x:s.data)peak=std::max(peak,std::abs(x));s.normGain=peak>.000001f?std::min(31.62f,.891251f/peak):1.f;for(int bin=0;bin<256;++bin){float lo=0,hi=0;size_t a=s.data.size()*size_t(bin)/256,b=s.data.size()*size_t(bin+1)/256;for(size_t n=a;n<b;++n){lo=std::min(lo,s.data[n]);hi=std::max(hi,s.data[n]);}s.wave[size_t(bin*2)]=lo;s.wave[size_t(bin*2+1)]=hi;}}
inline Sample generate(int id){Sample s;const int k=id%8;const int variant=id>=8?1:0;const double sr=s.rate,dur=k==3?.8:k==7?1.1:k==0?.75:.55;const char*names[]={"BD","SD","CH","OH","CP","TOM","PERC","FX"};s.name=std::string("Internal / ")+names[k]+(variant?" II":"");s.data.resize(size_t(std::ceil(dur*sr)));uint32_t rng=84533u+uint32_t(variant*793+int(names[k][0]+32)*31);double phase=0,prev=0;float peak=0;
 for(size_t i=0;i<s.data.size();++i){const double t=i/sr;rng=1664525u*rng+1013904223u;const double n=double(rng)/4294967296.*2-1,h=n-prev;prev=n;const double pitch=variant?1.26:1;double x=0;
 if(k==0){phase+=2*pi*(48*pitch+130*std::exp(-t/.017))/sr;x=std::sin(phase)*std::exp(-t/.14)+h*.07*std::exp(-t/.004);}
 else if(k==1)x=n*.62*std::exp(-t/.085)+std::sin(2*pi*181*pitch*t)*.4*std::exp(-t/.043);
 else if(k==2||k==3)x=(h*.35+std::sin(2*pi*7223*t)*std::sin(2*pi*4971*t)*.2)*std::exp(-t/(k==2?.026:.19));
 else if(k==4){double env=std::exp(-t/.09)*.15;for(double d:{0.,.013,.027})if(t>=d)env+=std::exp(-(t-d)/.014)*.32;x=h*env;}
 else if(k==5){phase+=2*pi*(118*pitch+100*std::exp(-t/.025))/sr;x=std::sin(phase)*std::exp(-t/.14)+n*.06*std::exp(-t/.02);}
 else if(k==6)x=(std::sin(2*pi*543*pitch*t)+.5*std::sin(2*pi*811*t))*std::exp(-t/.06)*.45+h*.15*std::exp(-t/.015);
 else{phase+=2*pi*(140+1700*std::exp(-t/.12))/sr;x=(std::sin(phase)*.5+n*.12)*std::exp(-t/.23);}
 s.data[i]=float(x*std::min(1.,t/.0008));peak=std::max(peak,std::abs(s.data[i]));}
 if(peak>0)for(float&x:s.data)x*=.72f/peak;waveform(s);return s;}
}
