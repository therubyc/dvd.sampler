#include "Plugin.h"
#include <iostream>
static void require(bool ok,const char* what){if(!ok)throw std::runtime_error(what);std::cout<<"ok  "<<what<<"\n";}
struct Host final:juce::AudioPlayHead {
 double ppq=0;bool playing=true;
 juce::Optional<PositionInfo> getPosition()const override{
    PositionInfo p;p.setBpm(120.);p.setPpqPosition(ppq);p.setIsPlaying(playing);
    p.setTimeSignature(TimeSignature{4,4});return p;}
};
struct Note{double beat;int key,velocity;};
// Renders at 48 kHz, 120 BPM: one beat is 24000 samples.
static std::vector<float> play(MachineDNAProcessor& p,const std::vector<Note>& notes,double beats,int block=256,double from=0,bool rolling=true){
 Host host;host.playing=rolling;p.setPlayHead(&host);p.prepareToPlay(48000,block);
 std::vector<float> out;juce::AudioBuffer<float> audio(2,block);
 const int64_t begin=int64_t(from*24000),end=begin+int64_t(beats*24000);
 for(int64_t at=begin;at<end;at+=block){
    juce::MidiBuffer midi;host.ppq=at/24000.;
    for(const auto& n:notes){const auto where=int64_t(std::llround((from+n.beat)*24000));
       if(where>=at&&where<at+block)midi.addEvent(juce::MidiMessage::noteOn(1,n.key,juce::uint8(n.velocity)),int(where-at));}
    p.processBlock(audio,midi);
    out.insert(out.end(),audio.getReadPointer(0),audio.getReadPointer(0)+block);
 }
 p.setPlayHead(nullptr);return out;
}
static double energy(const std::vector<float>& x,double beat,double length){
 double e=0;const size_t a=size_t(beat*24000),b=std::min(x.size(),size_t((beat+length)*24000));
 for(size_t i=a;i<b;i++)e+=double(x[i])*x[i];
 return std::sqrt(e/double(std::max<size_t>(1,b-a)));
}
static double difference(const std::vector<float>& a,const std::vector<float>& b){
 double m=0;for(size_t i=0;i<std::min(a.size(),b.size());i++)m=std::max(m,double(std::abs(a[i]-b[i])));return m;
}
static std::unique_ptr<MachineDNAProcessor> fresh(){
 auto p=std::make_unique<MachineDNAProcessor>();
 // Noise-free long source, so tails show what the choke does.
 auto tone=std::make_unique<md::Sample>();tone->data.resize(88200);tone->name="tone";
 for(size_t i=0;i<tone->data.size();i++)tone->data[i]=.5f*float(std::sin(i*.12));
 md::waveform(*tone);p->engine.source[0].store(tone.get());p->samples.push_back(std::move(tone));
 p->setParam("machineOn",0);p->setParam("p0_mutationOn",0);
 return p;
}
int main(){juce::ScopedJuceInitialiser_GUI init;try{
 std::vector<Note> sixteenths;for(int i=0;i<32;i++)sixteenths.push_back({i*.25,60,90});
 {
    auto p=fresh();
    require(p->parameters.getRawParameterValue("p0_Life")->load()>.3f&&p->parameters.getRawParameterValue("p0_dna")->load()==0,"new instances start with LIFE");
    const auto a=play(*p,sixteenths,8),b=play(*p,sixteenths,8);
    require(difference(a,b)==0,"same song position repeats exactly");
    const auto wide=play(*p,sixteenths,8,1024);
    require(difference(a,wide)<.02,"block size does not change the variation");
    const auto later=play(*p,sixteenths,8,256,32);
    require(difference(a,later)>.005,"other bars vary");
    p->setParam("p0_drift",1);
    require(difference(a,play(*p,sixteenths,8))>.005,"DRIFT acts without DNA");
    p->setParam("p0_Life",0);
    const auto off=play(*p,sixteenths,8),moved=play(*p,sixteenths,8,256,32);
    require(difference(off,moved)<1.e-6,"LIFE 0 is static");
    p->setParam("p0_Life",.4f);
    const auto stopped=play(*p,sixteenths,8,256,0,false);
    require(energy(stopped,0,8)>.001&&difference(stopped,off)>.001,"LIFE works without a running host");
 }
 {
    double spread[2]{};
    for(int mode=0;mode<2;mode++){
       dvd::LifeSettings knobs;knobs.amount=1;knobs.mode=mode?dvd::LifeMode::groove:dvd::LifeMode::machine;
       double worst=0,sum=0,square=0;int n=0;
       for(int bar=0;bar<256;bar++)for(int k=0;k<16;k++){
          dvd::LifePlace place;place.bar=bar+k/16.;place.synced=true;place.gapMs=125;
          const auto g=dvd::makeLife(knobs,place,60);
          if(!(std::isfinite(g.db)&&g.decay>.4f&&g.decay<2.2f&&std::abs(g.cents)<=15.1f&&g.offset>=0&&g.offset<=.0011f))throw std::runtime_error("LIFE out of range");
          worst=std::max(worst,double(std::abs(g.db)));sum+=g.db;square+=g.db*g.db;n++;
       }
       spread[mode]=std::sqrt(square/n-sum/n*sum/n);
       std::cout<<(mode?"GROOVE":"MACHINE")<<" 100 %: spread "<<spread[mode]<<" dB, max "<<worst<<" dB, mean "<<sum/n<<" dB\n";
       require(worst<(mode?7:2)&&std::abs(sum/n)<(mode?1:.1),"LIFE stays bounded and centred");
    }
    require(spread[0]*3<spread[1],"MACHINE is far subtler than GROOVE");
    for(double beats:{3.,3.5,4.,5.,.25})require(std::isfinite(dvd::life::accent(-1.3,beats))&&std::isfinite(dvd::life::accent(7.9,beats)),"accents accept any meter");
 }
 {
    auto p=fresh();require(p->parameters.getRawParameterValue("p0_LifeMode")->load()==0,"new instances start with MACHINE");
    const auto machine=play(*p,sixteenths,8);
    p->setParam("p0_LifeMode",1);const auto groove=play(*p,sixteenths,8);
    p->setParam("p0_LifeMode",0);require(difference(machine,play(*p,sixteenths,8))==0,"switching back restores MACHINE");
    require(difference(machine,groove)>.005,"mode switch changes the sound");
 }
 {
    auto p=fresh();p->setParam("p0_Life",0);
    const std::vector<Note> hats{{0,60,110},{1,60,40}};
    const auto open=play(*p,hats,3);
    p->setParam("p0_ChokeRule",3);p->setParam("p0_Choke",.5f);
    const auto soft=play(*p,hats,3);
    p->setParam("p0_ChokeRule",0);p->setParam("p0_Hat",1);
    const auto hat=play(*p,hats,3);
    require(energy(soft,1.5,.4)>.1*energy(open,1.5,.4),"SOFT leaves the open note ringing");
    require(energy(hat,1.5,.4)<.001*energy(open,1.5,.4),"HAT closed note cuts the open note");
    require(energy(hat,.5,.4)>.5*energy(open,.5,.4),"HAT open note rings until then");
    require(p->engine.cutReason.load()==6,"closed hat reports SHORT HIT");
 }
 {
    auto p=fresh();p->setParam("p0_Life",0);p->setParam("p0_Hat",1);p->setParam("p0_Turn",1);
    const auto x=play(*p,{{3.5,60,110},{7.5,60,110}},9);
    require(energy(x,3.8,.15)>10*energy(x,7.8,.15),"TURN closes the last off-beat of bar 2 only");
    const auto y=play(*p,{{3.5,60,40},{7.5,60,40}},9);
    require(energy(y,7.8,.15)>10*energy(y,3.8,.15),"TURN opens a closed hat");
    const auto still=play(*p,{{7.5,60,110}},9,256,0,false);
    require(energy(still,7.8,.15)>.001,"TURN waits for a running host");
 }
 {
    auto p=fresh();p->setParam("p0_Life",0);
    const std::vector<Note> roll{{0,60,100},{.125,60,1}},wide{{0,60,100},{.5,60,1}},chord{{0,60,100},{0,67,100}};
    const auto a=play(*p,roll,1),c=play(*p,wide,1),d=play(*p,chord,1);
    p->setParam("p0_Tight",1);
    const auto b=play(*p,roll,1),e=play(*p,wide,1),f=play(*p,chord,1);
    require(energy(b,.4,.3)<.1*energy(a,.4,.3),"TIGHT shortens a roll");
    require(difference(c,e)==0,"TIGHT leaves eighth notes alone");
    require(difference(d,f)==0,"TIGHT leaves chords alone");
 }
 {
    auto p=fresh();p->setParam("p0_Life",0);p->setParam("p0_slices",4);p->setParam("p0_Kind",1);p->setParam("p0_Gate",2);p->setParam("p0_Hat",1);p->setParam("p0_HatGroup",3);
    p->prepareToPlay(48000,256);juce::AudioBuffer<float> audio(2,256);
    auto hit=[&](int key){juce::MidiBuffer m;m.addEvent(juce::MidiMessage::noteOn(1,key,juce::uint8(100)),0);p->processBlock(audio,m);};
    hit(38);hit(36);
    auto fading=[&](int slice){for(auto& v:p->engine.voices)if(v.active&&v.slice==slice)return v.contour.releaseLeft>=0;return true;};
    require(!fading(2)&&!fading(0),"slices outside the group stay");
    hit(37);
    require(fading(0)&&!fading(1)&&!fading(2),"grouped slices cut each other only");
 }
 {
    auto p=fresh();p->setParam("p0_Life",.7f);p->setParam("p0_LifeMode",1);p->setParam("p0_Hat",1);p->setParam("p0_Turn",2);p->setParam("p0_HatGroup",4097);p->setParam("p0_dna",1);
    juce::MemoryBlock saved;p->getStateInformation(saved);
    auto q=std::make_unique<MachineDNAProcessor>();q->setStateInformation(saved.getData(),int(saved.getSize()));
    auto value=[&](const char* id){return q->parameters.getRawParameterValue(id)->load();};
    require(std::abs(value("p0_Life")-.7f)<.001f&&value("p0_LifeMode")==1&&value("p0_Hat")==1&&value("p0_Turn")==2&&value("p0_HatGroup")==4097,"state round trip");
    auto xml=juce::AudioProcessor::getXmlFromBinary(saved.getData(),int(saved.getSize()));
    for(int i=xml->getNumChildElements();--i>=0;)for(auto* key:{"p0_Life","p0_Hat","p0_Tight","p0_Turn","p0_HatGroup"})
       if(auto* child=xml->getChildElement(i))if(child->getStringAttribute("id")==key){xml->removeChildElement(child,true);break;}
    juce::MemoryBlock old;juce::AudioProcessor::copyXmlToBinary(*xml,old);
    q->setStateInformation(old.getData(),int(old.getSize()));
    require(value("p0_Life")==0&&value("p0_Hat")==0&&value("p0_Turn")==0&&value("p0_dna")==1,"1.5 sessions keep DNA and stay without LIFE");
 }
 std::cout<<"Sampler checks passed\n";return 0;
}catch(const std::exception& e){std::cerr<<"FAILED "<<e.what()<<"\n";return 1;}}
