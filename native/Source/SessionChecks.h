static void sessionChecks(){
 auto a=std::make_unique<MachineDNAProcessor>(),b=std::make_unique<MachineDNAProcessor>();
 require(b->enableAllBuses(),"enable post stems");
 b->setParam("splitOut",1);
 for(auto* p:{a.get(),b.get()}){
    p->setParam("masterDrive",11);p->setParam("masterGain",14);
    p->setParam("bleed",.29f);p->prepareToPlay(48000,256);
 }
 juce::AudioBuffer<float> mix(2,256),stems(32,256);
 juce::MidiBuffer ma,mb;
 float err=0,maxStem=0;
 for(int k=0;k<200;++k){
    if(k%12==0)for(int note:{36,37,39,41,46,48})ma.addEvent(juce::MidiMessage::noteOn(1,note,juce::uint8(110)),note%3);
    if(k==48)for(auto* p:{a.get(),b.get()})p->setParam("mode",1);
    mb=ma;a->processBlock(mix,ma);b->processBlock(stems,mb);
    for(int i=0;i<256;i++){
       float sum=0;
       for(int n=0;n<16;n++){float v=stems.getSample(2*n,i);maxStem=std::max(maxStem,std::abs(v));sum+=v;}
       if(!std::isfinite(sum))throw std::runtime_error("invalid stem");
       err=std::max(err,std::abs(sum-mix.getSample(0,i)));
    }
 }
 std::cout<<"Peak reconstruction error "<<err<<", stem peak "<<maxStem<<"\n";
 require(err<.00002f&&maxStem<=.971f,"post stems reconstruct driven master at unity");
 auto& mo=a->engine.motion[0];md::Controls controls;
 for(int bars:{2,4}){
    mo.start(1,1,bars);
    for(int i=0;i<bars*128+100;i++){controls.x=i/800.f;mo.capture(0,controls.x+1);mo.tick(controls,1);}
    require(mo.writing==1&&mo.tapes[0].length==bars*128&&mo.tapes[0].offset==100,"rolling tape retains last complete window");
    mo.finish();require(!mo.active,"release does not auto-play");
    mo.choose(1);require(std::abs(mo.map(0,0)-1.125)<.001,"rolling dial oldest first");
 }
 a->setParam("p0_Period",8);a->setParam("p0_DWear",.71f);
 juce::MemoryBlock state;a->getStateInformation(state);b->setStateInformation(state.getData(),int(state.getSize()));
 auto& tape=b->engine.motion[0].tapes[0];
 require(tape.length==512&&tape.points[0]/4096==511&&b->pv[0][b->Period]->load()==8,"rolling XY and mapping restore");
 auto e=std::make_unique<md::Engine>();e->prepare(48000);
 md::Sample sample;sample.data.resize(96000,.02f);sample.rate=48000;sample.saved="key";md::waveform(sample);e->source[0].store(&sample);
 require(sample.normGain>30&&sample.normGain<32,"normalize bounded at +30 dB");
 md::Config c;auto& p=c.pad[0];p.fixed=true;p.kind=2;p.length=120;p.tone.release=20;p.tone.gate=2;p.tone.chance=1;
 p.mod.period=8;p.mod.random[0]=.71f;p.mod.curve[2]=.8f;p.second.curve[1]=.2f;p.second.bars=.5;p.second.nodes[1]=1;p.mod.nodes[1]=1;
 c.sync=true;c.beatPerBar=1./96000;
 e->begin(c);e->modulate(3000);
 require(std::abs(e->cfg.pad[0].start-.4)<.001&&e->cfg.pad[0].tone.cut>10000,"independent start and cutoff curves");
 for(int n=1;n<=8;n++){
   e->modulate(n%2?0:6000);e->noteOn(0,100);
   if((e->wander[0]!=0)!=(n==8))throw std::runtime_error("period");
   auto& v=e->voices[0];if(v.contour.gateAt!=5760||std::abs(v.first-(n%2?0:76800))>.1)throw std::runtime_error("start or hold");
   for(int j=0;j<6722;++j)e->render(j);
   if(v.active)throw std::runtime_error("release did not end");
 }
 require(true,"only eighth hit varied and fixed stab duration across start positions");
}
static void chordDemo(juce::File folder){
 auto p=std::make_unique<MachineDNAProcessor>();
 auto write=[&](juce::String name,juce::AudioBuffer<float>& buf){
    auto file=folder.getChildFile(name);
    auto stream=file.createOutputStream();if(!stream)throw std::runtime_error("demo file");
    stream->setPosition(0);stream->truncate();
    juce::WavAudioFormat fmt;
    std::unique_ptr<juce::AudioFormatWriter>w(fmt.createWriterFor(stream.release(),48000,1,24,{},0));
    require(w&&w->writeFromAudioSampleBuffer(buf,0,buf.getNumSamples()),"write demo WAV");
    return file;
 };
 juce::AudioBuffer<float> chords(1,192000);chords.clear();
 const int notes[][5]={{45,52,55,60,64},{41,48,52,57,60},{43,50,53,57,62},{40,47,50,56,60}};
 for(int i=0;i<192000;i++){
    int k=i/40800%4;double t=(i%40800)/48000.,x=0;
    for(int note:notes[k]){
       double phase=2*md::pi*440*std::exp2((note-69)/12.)*t;
       for(int n=1;n<14;n++)x+=(std::sin(n*phase)+.67*std::sin(1.002*n*phase))*std::exp(-t*.55*n)/n;
    }
    chords.setSample(0,i,float(.067*x*std::min({1.,t*500,(.85-t)*120})));
 }
 auto src=write("dvd-chords.wav",chords);
 require(p->loadSample(0,src),"load four chord sample");
 p->setParam("bpm",120);
 for(auto [key,v]:std::initializer_list<std::pair<const char*,float>>{
    {"Fixed",1},{"Norm",1},{"Gate",1},{"length",155},{"Attack",1},{"Release",26},{"DecayMs",110},
    {"Sustain",.8f},{"Freq",1800},{"Sweep",2},{"Fall",100},{"Style",2},{"Steps",1},{"LStart",.85f},
    {"BarsB",3},{"BendB",.65f},{"BCut",.38f},{"intensityA",0}})
    p->setParam("p0_"+juce::String(key),v);
 const int order[]={0,1,2,3,2,1,3,2,1,2,0,3,2,1,0,2};
 for(int i=0;i<16;i++){
   p->setParam("p0_Node"+juce::String(i),order[i]*.25f);
   p->setParam("p0_BNode"+juce::String(i),float(std::sin(i*md::pi/4)));
 }
 p->prepareToPlay(48000,256);
 juce::AudioBuffer<float> audio(1,384000),block(2,256);
 for(int i=0;i<audio.getNumSamples();i+=256){
    juce::MidiBuffer midi;
    for(int step=0;step<64;++step){
       int offset=6000*step-i;
       if(offset<0||offset>=256)continue;
       auto fire=[&](int note,int velocity){midi.addEvent(juce::MidiMessage::noteOn(1,note,juce::uint8(velocity)),offset);};
       if((0x492d>>(step%16))&1)fire(36,step%4?86:109);
       if(step>=32){
          if(step%4==0)fire(44,100);
          if(step%8==4)fire(40,85);
          if(step%2==0)fire(38,step%4?88:52);
       }
    }
    p->processBlock(block,midi);audio.copyFrom(0,i,block,0,0,256);
 }
 write("dvd-chord-steps.wav",audio);
}