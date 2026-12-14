#include "Plugin.h"
#include <iostream>
#include <stdexcept>
static void require(bool ok,const char*text){if(!ok)throw std::runtime_error(text);std::cout<<"PASS "<<text<<"\n";}
#include "Checks040.h"
int main(int argc,char**argv){juce::ScopedJuceInitialiser_GUI init;try{
 MachineDNAProcessor p;p.setPlayConfigDetails(0,2,48000,256);p.prepareToPlay(48000,256);juce::AudioBuffer<float>out(2,256);juce::MidiBuffer midi;midi.addEvent(juce::MidiMessage::noteOn(1,36,juce::uint8(110)),32);p.processBlock(out,midi);double energy=0;for(int i=0;i<256;++i){if(!std::isfinite(out.getSample(0,i)))throw std::runtime_error("audio NaN");energy+=std::abs(out.getSample(0,i));if(i<32&&out.getSample(0,i)!=0)throw std::runtime_error("MIDI sample offset");}require(energy>.01,"native MIDI creates audio at specified sample offset");
 const auto snap=p.snapshot();require(snap["pads"].size()==16,"16 native pads exposed");require(p.getParameters().size()==16*(MachineDNAProcessor::PN+16)+MachineDNAProcessor::GN,"stable host parameters for pads, steps and globals");
 for(int recipe=1;recipe<=10;++recipe){MachineDNAProcessor f;f.prepareToPlay(44100,256);f.setParam("p0_recipeA",float(recipe));f.setParam("p0_intensityA",.8f);f.setParam("p0_characterA",.37f);double sum=0;for(int block=0;block<15;++block){midi.clear();if(block==0)midi.addEvent(juce::MidiMessage::noteOn(1,36,juce::uint8(120)),0);f.processBlock(out,midi);for(int i=0;i<256;++i){auto x=out.getSample(0,i);if(!std::isfinite(x)||std::abs(x)>=1)throw std::runtime_error("invalid recipe audio");sum+=std::abs(x);}}require(sum>.01,"recipe produces finite native audio");}
 p.setParam("p0_depth",.73f);p.setParam("p0_memory",720);juce::MemoryBlock state;p.getStateInformation(state);MachineDNAProcessor restored;restored.setStateInformation(state.getData(),int(state.getSize()));require(std::abs(restored.pv[0][MachineDNAProcessor::Depth]->load()-.73f)<.002f&&restored.pv[0][MachineDNAProcessor::Memory]->load()==720,"parameter state round-trip");
 const auto wave=juce::File::getSpecialLocation(juce::File::tempDirectory).getChildFile("MachineDNA-check.wav");{juce::WavAudioFormat fmt;std::unique_ptr<juce::AudioFormatWriter>w(fmt.createWriterFor(wave.createOutputStream().release(),44100,1,16,{},0));require(bool(w),"sample test writer");juce::AudioBuffer<float>b(1,4410);for(int i=0;i<4410;++i)b.setSample(0,i,.3f*std::sin(float(i)*.07f));w->writeFromAudioSampleBuffer(b,0,4410);}
 require(p.loadSample(4,wave),"sample import");p.getStateInformation(state);restored.setStateInformation(state.getData(),int(state.getSize()));require(restored.engine.source[4].load()->data.size()==4410,"sample embedded in host state and restored");check040(wave,argc,argv);wave.deleteFile();
 p.setParam("play",1);double peak=0;uint64_t notesBefore=p.engine.triggers.load();for(int n=0;n<800;++n){midi.clear();p.processBlock(out,midi);for(int i=0;i<256;++i)peak=std::max(peak,double(std::abs(out.getSample(0,i))));}require(p.engine.triggers.load()>notesBefore+10&&peak>.01&&peak<1,"native sequencer runs without editor");
 MachineDNAProcessor instrument;
 instrument.prepareToPlay(48000,256);
 instrument.setParam("p0_slices",4);instrument.setParam("p0_warp",2);
 instrument.setParam("p0_base",.2f);instrument.setParam("p0_width",.35f);
 instrument.enqueue({4,0,2});
 for(int j=0;j<40;++j){
    instrument.setParam("p0_x",j/40.f);midi.clear();
    if(j==0)midi.addEvent(juce::MidiMessage::noteOn(1,73,juce::uint8(110)),0);
    instrument.processBlock(out,midi);
 }
 require(instrument.engine.voices[0].first>8000 && instrument.engine.voices[0].travel<7000,"slice offset and independent stretch");
 require(instrument.engine.filters[0].high&&!instrument.engine.filters[1].high,"filter isolated by pad");
 instrument.enqueue({5,0,0});instrument.processBlock(out,midi);
 instrument.getStateInformation(state);restored.setStateInformation(state.getData(),int(state.getSize()));
 restored.prepareToPlay(48000,256);midi.clear();
 midi.addEvent(juce::MidiMessage::noteOn(1,61,juce::uint8(90)),0);
 restored.processBlock(out,midi);
 auto& motion=restored.engine.motion[0];
 require(motion.active==2&&motion.tapes[1].length.load()>10&&motion.tapes[1].points[2]!=motion.tapes[1].points[8],"gesture restored and recalled via MIDI");
 midi.addEvent(juce::MidiMessage::noteOn(1,68,juce::uint8(100)),0);restored.processBlock(out,midi);
 require(!motion.active,"MIDI live override");
 {
 struct Timeline:juce::AudioPlayHead{
   double ppq=0;bool play=true;
   juce::Optional<PositionInfo> getPosition()const override{
     PositionInfo pos;pos.setPpqPosition(ppq);pos.setBpm(120.);pos.setIsPlaying(play);pos.setTimeSignature(TimeSignature{3,4});return pos;}
 } timeline;
 instrument.setPlayHead(&timeline);
 instrument.setParam("FillOn",1);instrument.setParam("Every",4);instrument.setParam("Span",2);
 instrument.setParam("p0_F0",-.4f);instrument.setParam("p0_F16",.55f);
 instrument.setParam("p0_OnC",1);instrument.setParam("p0_RecipeC",11);
 auto pump=[&](double pos){timeline.ppq=pos;midi.clear();instrument.processBlock(out,midi);};
 pump(10);require(instrument.fillValue.load()==0,"no Fill before last quarter of bar four");
 pump(11.625);require(std::abs(instrument.fillValue.load()-.5f)<.001f&&instrument.engine.cfg.pad[0].ctl.rate<.7f&&instrument.engine.cfg.pad[1].ctl.rate==1,"3/4 host Fill ramp, negative depth and pad isolation");
 require(instrument.engine.cfg.pad[0].slot[2].mix>.5f,"third slot receives modulation");
 pump(12);require(instrument.engine.cfg.pad[0].ctl.rate==1,"Fill returns to base on bar boundary");
 timeline.play=false;pump(11.625);require(!instrument.fillValue.load(),"Fill follows transport stop");
 instrument.getStateInformation(state);restored.setStateInformation(state.getData(),int(state.getSize()));
 require(std::abs(restored.pv[0][MachineDNAProcessor::F0]->load()+.4f)<.001f&&restored.gv[MachineDNAProcessor::FillOn]->load()==1,"Fill routes restored");
 instrument.setPlayHead(nullptr);
 }
 std::cout<<"Native processor checks passed\n";return 0;
 }catch(const std::exception&e){std::cerr<<"FAIL "<<e.what()<<"\n";return 1;}}
