#include <juce_audio_utils/juce_audio_utils.h>
#include <iostream>
int main(int argc,char**argv){juce::ScopedJuceInitialiser_GUI gui;try{if(argc<2)throw std::runtime_error("Pass the VST3 bundle path");juce::AudioPluginFormatManager fm;fm.addFormat(std::make_unique<juce::VST3PluginFormat>());juce::OwnedArray<juce::PluginDescription>types;for(auto*f:fm.getFormats())f->findAllTypesForFile(types,juce::String::fromUTF8(argv[1]));if(types.isEmpty())throw std::runtime_error("No VST3 class found");juce::String error;auto p=fm.createPluginInstance(*types[0],48000,256,error);if(!p)throw std::runtime_error(error.toStdString());std::cout<<"Loaded VST3: "<<types[0]->name<<" instrument="<<types[0]->isInstrument<<"\n";if(!types[0]->isInstrument)throw std::runtime_error("Not an instrument");p->setPlayConfigDetails(0,2,48000,256);p->prepareToPlay(48000,256);juce::AudioBuffer<float>b(2,256);juce::MidiBuffer midi;
 if(argc==4&&juce::String(argv[2])=="--beat"){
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
 p->releaseResources();p.reset();std::cout<<"VST3 binary checks passed\n";return 0;}catch(const std::exception&e){std::cerr<<"FAIL "<<e.what()<<"\n";return 1;}}
