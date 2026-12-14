#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include "Engine.h"
class MachineDNAProcessor final:public juce::AudioProcessor {
public:
 enum P{Depth,Memory,Decay,Accent,Drift,Pitch,Length,Start,Level,Dna,Mutation,PerHit,Mute,RecipeA,CharA,MixA,RecipeB,CharB,MixB,Base,Width,Q,Rate,Warp,X,Y,Slices,Grit,Reverse,Take,RecipeC,CharC,MixC,OnA,OnB,OnC,Kind,Lo,Hi,Zones,Split1,Split2,Split3,Z0,Z1,Z2,Z3,Z4,Z5,Z6,Z7,Z8,Z9,Z10,Z11,Z12,Z13,Z14,Z15,F0,F1,F2,F3,F4,F5,F6,F7,F8,F9,F10,F11,F12,F13,F14,F15,F16,Cut0,Cut1,Cut2,Cut3,Cut4,Cut5,Cut6,Cut7,Cut8,Cut9,Cut10,Cut11,Cut12,Cut13,Cut14,Custom,PN};
 enum G{Bpm,Swing,Seed,Mode,Cutoff,Resonance,Drive,Mix,Output,Play,Host,Analog,FillOn,Every,Span,Shape,GN};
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
 std::atomic<bool> preview{false};std::atomic<float> fillValue{0},barPhase{-1};double internalBar=0;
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
 const juce::String getName()const override{return DVD_SINGLE?"dvd.sampler":"dvd.machine";}bool acceptsMidi()const override{return true;}bool producesMidi()const override{return false;}bool isMidiEffect()const override{return false;}double getTailLengthSeconds()const override{return 10;}
 int getNumPrograms()override{return 1;}int getCurrentProgram()override{return 0;}void setCurrentProgram(int)override{}const juce::String getProgramName(int)override{return "Default";}void changeProgramName(int,const juce::String&)override{}
 void getStateInformation(juce::MemoryBlock&)override;void setStateInformation(const void*,int)override;
 JUCE_DECLARE_WEAK_REFERENCEABLE(MachineDNAProcessor)
private:
 juce::ThreadPool libraryJobs{1};
};
