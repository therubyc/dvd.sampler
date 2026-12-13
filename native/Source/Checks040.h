#pragma once
#include "Library.h"
#include <set>

static void check040(const juce::File& wave, int argc, char** argv) {
    const std::pair<const char*,int> names[]={
        {"909/BD 909 Tape Medium F 04.wav",0},{"SM/ONE SHOTS/KICKS/EG_Kick_01.wav",0},
        {"Miami/Miami_Chh1.wav",2},{"Miami/Miami_Ohh2.wav",3},{"Ace/Snare2.wav",1},
        {"KICKS/001.wav",0},{"Open Hi Hats/002.wav",3},{"Clap/003.wav",4},
        {"909/Tom Hi 909 Clean 04.wav",5},{"Miami/Miami_Cow1.wav",6},{"909/Ride 909 Clean.wav",7},
        {"Loops/Kick_125.wav",-1},{"BASSES/EG_Bass_03_C.wav",-1},{"Unsorted/001.wav",-1}};
    for(auto& n:names)require(md::classify(n.first)==n.second,n.first);
    md::Engine e;e.prepare(44100);md::Config config;config.pad[0].depth=.18f;e.begin(config);
    std::array<md::Hit,32> first;float minGain=2,maxGain=0,minDecay=2,maxDecay=0;
    for(auto& h:first){h=e.hit(0,100);e.clock+=11025;minGain=std::min(minGain,h.gain);maxGain=std::max(maxGain,h.gain);minDecay=std::min(minDecay,h.decay);maxDecay=std::max(maxDecay,h.decay);}
    require(maxGain-minGain>.04f&&maxDecay-minDecay>.09f,"fixed velocity has continuous gain and decay variation at default depth");
    e.reset();for(auto&h:first){auto r=e.hit(0,100);require(std::abs(r.gain-h.gain)<1e-6f&&std::abs(r.cents-h.cents)<1e-5f,"seed reset reproduces DNA sequence");e.clock+=11025;}
    config.pad[0].dna=false;e.begin(config);for(int i=0;i<32;++i){auto h=e.hit(0,100);require(h.gain==100/127.f&&h.decay==1&&h.cents==0,"DNA off removes per-hit variation");e.clock+=11025;}

    const auto fixture=juce::File::getSpecialLocation(juce::File::tempDirectory).getChildFile("MachineDNA-"+juce::Uuid().toString());
    require(fixture.createDirectory().wasOk(),"isolated folder fixture");
    struct Cleanup{juce::File file;~Cleanup(){file.deleteRecursively();}} cleanup{fixture};
    const char* labels[]={"Kick","Snare","CHH","OHH","Clap","Tom","Rim","FX"};
    for(int k=0;k<8;++k)for(int j=0;j<2;++j)require(wave.copyFileTo(fixture.getChildFile(juce::String(labels[k])+juce::String(j)+".wav")),"sample fixture copy");
    wave.copyFileTo(fixture.getChildFile("Kick_Loop_125.wav"));
    MachineDNAProcessor kit;
    require(kit.fillFolder(fixture,false,4287)==16,"name match fills all 16 pads without loops");
    for(int i=0;i<16;++i)require(md::voiceName(kit.engine.source[i].load()->name)==i%8,"matched voice lands on correct pad");
    require(kit.fillFolder(fixture,true,4287)==16,"random fills all 16 pads");
    std::set<std::string> loaded;for(auto& source:kit.engine.source)loaded.insert(source.load()->name);require(loaded.size()==16,"random avoids duplicate file selection");
    juce::MemoryBlock state;kit.getStateInformation(state);MachineDNAProcessor restored;restored.setStateInformation(state.getData(),int(state.getSize()));
    for(auto&source:restored.engine.source)require(!source.load()->saved.empty(),"filled kit samples survive state roundtrip");
    kit.kitCancel.store(false);kit.startFolder(fixture,false);
    juce::AudioBuffer<float> audio(2,128);kit.prepareToPlay(44100,128);
    bool finite=true;for(int i=0;i<5000&&kit.kitBusy.load();++i){juce::MidiBuffer midi;if(i%32==0)midi.addEvent(juce::MidiMessage::noteOn(1,36,juce::uint8(100)),0);kit.processBlock(audio,midi);for(int n=0;n<128;++n)finite=finite&&std::isfinite(audio.getSample(0,n));juce::Thread::sleep(1);}
    require(finite&&!kit.kitBusy.load(),"finite audio while background import completes");
    kit.kitCancel.store(true);require(kit.fillFolder(fixture,true,4287)==0&&!kit.kitBusy.load(),"cancelled scan leaves pads intact and clears busy flag");

    for(int arg=1;arg<argc;++arg){
        const auto option=juce::String(argv[arg]);
        if(option=="--audit"&&arg+1<argc){
            const juce::File root(juce::String::fromUTF8(argv[++arg]));std::array<int,8> counts{};int loops=0,unknown=0;
            for(auto&entry:juce::RangedDirectoryIterator(root,true,"*.wav",juce::File::findFiles,juce::File::FollowSymlinks::no)){
                auto name=root.getFileName()+"/"+entry.getFile().getRelativePathFrom(root);if(md::isLoop(name)){++loops;continue;}int k=md::classify(name);if(k>=0)++counts[k];else ++unknown;
            }
            std::cout<<"AUDIT "<<root.getFileName()<<":";for(int k=0;k<8;++k)std::cout<<" "<<md::voiceLabel(k)<<"="<<counts[k];std::cout<<" loops="<<loops<<" unknown="<<unknown<<"\n";
            MachineDNAProcessor real;require(real.fillFolder(root,false,4287)>0,"real sample library matched and decoded");std::cout<<real.status<<"\n";
        }
        if(option=="--audio-dir"&&arg+1<argc){
            const juce::File dir(juce::String::fromUTF8(argv[++arg]));dir.createDirectory();
            for(int mode=0;mode<3;++mode){
                MachineDNAProcessor p;p.prepareToPlay(44100,128);p.setParam("mix",0);
                for(int pad=0;pad<16;++pad){auto id="p"+juce::String(pad)+"_";p.setParam(id+"dna",mode==0?0:1);p.setParam(id+"mutationOn",0);if(mode==2){p.setParam(id+"depth",.42f);p.setParam(id+"decay",.35f);p.setParam(id+"drift",.25f);}}
                p.setParam("analog",mode==0?0:mode==1?.35f:.55f);
                const int total=44100*13;juce::AudioBuffer<float> result(1,total),block(2,128);double next=0;int hit=0;
                for(int pos=0;pos<total;pos+=128){const int size=std::min(128,total-pos);block.setSize(2,size,false,false,true);juce::MidiBuffer midi;
                    while(hit<96&&next<pos+size){const int pad=hit/32;midi.addEvent(juce::MidiMessage::noteOn(1,36+pad,juce::uint8(100)),int(next)-pos);next+=44100*.125;++hit;}
                    p.processBlock(block,midi);result.copyFrom(0,pos,block,0,0,size);
                }
                const char* names[]={"01-repeat-DNA-off.wav","02-default-fixed-velocity.wav","03-living-fixed-velocity.wav"};
                juce::WavAudioFormat fmt;auto file=dir.getChildFile(names[mode]);file.deleteFile();std::unique_ptr<juce::AudioFormatWriter>w(fmt.createWriterFor(file.createOutputStream().release(),44100,1,16,{},0));require(w&&w->writeFromAudioSampleBuffer(result,0,total),"native MIDI listening example rendered");
            }
        }
    }
}
