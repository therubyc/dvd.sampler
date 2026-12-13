#pragma once
#include <array>
#include <atomic>
#include <vector>
#include <string>
#include <cstdint>
#include <cmath>
#include <algorithm>
namespace md {
constexpr int pads=16, steps=16, maxVoices=96;
constexpr double pi=3.14159265358979323846;
template<class T>T clip(T x,T a,T b){return std::max(a,std::min(b,x));}
struct Sample { std::vector<float> data; double rate=44100; std::string name; std::string saved; std::array<float,512> wave{}; mutable std::atomic<int> users{0}; Sample()=default; Sample(Sample&&s) noexcept:data(std::move(s.data)),rate(s.rate),name(std::move(s.name)),saved(std::move(s.saved)),wave(s.wave){} };
struct Slot { int recipe=0; float character=.3f, mix=0; };
struct Pad { float depth=.18f,memory=180,decay=.16f,accent=.08f,drift=.05f,pitch=0,length=450,start=0,level=.72f; bool dna=true,mutation=true,perhit=false,mute=false; Slot slot[2]; std::array<int,16> pattern{}; };
struct Config {std::array<Pad,16> pad;uint32_t seed=4287;double bpm=126,swing=0,ppq=0;float analog=.35f;bool running=false,host=false;};
struct History { uint32_t rng=1; double last=-1,charge=0,drift=0;float random(){rng=1664525u*rng+1013904223u;return float(double(rng)/4294967296.0);} };
struct Hit {float gain=1,decay=1,cents=0,tone=0,attack=1;};
struct Playing {bool active=false,openHat=false;int pad=0,kill=0;const Sample* sample=nullptr;double pos=0,inc=1,age=0,duration=.5;float gain=1,analog=0,toneCoeff=1,toneState=0,attack=.0015f;Slot slot[2];};
class Engine {
public:
 std::array<std::atomic<const Sample*>,16> source{};std::atomic<const Sample*> hazard{nullptr};
 void retire(Playing&v){if(v.active&&v.sample)v.sample->users.fetch_sub(1);v.active=false;}
 std::atomic<uint64_t> triggers{0};std::atomic<int> currentStep{-1};std::atomic<bool> running{false};
 Config cfg; std::array<History,16> history; std::array<Playing,maxVoices> voices;
 double rate=44100,countdown=0;uint64_t clock=0;uint32_t seedSeen=0;int manualStep=0;int64_t lastHost=-1;bool wasRunning=false;
 void prepare(double sr){rate=sr;clock=0;wasRunning=false;lastHost=-1;for(auto&v:voices)retire(v);reset();}
 void reset(){triggers.store(0);for(int i=0;i<16;++i){history[i]=History{};history[i].rng=(cfg.seed+uint32_t(i*7919))?cfg.seed+uint32_t(i*7919):1;}seedSeen=cfg.seed;}
 void panic(){for(auto&v:voices)if(v.active)v.kill=64;currentStep.store(-1);}
 void begin(const Config&c){cfg=c;if(seedSeen!=cfg.seed)reset();if(cfg.running&&!wasRunning){countdown=0;manualStep=0;lastHost=-1;}if(!cfg.running&&wasRunning){panic();}wasRunning=cfg.running;running.store(cfg.running);}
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
 void noteOn(int id,int velocity){if(id<0||id>=16)return;auto&p=cfg.pad[id];const Sample*s;do{s=source[id].load();hazard.store(s);}while(s!=source[id].load());if(!s||s->data.size()<2||p.mute){hazard.store(nullptr);return;}s->users.fetch_add(1);hazard.store(nullptr);const auto h=hit(id,clip(velocity,1,127));triggers.fetch_add(1);
 if(id%8==2||id%8==3)for(auto&v:voices)if(v.active&&v.openHat)v.kill=64;
 Playing*chosen=nullptr;int same=0;Playing*old=nullptr;for(auto&v:voices){if(!v.active&&!chosen)chosen=&v;if(v.active&&v.pad==id){++same;if(!old||v.age>old->age)old=&v;}}if(same>=6&&old)chosen=old;if(!chosen)chosen=&*std::max_element(voices.begin(),voices.end(),[](auto&a,auto&b){return a.age<b.age;});
 retire(*chosen);*chosen=Playing{};auto&v=*chosen;v.active=true;v.pad=id;v.openHat=id%8==3;v.sample=s;v.pos=clip(double(p.start),0.,.95)*double(s->data.size());v.inc=s->rate/rate*std::pow(2.,(double(p.pitch)+h.cents/100.)/12);v.duration=std::max(.012,std::min((double(s->data.size())-v.pos)/s->rate/std::pow(2.,(double(p.pitch)+h.cents/100.)/12),p.length/1000.*h.decay));v.gain=p.level*h.gain;v.analog=p.dna?cfg.analog*p.depth:0;v.attack=.0015f*h.attack;const double hz=std::min(rate*.45,14000*std::exp(double(h.tone)*2));v.toneCoeff=float(1-std::exp(-2*pi*hz/rate));
 for(int j=0;j<2;++j){v.slot[j]=p.mutation?p.slot[j]:Slot{};if(p.perhit&&v.slot[j].recipe&&v.slot[j].mix>0)v.slot[j].character=clip(v.slot[j].character+(history[id].random()-.5f)*.24f,0.f,1.f);}}
 float read(const Playing&v,int stage,double index)const {const auto&s=*v.sample;const double N=double(s.data.size());if(stage<0){if(index<0||index>=N-1)return 0;auto i=size_t(index);const float f=float(index-double(i));return s.data[i]*(1-f)+s.data[i+1]*f;}
 const Slot&slot=v.slot[stage];if(!slot.recipe||slot.mix<=0)return read(v,stage-1,index);const double c=slot.character,t=index/s.rate;const float dry=read(v,stage-1,index);float wet=dry;
 switch(slot.recipe){
 case 1:wet=read(v,stage-1,index+std::sin(2*pi*(3+c*26)*t)*(.0005+c*.008)*s.rate);break;
 case 2:{const double n=std::max(12.,std::round(s.rate*(.001+c*.024)));wet=read(v,stage-1,std::fmod(std::max(0.,index),n))*float(std::exp(-t/std::max(.06,N/s.rate*.8)));break;}
 case 3:{const double tau=.008+c*.07,phase=index+c*5*tau*s.rate*(1-std::exp(-t/tau));wet=read(v,stage-1,phase);break;}
 case 4:wet=dry*float((1+(1+c*4)*std::exp(-t/.008))/(1+c));break;
 case 5:{const double q=std::pow(2.,std::round(12-c*10)),n=std::max(1.,std::round(1+c*28));wet=float(std::round(read(v,stage-1,std::floor(index/n)*n)*q)/q);break;}
 case 6:wet=read(v,stage-1,index+std::sin(2*pi*(30+c*1100)*t)*(.0001+c*.003)*s.rate);break;
 case 7:wet=dry*float(std::sin(2*pi*(25+c*1800)*t));break;
 case 8:wet=read(v,stage-1,N-1-index);break;
 case 9:{const double d=std::max(1.,std::round(s.rate*(.001+c*.018)));wet=(dry+(index>=d?read(v,stage-1,index-d)*.8f:0.f))/.95f;break;}
 case 10:{const double seg=std::max(1.,std::floor(N/(2+std::floor(c*6)))),i=std::fmod(std::max(0.,index),seg);wet=read(v,stage-1,i)*float(std::exp(-i/(s.rate*.045)));break;}
 default:break;
 }return clip(dry*(1-slot.mix)+wet*slot.mix,-2.f,2.f);}
 float render(int frame){
 if(cfg.running){bool trigger=false;int step=0;if(cfg.host){const double ticks=(cfg.ppq+double(frame)*cfg.bpm/(60*rate))*4,pair=std::floor(ticks/2),phase=ticks-2*pair;const int64_t absolute=int64_t(pair)*2+(phase>=1+cfg.swing?1:0);if(absolute!=lastHost){lastHost=absolute;step=int((absolute%16+16)%16);trigger=true;}}
 else{if(countdown<=0){step=manualStep;manualStep=(manualStep+1)%16;countdown+=60/cfg.bpm/4*rate*(step%2==0?1+cfg.swing:1-cfg.swing);trigger=true;}--countdown;}
 if(trigger){currentStep.store(step);for(int i=0;i<16;++i)if(cfg.pad[i].pattern[step])noteOn(i,cfg.pad[i].pattern[step]==2?120:88);}}
 float sum=0;for(auto&v:voices)if(v.active){const double t=v.age/rate;if(t>=v.duration||v.pos>=double(v.sample->data.size()-1)){retire(v);continue;}float env;if(t<v.attack)env=v.gain*float(t/v.attack);else env=v.gain*float(std::exp(std::log(.0001/std::max(.0001f,v.gain))*(t-v.attack)/std::max(.001,v.duration-v.attack)));bool finished=false;if(v.kill>0){env*=v.kill/64.f;finished=--v.kill==0;}float x=read(v,1,v.pos);if(v.analog>0){v.toneState+=v.toneCoeff*(x-v.toneState);x+=v.analog*(v.toneState-x);const float d=1+v.analog*(2+v.gain);const float bias=.035f*v.analog;x=std::tanh((x+bias)*d)/d-std::tanh(bias*d)/d;}sum+=x*env;v.pos+=v.inc;++v.age;if(finished)retire(v);}++clock;return std::isfinite(sum)?sum:0.f;
 }
};
inline void waveform(Sample&s){for(int bin=0;bin<256;++bin){float lo=0,hi=0;size_t a=s.data.size()*size_t(bin)/256,b=s.data.size()*size_t(bin+1)/256;for(size_t n=a;n<b;++n){lo=std::min(lo,s.data[n]);hi=std::max(hi,s.data[n]);}s.wave[size_t(bin*2)]=lo;s.wave[size_t(bin*2+1)]=hi;}}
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
