#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include "Engine.h"
class MachineDNAProcessor final:public juce::AudioProcessor {
public:
 enum P{Depth,Memory,Decay,Accent,Drift,Pitch,Length,Start,Level,Dna,Mutation,PerHit,Mute,RecipeA,CharA,MixA,RecipeB,CharB,MixB,PN};
 enum G{Bpm,Swing,Seed,Mode,Cutoff,Resonance,Drive,Mix,Output,Play,Host,Analog,GN};
 static const char* pkeys[PN];static const char* gkeys[GN];
 juce::AudioProcessorValueTreeState parameters;
 md::Engine engine;
 std::array<std::array<std::atomic<float>*,PN>,16> pv{};
 std::array<std::array<std::atomic<float>*,16>,16> sv{};
 std::array<std::atomic<float>*,GN> gv{};
 juce::AbstractFifo queue{128};struct Command{int type,pad,velocity;};std::array<Command,128> commands{};
 std::vector<std::unique_ptr<md::Sample>> samples;juce::CriticalSection sampleLock;
 std::unique_ptr<juce::FileChooser> chooser;juce::String status="Native VST3 engine bereit. MIDI 36-51 oder Pads spielen.";
 juce::File kitFolder;bool kitRandom=false;uint32_t kitGeneration=0;
 std::atomic<bool> kitBusy{false},kitCancel{false};
 std::atomic<double> effectiveBpm{126};
 juce::dsp::StateVariableTPTFilter<float> low1,low2;
 juce::LinearSmoothedValue<float> wet,output,drive;double sr=44100;
 MachineDNAProcessor();~MachineDNAProcessor()override;
 static juce::AudioProcessorValueTreeState::ParameterLayout layout();
 void setParam(const juce::String&,float);
 void command(const juce::var&);juce::var snapshot();
 bool enqueue(Command);
 bool loadSample(int,const juce::File&);bool loadData(int,const juce::MemoryBlock&,juce::String);
 void startFolder(const juce::File&,bool);int fillFolder(const juce::File&,bool,uint32_t);
 void prepareToPlay(double,int)override;void releaseResources()override{}
 bool isBusesLayoutSupported(const BusesLayout&)const override;
 void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&)override;
 juce::AudioProcessorEditor*createEditor()override;bool hasEditor()const override{return true;}
 const juce::String getName()const override{return "Machine DNA";}bool acceptsMidi()const override{return true;}bool producesMidi()const override{return false;}bool isMidiEffect()const override{return false;}double getTailLengthSeconds()const override{return 10;}
 int getNumPrograms()override{return 1;}int getCurrentProgram()override{return 0;}void setCurrentProgram(int)override{}const juce::String getProgramName(int)override{return "Default";}void changeProgramName(int,const juce::String&)override{}
 void getStateInformation(juce::MemoryBlock&)override;void setStateInformation(const void*,int)override;
 JUCE_DECLARE_WEAK_REFERENCEABLE(MachineDNAProcessor)
private:
 juce::ThreadPool libraryJobs{1};
};
