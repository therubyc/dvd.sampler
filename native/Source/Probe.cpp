#include <juce_audio_utils/juce_audio_utils.h>
#include <iostream>
int main(int argc,char**argv){juce::ScopedJuceInitialiser_GUI gui;try{if(argc<2)throw std::runtime_error("Pass the VST3 bundle path");juce::AudioPluginFormatManager fm;fm.addFormat(std::make_unique<juce::VST3PluginFormat>());juce::OwnedArray<juce::PluginDescription>types;for(auto*f:fm.getFormats())f->findAllTypesForFile(types,juce::String::fromUTF8(argv[1]));if(types.isEmpty())throw std::runtime_error("No VST3 class found");juce::String error;auto p=fm.createPluginInstance(*types[0],48000,256,error);if(!p)throw std::runtime_error(error.toStdString());std::cout<<"Loaded VST3: "<<types[0]->name<<" instrument="<<types[0]->isInstrument<<"\n";if(!types[0]->isInstrument)throw std::runtime_error("Not an instrument");p->setPlayConfigDetails(0,2,48000,256);p->prepareToPlay(48000,256);juce::AudioBuffer<float>b(2,256);juce::MidiBuffer midi;
 if(argc>=3&&juce::String(argv[2])=="--rules"){
    auto set=[&](juce::String label,float value){
       for(auto* a:p->getParameters())if(a->getName(80)==label){a->setValueNotifyingHost(value);return;}
       throw std::runtime_error("missing "+label.toStdString());
    };
    set("machineOn",0);set("Pad 1 dna",0);set("Pad 1 Release",0);set("Pad 1 Short",.01f);
    set("Pad 1 Edge",.02f);set("Pad 1 Choke",.5f);
    auto tail=[&](int rule,int vel,int next,int gate){
        set("Choke rule",rule*.25f);set("Pad 1 Gate",gate*.5f);
        double energy=0;
        for(int k=0;k<170;++k){
           b.clear();midi.clear();
           if(!k)midi.addEvent(juce::MidiMessage::noteOn(1,60,juce::uint8(vel)),0);
           if(k==4){
             if(next)midi.addEvent(juce::MidiMessage::noteOn(1,next,juce::uint8(1)),0);
             else midi.addEvent(juce::MidiMessage::noteOff(1,60),0);
           }
           p->processBlock(b,midi);if(k>=8&&k<18)energy+=b.getRMSLevel(0,0,256);
        }
        std::cout<<"rule="<<rule<<" velocity="<<vel<<" next="<<next<<" gate="<<gate<<" tail="<<energy<<std::endl;
        return energy;
    };
    double ref=tail(0,105,0,1);
    if(!(ref>.001&&tail(0,105,0,2)<ref*.01&&tail(1,105,60,1)<ref*.08&&tail(1,105,62,1)>ref*.7
         &&tail(2,105,62,1)<ref*.08&&tail(3,64,0,1)<ref*.01&&tail(3,65,0,1)>ref*.25&&tail(4,105,0,1)<ref*.01))
         throw std::runtime_error("gate or choke mismatch");
    std::cout<<"PASS trigger rules"<<std::endl;p->releaseResources();return 0;
 }
 if(argc>=3&&juce::String(argv[2])=="--dna"){
    auto param=[&](juce::String label){
       for(auto* a:p->getParameters())if(a->getName(80)==label)return a;
       throw std::runtime_error("missing "+label.toStdString());
    };
    auto* dna=param("Pad 1 dna");
    std::cout<<"factory dna="<<dna->getValue()<<" depth="<<param("Pad 1 depth")->getValue()<<" analog="<<param("analog")->getValue()<<std::endl;
    if(dna->getValue()<.5f)throw std::runtime_error("DNA initially disabled");
    param("machineOn")->setValueNotifyingHost(0);
    auto render=[&](bool enabled){
       dna->setValueNotifyingHost(enabled?1.f:0.f);
       std::vector<float> prev;
       double error=0,energy=0;
       for(int n=0;n<20;++n){
          std::vector<float> hit;
          for(int k=0;k<120;++k){
             b.clear();midi.clear();
             if(k==0)midi.addEvent(juce::MidiMessage::noteOn(1,60,juce::uint8(105)),0);
             if(k==36)midi.addEvent(juce::MidiMessage::noteOff(1,60),0);
             p->processBlock(b,midi);
             if(k<36)hit.insert(hit.end(),b.getReadPointer(0),b.getReadPointer(0)+256);
          }
          if(n>=4)for(size_t i=0;i<hit.size();i++){double d=hit[i]-prev[i];error+=d*d;energy+=hit[i]*hit[i];}
          prev=std::move(hit);
       }
       if(!(energy>.001&&std::isfinite(error)))throw std::runtime_error("bad audio");
       double ratio=std::sqrt(error/energy);
       std::cout<<"DNA "<<enabled<<" relative waveform difference RMS="<<ratio<<std::endl;
       return ratio;
    };
    auto off=render(false),on=render(true);
    if(on<=off+.001)throw std::runtime_error("no additional hit variation");
    p->releaseResources();return 0;
 }
 if(argc>=3&&juce::String(argv[2])=="--split"){
    p->releaseResources();
    if(p->getBusCount(false)!=16||!p->enableAllBuses()||p->getTotalNumOutputChannels()!=32)
        throw std::runtime_error("expected 16 stereo buses");
    juce::AudioProcessorParameter* split=nullptr;
    for(auto* a:p->getParameters())if(a->getName(80)=="splitOut")split=a;
    if(!split)throw std::runtime_error("missing split parameter");
    split->setValueNotifyingHost(1);
    p->prepareToPlay(48000,256);
    b.setSize(32,256);
    for(int pad=0;pad<16;pad++){
       midi.clear();midi.addEvent(juce::MidiMessage::allSoundOff(1),0);
       for(int i=0;i<4;i++){b.clear();p->processBlock(b,midi);midi.clear();}
       midi.addEvent(juce::MidiMessage::noteOn(1,36+pad,juce::uint8(115)),24);
       b.clear();p->processBlock(b,midi);
       for(int ch=0;ch<32;++ch){
          float peak=b.getMagnitude(ch,0,256);
          if((ch/2==pad?peak<.00001f:peak!=0)||!std::isfinite(peak)||b.getMagnitude(ch,0,24)>0)
             throw std::runtime_error("routing mismatch pad "+std::to_string(pad+1)+" channel "+std::to_string(ch+1)+" peak "+std::to_string(peak));
       }
       std::cout<<"PASS MIDI "<<36+pad<<" -> "<<p->getBus(false,pad)->getName()<<" only"<<std::endl;
    }
    split->setValueNotifyingHost(0);midi.clear();b.clear();p->processBlock(b,midi);
    if(b.getMagnitude(0,0,256)==0)throw std::runtime_error("mix silent");
    for(int ch=2;ch<32;++ch)if(b.getMagnitude(ch,0,256)>0)throw std::runtime_error("duplicate mix");
    p->releaseResources();
    auto layout=p->getBusesLayout();
    for(int j=1;j<15;++j)layout.outputBuses.set(j,juce::AudioChannelSet::disabled());
    if(!p->setBusesLayout(layout))throw std::runtime_error("sparse layout");
    p->prepareToPlay(48000,256);split->setValueNotifyingHost(1);b.setSize(4,256);
    midi.clear();midi.addEvent(juce::MidiMessage::noteOn(1,51,juce::uint8(111)),0);b.clear();p->processBlock(b,midi);
    if(b.getMagnitude(2,0,256)==0||b.getMagnitude(0,0,256)!=0)throw std::runtime_error("sparse output 16");
    std::cout<<"PASS stereo mix, sparse pad 16 and no duplicate audio"<<std::endl;
    p->releaseResources();return 0;
 }
 if(argc>=4&&juce::String(argv[2])=="--beat"){
    if(argc>4){
        int style=std::atoi(argv[4]);
        for(auto* param:p->getParameters()){
            auto name=param->getName(80);
            if(name.endsWith(" Style"))param->setValueNotifyingHost(style/8.f);
            if(name.endsWith(" Condition"))param->setValueNotifyingHost(.48f);
            if(name.endsWith(" Choke")&&name.startsWith("Pad 3 "))param->setValueNotifyingHost(.37f);
        }
    }
    constexpr int frames=192000;
    juce::AudioBuffer<float> song(1,frames);
    for(int start=0;start<frames;start+=256){
       midi.clear();
       for(int n=0;n<32;n++){
          const int offset=n*6000-start;
          if(offset<0||offset>=256)continue;
          auto hit=[&](int note,int vel){midi.addEvent(juce::MidiMessage::noteOn(1,note,juce::uint8(vel)),offset);};
          int step=n%16;
          if(step==0||step==6||step==8||step==11)hit(36,step==0?120:105);
          if(step==4||step==12)hit(37,111);
          if(step==14)hit(39,92);else if(step%2==0||n>25)hit(38,n%4==0?70:98);
          if(step==3||step==10||n==31)hit(42,82);
       }
       b.clear();p->processBlock(b,midi);song.copyFrom(0,start,b,0,0,256);
    }
    const juce::File target(juce::String::fromUTF8(argv[3]));
    auto stream=target.createOutputStream();if(!stream||!stream->openedOk())throw std::runtime_error("open wav");
    stream->setPosition(0);stream->truncate();
    juce::WavAudioFormat fmt;std::unique_ptr<juce::AudioFormatWriter> writer(fmt.createWriterFor(stream.release(),48000,1,24,{},0));
    if(!writer||!writer->writeFromAudioSampleBuffer(song,0,frames))throw std::runtime_error("write wav");
    std::cout<<"Beat peak dBFS "<<juce::Decibels::gainToDecibels(song.getMagnitude(0,frames))<<" RMS dBFS "<<juce::Decibels::gainToDecibels(song.getRMSLevel(0,0,frames))<<"\n";
    p->releaseResources();return 0;
 }
 double energy=0,peak=0;for(int block=0;block<40;++block){midi.clear();if(block==0)midi.addEvent(juce::MidiMessage::noteOn(1,36,juce::uint8(120)),35);p->processBlock(b,midi);for(int i=0;i<256;++i){auto x=b.getSample(0,i);if(!std::isfinite(x))throw std::runtime_error("Nonfinite VST3 output");if(block==0&&i<35&&x!=0)throw std::runtime_error("MIDI offset mismatch");energy+=std::abs(x);peak=std::max(peak,double(std::abs(x)));}}if(energy<.01||peak>=1)throw std::runtime_error("Invalid VST3 render");std::cout<<"PASS actual binary MIDI render: energy="<<energy<<" peak="<<peak<<"\n";
 if(p->getLatencySamples()!=0)throw std::runtime_error("Reported VST3 latency");
 std::cout<<"PASS zero reported latency, MIDI offset 35"<<std::endl;
 if(p->getName().containsIgnoreCase("sampler")){
    // Measure positive-going crossings in the pitched tail of the factory kick.
    auto measure=[&](int note){
        p->prepareToPlay(48000,256);
        // Returning to the same host rate does not force a VST3 reset.
        // Drain sustained voices and filter tails before measuring each octave.
        midi.clear();midi.addEvent(juce::MidiMessage::allSoundOff(1),0);
        for(int i=0;i<32;++i){p->processBlock(b,midi);midi.clear();}
        midi.clear();midi.addEvent(juce::MidiMessage::noteOn(1,note,juce::uint8(120)),0);
        int n=0;float last=0;
        for(int k=0;k<66;k++){
            p->processBlock(b,midi);midi.clear();
            for(int j=0;j<256;j++){
               float value=b.getSample(0,j);
               if(k>=25&&last<0&&value>=0)++n;
               last=value;
            }
        }
        return n;
    };
    int down=measure(48),root=measure(60),up=measure(72);
    std::cout<<"C2 C3 C4 tail crossings: "<<down<<" "<<root<<" "<<up<<std::endl;
    if(down<4||down>7||root<9||root>12||up<19||up>23)throw std::runtime_error("chromatic pitch");
 }
 auto params=p->getParameters();juce::AudioProcessorParameter*depth=nullptr;for(auto*parameter:params)if(parameter->getName(80)=="Pad 1 depth")depth=parameter;if(!depth)throw std::runtime_error("Depth parameter missing");if(params.size()<40)throw std::runtime_error("Missing VST3 parameters");depth->setValueNotifyingHost(.71f);juce::MemoryBlock state;p->getStateInformation(state);depth->setValueNotifyingHost(.1f);p->setStateInformation(state.getData(),int(state.getSize()));if(std::abs(depth->getValue()-.71f)>.005f)throw std::runtime_error("VST3 state restore mismatch");std::cout<<"PASS actual VST3 state roundtrip, "<<params.size()<<" parameters\n";
 if(argc>2&&juce::String(argv[2])=="--ui"){
 struct Window:juce::DocumentWindow{Window():DocumentWindow("Machine DNA VST3 UI Check",juce::Colours::lightgrey,allButtons){}void closeButtonPressed()override{juce::MessageManager::getInstance()->stopDispatchLoop();}};
 struct Pump:juce::Timer{juce::AudioProcessor&processor;juce::AudioBuffer<float>buffer{2,256};Pump(juce::AudioProcessor&p):processor(p){startTimerHz(30);}void timerCallback()override{juce::MidiBuffer midi;processor.processBlock(buffer,midi);}};
 {Window window;window.setUsingNativeTitleBar(true);auto*editor=p->createEditorIfNeeded();if(!editor)throw std::runtime_error("No plugin editor");window.setContentOwned(editor,true);window.centreWithSize(editor->getWidth(),editor->getHeight());window.setTopLeftPosition(-15000,0);window.setVisible(true);Pump pump(*p);juce::Timer::callAfterDelay(21000,[]{juce::MessageManager::getInstance()->stopDispatchLoop();});juce::MessageManager::getInstance()->runDispatchLoop();}
 if(std::abs(depth->getValue()-.73f)>.005f)throw std::runtime_error("UI did not update actual VST3 depth parameter");std::cout<<"PASS actual VST3 editor -> host parameter roundtrip\n";
 }
 if(argc>2&&juce::String(argv[2])=="--show"){
    // Opens the editor on screen so a screenshot can prove that it renders.
    juce::DocumentWindow window("VST3 editor",juce::Colours::black,0);
    auto* editor=p->createEditorIfNeeded();if(!editor)throw std::runtime_error("No plugin editor");
    window.setUsingNativeTitleBar(true);window.setContentOwned(editor,true);window.setTopLeftPosition(20,40);
    window.setVisible(true);window.toFront(true);
    juce::Timer::callAfterDelay(20000,[]{juce::MessageManager::getInstance()->stopDispatchLoop();});
    juce::MessageManager::getInstance()->runDispatchLoop();
 }
 p->releaseResources();p.reset();std::cout<<"VST3 binary checks passed\n";return 0;}catch(const std::exception&e){std::cerr<<"FAIL "<<e.what()<<"\n";return 1;}}
