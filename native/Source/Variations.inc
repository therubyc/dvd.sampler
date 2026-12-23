// Patch auditions travel to the audio thread on the same FIFO as note events.
// Only "keep" writes parameters. Pad audio, pattern, velocity and motion are untouched.
void MachineDNAProcessor::applyAudition(){
    if(auditionPad<0)return;
    auto& p=engine.original.pad[auditionPad];
    const auto& a=auditionPatch;
    p.depth=a[Depth];p.memory=a[Memory];p.decay=a[Decay];p.accent=a[Accent];p.drift=a[Drift];
    p.pitch=a[Pitch];p.length=a[Length];p.start=a[Start];
    p.ctl.base=a[Base];p.ctl.width=a[Width];p.ctl.q=a[Q];p.ctl.rate=a[Rate];p.ctl.warp=a[Warp];
    p.ctl.grit=int(a[Grit]);p.ctl.reverse=a[Reverse]>.5f;
    p.dna=a[Dna]>.5f;p.mutation=a[Mutation]>.5f;p.perhit=a[PerHit]>.5f;
    for(int j=0;j<3;j++){
        const int offset=j==0?RecipeA:j==1?RecipeB:RecipeC;
        p.slot[j]={int(a[offset]),a[offset+1],a[offset+2]};
        p.enabled[j]=a[OnA+j]>.5f;
    }
    if constexpr(DVD_SINGLE){
        const auto* t=a.data()+OnC+1;
        p.tone.style=int(t[0]);p.tone.wear=t[1];p.tone.cut=t[2];
        p.tone.attack=t[3];p.tone.decay=t[4];p.tone.sustain=t[5];p.tone.release=t[6];p.tone.input=t[7];
        if(pv[0][ModeOff]->load()>.5f){p.tone.style=0;p.tone.input=0;}
    }
    engine.cfg.pad[auditionPad]=p;
}

void MachineDNAProcessor::mutate(const juce::var& data,int pad){
    const auto action=data["action"].toString();
    if(action=="fetch"){juce::ScopedLock lock(sampleLock);bankRequest=pad;return;}
    if(action=="store"){
        auto json=data["json"].toString();
        if(json.length()>80000)return;
        {juce::ScopedLock lock(sampleLock);banks[pad]=json;}
        updateHostDisplay(ChangeDetails().withNonParameterStateChanged(true));return;
    }
    if(action=="exit"){enqueue({12,pad,0});return;}
    if(action!="keep"&&action!="listen")return;
    const auto patch=data["patch"];
    if(!patch.isObject())return;
    Command cmd{11,pad,md::clip(int(data["velocity"]),1,127)*16+md::clip(int(data["slice"]),0,15)};
    for(int j=0;j<=OnC;++j){
        cmd.patch[j]=pv[pad][j]->load();
        if(j==X||j==Y||j==Take||j==Slices||j==Mute||j==Level||!patch.hasProperty(pkeys[j]))continue;
        auto id=pid(pad,pkeys[j]);
        if(auto* par=parameters.getParameter(id)){
            const auto v=number(patch[pkeys[j]],cmd.patch[j]);
            cmd.patch[j]=par->convertFrom0to1(md::clip(par->convertTo0to1(v),0.f,1.f));
            if(action=="keep")setParam(id,cmd.patch[j]);
        }
    }
    if constexpr(DVD_SINGLE){
        int n=OnC+1;
        for(int j:{Style,Condition,Freq,Attack,DecayMs,Sustain,Release,Input}){
            const auto id=pid(pad,pkeys[j]);
            auto* par=parameters.getParameter(id);
            float val=pv[pad][j]->load();
            if(patch.hasProperty(pkeys[j]))val=par->convertFrom0to1(md::clip(par->convertTo0to1(number(patch[pkeys[j]],val)),0.f,1.f));
            cmd.patch[n++]=val;
            if(action=="keep"&&patch.hasProperty(pkeys[j]))setParam(id,val);
        }
    }
    if(action=="keep")enqueue({12,pad,0});else enqueue(cmd);
}
