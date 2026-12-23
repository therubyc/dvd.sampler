#include "Plugin.h"
#include <iostream>
#include <stdexcept>
static void require(bool ok,const char*text){if(!ok)throw std::runtime_error(text);std::cout<<"PASS "<<text<<"\n";}
#include "Checks040.h"
#include "SessionChecks.h"
int main(int argc,char**argv){juce::ScopedJuceInitialiser_GUI init;try{
 if(argc==3&&juce::String(argv[1])=="--chords"){chordDemo(juce::File(juce::String::fromUTF8(argv[2])));return 0;}
 md::Mapping lane;lane.nodes[1]=1;lane.arc[0]=1;
 require(lane.at(0)==0&&lane.at(1./16)==1&&lane.at(.5/16)<.2f&&lane.at(1.5/16)==.5f,"curve segment endpoints and isolated bend");
 lane.arc[0]=-1;require(lane.at(.5/16)>.8f,"negative curvature");
 lane.steps=true;require(lane.at(.5/16)==0,"step hold ignores bend");
 {
   auto synth=std::make_unique<md::Engine>();
   synth->prepare(44100);auto sample=md::generate(0);synth->source[0].store(&sample);auto& pad=synth->cfg.pad[0];
   pad.hi=.01f;pad.ping=true;pad.tone.gate=1;pad.dna=false;
   synth->noteOn(0,100);bool flipped=false,returned=false;
   for(int i=0;i<1200;i++){
      if(!std::isfinite(synth->render(i)))throw std::runtime_error("nonfinite ping");
      if(synth->voices[0].backward)flipped=true;else if(flipped)returned=true;
   }
   require(flipped&&returned&&synth->voices[0].active,"ping pong crosses both ends");
   synth->prepare(44100);pad.ping=false;pad.ctl.reverse=true;pad.grainOn=true;
   synth->noteOn(0,110);float energy=0;
   for(int i=0;i<400;i++)energy+=std::abs(synth->render(i));
   require(std::isfinite(energy)&&energy>0,"reverse grain renders audio");
   synth->panic();
 }
 sessionChecks();
 auto pOwner=std::make_unique<MachineDNAProcessor>();auto& p=*pOwner;
 if(argc==3&&juce::String(argv[1])=="--split-state"){
   p.setParam("splitOut",1);
   juce::MemoryBlock preset;p.getStateInformation(preset);
   auto file=juce::File(juce::String::fromUTF8(argv[2]));
   require(file.replaceWithData(preset.getData(),preset.getSize()),"write clean split state");
   auto checkOwner=std::make_unique<MachineDNAProcessor>();auto& check=*checkOwner;check.setStateInformation(preset.getData(),int(preset.getSize()));
   require(check.gv[check.SplitOut]->load()==1,"split state recalls");
   return 0;
 }
 p.setPlayConfigDetails(0,2,48000,256);p.prepareToPlay(48000,256);juce::AudioBuffer<float>out(2,256);juce::MidiBuffer midi;midi.addEvent(juce::MidiMessage::noteOn(1,36,juce::uint8(110)),32);p.processBlock(out,midi);double energy=0;for(int i=0;i<256;++i){if(!std::isfinite(out.getSample(0,i)))throw std::runtime_error("audio NaN");energy+=std::abs(out.getSample(0,i));if(i<32&&out.getSample(0,i)!=0)throw std::runtime_error("MIDI sample offset");}require(energy>.01,"native MIDI creates audio at specified sample offset");
 const auto snap=p.snapshot();require(snap["pads"].size()==16,"16 native pads exposed");require(p.getParameters().size()==16*(MachineDNAProcessor::ArcA0+16)+MachineDNAProcessor::GN,"stable host parameters for pads, steps and globals");
 for(int recipe=1;recipe<=28;++recipe){auto fOwner=std::make_unique<MachineDNAProcessor>();auto& f=*fOwner;f.prepareToPlay(44100,256);f.setParam("p0_recipeA",float(recipe));f.setParam("p0_intensityA",.8f);f.setParam("p0_characterA",.37f);double sum=0;for(int block=0;block<15;++block){midi.clear();if(block==0)midi.addEvent(juce::MidiMessage::noteOn(1,36,juce::uint8(120)),0);f.processBlock(out,midi);for(int i=0;i<256;++i){auto x=out.getSample(0,i);if(!std::isfinite(x)||std::abs(x)>=1)throw std::runtime_error("invalid recipe audio");sum+=std::abs(x);}}require(sum>.01,"recipe produces finite native audio");}
 p.setParam("p0_depth",.73f);p.setParam("p0_memory",720);juce::MemoryBlock state;p.getStateInformation(state);auto restoredOwner=std::make_unique<MachineDNAProcessor>();auto& restored=*restoredOwner;restored.setStateInformation(state.getData(),int(state.getSize()));require(std::abs(restored.pv[0][MachineDNAProcessor::Depth]->load()-.73f)<.002f&&restored.pv[0][MachineDNAProcessor::Memory]->load()==720,"parameter state round-trip");
 const auto wave=juce::File::getSpecialLocation(juce::File::tempDirectory).getChildFile("MachineDNA-check.wav");{juce::WavAudioFormat fmt;std::unique_ptr<juce::AudioFormatWriter>w(fmt.createWriterFor(wave.createOutputStream().release(),44100,1,16,{},0));require(bool(w),"sample test writer");juce::AudioBuffer<float>b(1,4410);for(int i=0;i<4410;++i)b.setSample(0,i,.3f*std::sin(float(i)*.07f));w->writeFromAudioSampleBuffer(b,0,4410);}
 require(p.loadSample(4,wave),"sample import");p.getStateInformation(state);restored.setStateInformation(state.getData(),int(state.getSize()));require(restored.engine.source[4].load()->data.size()==4410,"sample embedded in host state and restored");check040(wave,argc,argv);
 {
    PrintBuffer take;
    take.arm(44100,2);
    for(int k=0;k<100;++k)take.push(1);
    require(take.state==PrintBuffer::Armed&&take.pos==0,"sync waits for host even with audio");
    double step=123./(60*4*44100);
    for(int i=0;i<180000;++i)take.push(0,true,std::fmod(i*step,1.),step);
    require(take.state==PrintBuffer::Ready&&take.samples==std::lround(2/step),"two silent bars at 123 BPM, 44.1 kHz, host loop wrap");
    take.arm(48000,4);take.push(1,true,0,1./144000);
    require(take.issue==2&&take.state==PrintBuffer::Empty,"reject oversize sync length");
 }
 {
    auto root=wave.getParentDirectory().getNonexistentChildFile("dvd-draw","",false);
    auto sub=root.getChildFile("Loops");require(sub.createDirectory().wasOk(),"draw test directory");
    auto a=root.getChildFile("One.wav"),b=sub.getChildFile("Two.wav");
    require(wave.copyFileTo(a)&&wave.copyFileTo(b),"draw fixtures");
    auto other=p.engine.source[1].load();
    require(p.fillFolder(root,true,1,true,2)==1&&p.engine.source[2].load()->saved.size()>0&&p.engine.source[1].load()==other,"random sample targets selected pad");
    require(p.fillFolder(root,true,1,true)==1,"one sample drawn");
    auto first=p.lastDraw;
    require(p.fillFolder(root,true,1,true)==1&&p.lastDraw!=first&&p.engine.source[1].load()==other&&p.pv[0][MachineDNAProcessor::Depth]->load()>.72f,"random draw includes nested loops, avoids repeat and preserves controls");
    a.deleteFile();b.deleteFile();sub.deleteFile();root.deleteFile();
 }
 wave.deleteFile();
 p.setParam("play",1);double peak=0;uint64_t notesBefore=p.engine.triggers.load();for(int n=0;n<800;++n){midi.clear();p.processBlock(out,midi);for(int i=0;i<256;++i)peak=std::max(peak,double(std::abs(out.getSample(0,i))));}require(p.engine.triggers.load()>notesBefore+10&&peak>.01&&peak<1,"native sequencer runs without editor");
 auto instrumentOwner=std::make_unique<MachineDNAProcessor>();auto& instrument=*instrumentOwner;
 instrument.prepareToPlay(48000,256);
 instrument.setParam("p0_slices",4);instrument.setParam("p0_warp",2);
 instrument.setParam("p0_base",.2f);instrument.setParam("p0_width",.35f);
 instrument.enqueue({4,0,2|(1<<4)});
 for(int j=0;j<40;++j){
    instrument.setParam("p0_rate",.5f+j*.02f);instrument.setParam("p0_x",j/40.f);midi.clear();
    if(j==0)midi.addEvent(juce::MidiMessage::noteOn(1,73,juce::uint8(110)),0);
    instrument.processBlock(out,midi);
 }
 require(instrument.engine.voices[0].first>8000 && instrument.engine.voices[0].travel<7000,"slice offset and independent stretch");
 require(instrument.engine.filters[0].high&&!instrument.engine.filters[1].high,"filter isolated by pad");
 instrument.enqueue({5,0,0});instrument.processBlock(out,midi);
 require(instrument.engine.motion[0].active==0&&!instrument.engine.motion[0].record,"release stores the tape without autoplay");
 for(int k=0;k<30;k++){midi.clear();instrument.processBlock(out,midi);}
 require(std::abs(instrument.engine.motion[0].x-.975f)<.002f,"gesture stays at release position");
 instrument.getStateInformation(state);restored.setStateInformation(state.getData(),int(state.getSize()));
 restored.prepareToPlay(48000,256);midi.clear();
 midi.addEvent(juce::MidiMessage::noteOn(1,61,juce::uint8(90)),0);
 restored.processBlock(out,midi);
 auto& motion=restored.engine.motion[0];
 require(motion.tapes[1].mask.load()==1&&restored.engine.cfg.pad[0].ctl.rate<.9f,"dial automation preserved and replayed via MIDI");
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
 instrument.setParam("p0_rate",1);instrument.setParam("FillOn",1);instrument.setParam("Every",4);instrument.setParam("Span",2);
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
 // Position the barline inside a block. Silence before the first note is intentional.
 timeline.play=true;
 instrument.enqueue({9,1,0});
 int start=117;
 std::vector<float> rendered;
 for(int k=0;k<284;++k){
    timeline.ppq=3.+(k*256.-start)/24000.;
    midi.clear();
    if(k==3)midi.addEvent(juce::MidiMessage::noteOn(1,36,juce::uint8(123)),23);
    instrument.processBlock(out,midi);
    rendered.insert(rendered.end(),out.getReadPointer(0),out.getReadPointer(0)+256);
 }
 require(instrument.print.state==PrintBuffer::Ready&&instrument.print.samples==72000,"3/4 at 120 BPM captures exactly 72000 frames");
 require(std::equal(instrument.print.audio.begin(),instrument.print.audio.begin()+72000,rendered.begin()+start)
         &&out.getNumSamples()==256&&instrument.getLatencySamples()==0,"post-master sample match from barline at offset 117, no extra delay");
 instrument.setPlayHead(nullptr);
 }
 {
    midi.clear();instrument.enqueue({9,0,0});instrument.processBlock(out,midi);
    midi.addEvent(juce::MidiMessage::noteOn(1,36,juce::uint8(103)),4);
    for(int k=0;k<34;k++){instrument.processBlock(out,midi);midi.clear();}
    instrument.enqueue({10,0,0});instrument.processBlock(out,midi);
    juce::MemoryBlock wav;require(instrument.print.wav(wav)&&wav.getSize()>1024&&std::memcmp(wav.getData(),"RIFF",4)==0,"post mix print encodes WAV");
    instrument.printAction("load",3);
    require(instrument.engine.source[3].load()->printed,"print loads onto chosen pad");
    auto drag=instrument.makeDragFile();require(drag.getSize()==int64_t(wav.getSize()),"external drag file");drag.deleteFile();
    auto& mo=instrument.engine.motion[0];
    for(int i=0;i<4;i++){mo.corners[i].value[0].store(i*.5f+.5f);mo.corners[i].valid.store(true);}
    mo.blend.store(true);mo.x=mo.y=.5f;require(std::abs(mo.map(0,1)-1.25f)<.001f,"four corner interpolation");
    instrument.getStateInformation(state);restored.setStateInformation(state.getData(),int(state.getSize()));
    require(restored.engine.source[3].load()->printed && restored.engine.source[3].load()->rate==48000 && restored.engine.source[3].load()->data.size()==size_t(instrument.print.samples.load()),"printed one-shot restores all host-rate frames");
    require(restored.engine.motion[0].blend.load()&&restored.engine.motion[0].corners[3].value[0].load()==2.f,"snapshot persistence");
    mo.blend.store(false);instrument.setParam("p0_Mx0",.5f);instrument.setParam("p0_My4",-.5f);
    instrument.setParam("p0_x",1);instrument.setParam("p0_y",1);midi.clear();
    for(int k=0;k<20;k++)instrument.processBlock(out,midi);
    require(instrument.engine.cfg.pad[0].ctl.rate>1.8f&&instrument.engine.cfg.pad[0].ctl.width<.01f,"signed XY assignments");
 }
 {
    auto ptr=std::make_unique<MachineDNAProcessor>();auto& test=*ptr;
    auto legacy=test.parameters.copyState();
    for(auto key:{"machineOn","masterDrive","masterGain"})legacy.removeChild(legacy.getChildWithProperty("id",key),nullptr);
    juce::MemoryBlock old;juce::AudioProcessor::copyXmlToBinary(*legacy.createXml(),old);
    test.setStateInformation(old.getData(),int(old.getSize()));
    require(test.gv[test.MasterGain]->load()==0&&test.gv[test.MasterDrive]->load()==0&&test.gv[test.MachineOn]->load()==0,"legacy master levels");
    test.prepareToPlay(48000,256);midi.clear();test.processBlock(out,midi);
    auto audition=juce::JSON::parse(R"({"type":"mutate","action":"listen","pad":0,"velocity":112,"patch":{"rate":1.5,"recipeA":16}})");
    test.command(audition);test.processBlock(out,midi);
    require(test.engine.cfg.pad[0].ctl.rate==1.5f&&test.pv[0][test.Rate]->load()==1&&test.engine.cfg.pad[1].ctl.rate==1,"preview isolates original and neighbours");
    audition.getDynamicObject()->setProperty("action","keep");test.command(audition);test.processBlock(out,midi);
    require(test.pv[0][test.Rate]->load()==1.5f&&test.auditionPad<0,"keep commits variation");
    test.banks[0]="stored";test.getStateInformation(state);restored.setStateInformation(state.getData(),int(state.getSize()));
    require(restored.banks[0]=="stored","bank persistence");
    test.setParam("machineOn",1);test.setParam("masterGain",18);test.setParam("masterDrive",18);
    float loud=0;
    for(int k=0;k<200;++k){
       midi.clear();if(k%12==0)for(int j=0;j<16;++j)midi.addEvent(juce::MidiMessage::noteOn(1,36+j,juce::uint8(127)),0);
       test.processBlock(out,midi);for(int j=0;j<256;j++){float x=out.getSample(0,j);if(!std::isfinite(x))throw std::runtime_error("invalid master");loud=std::max(loud,std::abs(x));}
    }
    require(test.temperature.load()>0&&test.stress.load()>0&&loud>.8f&&loud<.971f,"16 voices max drive, thermal response and peak ceiling");
    md::MachineControls settings{true,1,1,1,1,1,1,1};md::Circuit circuit;circuit.reset(48000);
    md::Hit first,second,after; circuit.strike(settings,0,0,1,4287,first);circuit.strike(settings,0,.03,1,4287,second);circuit.strike(settings,0,10,1,4287,after);
    require(second.gain<first.gain&&std::abs(after.gain-first.gain)<.001f&&first.cents!=0,"fatigue, recovery and tolerance");
 }
 {
    md::Timbre tone;
    tone.attack=2;tone.decay=20;tone.sustain=.4f;tone.gate=2;tone.release=12;
    md::Contour adsr;adsr.start(tone,48000,.5,false,true,.7f,1);
    float crest=0;
    for(int i=0;i<2400;i++)crest=std::max(crest,adsr.advance(i,200));
    require(crest>.99f&&std::abs(adsr.amp-.4f)<.001f,"ADSR attack, decay and held sustain");
    adsr.off(576);for(int i=0;i<576;i++)adsr.advance(i+2400,200);
    require(!adsr.releaseLeft&&adsr.amp<.002f,"ADSR note release");
    auto voiceOwner=std::make_unique<MachineDNAProcessor>();auto& voice=*voiceOwner;voice.prepareToPlay(48000,256);
    voice.setParam("p0_Gate",2);voice.setParam("p0_Release",10);
    midi.clear();midi.addEvent(juce::MidiMessage::noteOn(2,36,juce::uint8(99)),0);
    midi.addEvent(juce::MidiMessage::noteOff(1,36),40);voice.processBlock(out,midi);
    require(voice.engine.voices[0].contour.releaseLeft<0,"ADSR ignores other MIDI channels");
    midi.addEvent(juce::MidiMessage::noteOff(2,36),120);voice.processBlock(out,midi);
    require(voice.engine.voices[0].contour.releaseLeft==344,"ADSR actual note off offset");
    voice.prepareToPlay(48000,256);voice.setParam("p0_Choke",1);voice.setParam("p0_Short",10);voice.setParam("p0_Edge",5);
    midi.addEvent(juce::MidiMessage::noteOn(1,36,juce::uint8(110)),0);
    for(int b=0;b<4;b++)voice.processBlock(out,midi);
    require(!voice.engine.voices[0].active&&out.getMagnitude(0,256)<.001f,"isolated choke without other trigger");
    md::Controls controls;controls.q=1;tone.drive=1;
    for(int rate:{44100,48000,96000})for(int mode=1;mode<=5;mode++){
       md::ColourVoice path;tone.mode=mode;path.start(tone,rate);
       for(int n=0;n<24000;++n){
          tone.cut=((n/220)%2)?20:20000;
          float y=path.filter(3.f*std::sin(.23f*n),tone,controls,rate,.5f);
          if(!std::isfinite(y)||!std::isfinite(path.bp)||std::abs(y)>2)throw std::runtime_error("SVF stress");
       }
    }
    {
      md::ColourVoice path;tone.routing=0;tone.mode=1;path.start(tone,48000);
      require(path.filter(.51f,tone,controls,48000,.5f)==.51f,"VCF routing zero passes dry signal");
      voice.setParam("p0_FAtk",12);voice.setParam("p0_FSus",.3f);voice.setParam("p0_FRel",200);
      voice.getStateInformation(state);restored.setStateInformation(state.getData(),int(state.getSize()));
      require(std::abs(restored.pv[0][restored.FSus]->load()-.3f)<.001f&&restored.pv[0][restored.FRel]->load()==200,"filter ADSR saved with voice");
    }
    require(true,"SVF sweep extremes and hat filters, 44.1/48/96 kHz");
    std::array<double,9> sig{};
    for(int j=0;j<9;++j){
       tone.style=j;tone.wear=.6f;md::ColourVoice path;path.start(tone,48000);
       for(int i=0;i<4800;i++){
          float x=path.convert(std::sin(i*.1f)*.3f,tone,48000,i);
          sig[j]+=x*x;
       }
       for(int n=0;n<j;n++)if(std::abs(sig[n]-sig[j])<.001)throw std::runtime_error("duplicate style");
    }
    require(true,"nine different converter styles");
    md::Sample sample;sample.data.resize(48000,.00001f);
    md::Playing test;test.sample=&sample;test.end=48000;
    for(int fx=1;fx<=28;fx++){
      test.slot[0]={fx,.93f,1};
      for(int i=1;i<47000;i+=101){
         float x=voice.engine.read(test,2,i);
         if(!std::isfinite(x)||std::abs(x)>.00025f)throw std::runtime_error("quiet FX tail amplified");
      }
    }
    require(true,"all 28 FX quiet-tail bounds at -100 dBFS");
    voice.prepareToPlay(48000,256);voice.setParam("p0_Choke",0);voice.setParam("p0_recipeA",6);
    midi.addEvent(juce::MidiMessage::noteOn(1,36,juce::uint8(110)),0);voice.processBlock(out,midi);
    voice.setParam("p0_characterA",1);voice.processBlock(out,midi);
    require(voice.engine.voices[0].fade>0,"crossfade active on Character edit");
    voice.processBlock(out,midi);require(!voice.engine.voices[0].fade,"crossfade settles");
 }
 std::cout<<"Native processor checks passed\n";return 0;
 }catch(const std::exception&e){std::cerr<<"FAIL "<<e.what()<<"\n";return 1;}}
