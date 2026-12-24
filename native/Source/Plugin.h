#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include "Engine.h"
#include "Print.h"
class MachineDNAProcessor final:public juce::AudioProcessor {
public:
 enum P{Depth,Memory,Decay,Accent,Drift,Pitch,Length,Start,Level,Dna,Mutation,PerHit,Mute,RecipeA,CharA,MixA,RecipeB,CharB,MixB,Base,Width,Q,Rate,Warp,X,Y,Slices,Grit,Reverse,Take,RecipeC,CharC,MixC,OnA,OnB,OnC,Kind,Lo,Hi,Zones,Split1,Split2,Split3,Z0,Z1,Z2,Z3,Z4,Z5,Z6,Z7,Z8,Z9,Z10,Z11,Z12,Z13,Z14,Z15,F0,F1,F2,F3,F4,F5,F6,F7,F8,F9,F10,F11,F12,F13,F14,F15,F16,Cut0,Cut1,Cut2,Cut3,Cut4,Cut5,Cut6,Cut7,Cut8,Cut9,Cut10,Cut11,Cut12,Cut13,Cut14,Custom,Mx0,Mx1,Mx2,Mx3,Mx4,Mx5,Mx6,Mx7,Mx8,Mx9,Mx10,Mx11,Mx12,Mx13,Mx14,Mx15,Mx16,My0,My1,My2,My3,My4,My5,My6,My7,My8,My9,My10,My11,My12,My13,My14,My15,My16,Style,VCF,Gate,Condition,Input,Freq,Push,Sweep,Fall,Attack,DecayMs,Sustain,Release,Choke,Short,Edge,FAtk,FSus,FRel,Routing,Norm,Fixed,CurveBars,Steps,Period,Bend,Node0,Node1,Node2,Node3,Node4,Node5,Node6,Node7,Node8,Node9,Node10,Node11,Node12,Node13,Node14,Node15,DWear,DCut,DStart,DPitch,DDrive,DHold,DVol,LWear,LCut,LStart,LPitch,LDrive,LHold,LVol,BarsB,StepsB,BendB,BNode0,BNode1,BNode2,BNode3,BNode4,BNode5,BNode6,BNode7,BNode8,BNode9,BNode10,BNode11,BNode12,BNode13,BNode14,BNode15,BWear,BCut,BStart,BPitch,BDrive,BHold,BVol,ArcA0,ArcA1,ArcA2,ArcA3,ArcA4,ArcA5,ArcA6,ArcA7,ArcA8,ArcA9,ArcA10,ArcA11,ArcA12,ArcA13,ArcA14,ArcA15,ArcB0,ArcB1,ArcB2,ArcB3,ArcB4,ArcB5,ArcB6,ArcB7,ArcB8,ArcB9,ArcB10,ArcB11,ArcB12,ArcB13,ArcB14,ArcB15,PingPong,GrainMs,Overlap,FineTune,ModeOff,GrainOn,ChokeRule,LfoRate,Lfo0,Lfo1,Lfo2,Lfo3,Lfo4,Lfo5,Lfo6,Life,Hat,Tight,Turn,HatGroup,LifeMode,PN};
 enum G{Bpm,Swing,Seed,Mode,Cutoff,Resonance,Drive,Mix,Output,Play,Host,Analog,FillOn,Every,Span,Shape,MasterGain,MasterDrive,MachineOn,Power,Heat,Bleed,Fatigue,Tolerance,Wow,Recovery,SplitPost,SplitOut,GN};
 static BusesProperties makeBuses();
 static const char* pkeys[PN];static const char* gkeys[GN];
 juce::AudioProcessorValueTreeState parameters;
 std::array<std::atomic<float>,16> meters{},strain{};md::Engine engine;PrintBuffer print;
 juce::File makeDragFile();
 void printAction(juce::String action,int pad);
 std::array<std::array<std::atomic<float>*,PN>,16> pv{};
 std::array<std::array<std::atomic<float>*,16>,16> sv{};
 std::array<std::atomic<float>*,GN> gv{};
 juce::AbstractFifo queue{128};using Patch=std::array<float,OnC+1+(DVD_SINGLE?8:0)>;
 struct Command{int type,pad,velocity;Patch patch{};};
 int auditionPad=-1;
 Patch auditionPatch{};
 std::array<juce::String,16> banks;
 int bankRequest=-1;
 std::array<std::atomic<float>,256> outputTrace{};std::atomic<unsigned> outputIndex{0};unsigned traceClock=0;std::atomic<float> readHead{-1},headAge{0};
 std::atomic<float> peak{0},stress{0},temperature{0};
 juce::LinearSmoothedValue<float> masterGain,masterDrive;
 void applyAudition();
 void mutate(const juce::var& data,int pad);
 std::array<Command,128> commands{};
 std::vector<std::unique_ptr<md::Sample>> samples;juce::CriticalSection sampleLock;
 std::unique_ptr<juce::FileChooser> chooser;juce::String status=DVD_SINGLE?"Drop audio here / C3 = MIDI 60":"Drop audio on waveform or pad / MIDI 36-51";
 juce::File lastDraw,drawRoot;std::vector<juce::File> drawFiles;juce::File kitFolder;bool kitRandom=false;uint32_t kitGeneration=0;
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
 bool loadSample(int,const juce::File&);bool loadData(int,const juce::MemoryBlock&,juce::String,bool printed=false);
 void startFolder(const juce::File&,bool,bool refresh=false,int target=-1);int fillFolder(const juce::File&,bool,uint32_t,bool single=DVD_SINGLE,int target=0);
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
