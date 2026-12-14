#pragma once
// Exactly one writer (audio thread). The editor can copy only a frozen take.
struct PrintBuffer {
    enum State { Empty, Armed, Recording, Ready, Copying };
    std::vector<float> audio=std::vector<float>(1920000);
    std::atomic<int> state{Empty},samples{0},generation{0};
    std::array<std::atomic<float>,240> peaks{};
    double rate=44100;
    int pos=0,limit=0;
    int bars=0;
    double elapsed=0;
    std::atomic<int> issue{0};
    void arm(double sr,int length=0){
        // Claim the buffer before touching its metadata. A WAV export can
        // concurrently claim Ready on the message thread.
        int previous=state.load();
        if(previous==Copying||!state.compare_exchange_strong(previous,Armed))return;
        bars=length;elapsed=0;issue.store(0);rate=sr;limit=std::min(int(audio.size()),int(sr*10));pos=0;
        for(auto& peak:peaks)peak.store(0);
        samples.store(0);state.store(Armed);
    }
    void stop(){
        const int s=state.load();
        if(s!=Armed&&s!=Recording)return;
        samples.store(pos);
        if(pos>1){++generation;state.store(Ready);}else state.store(Empty);
    }
    // Position is in bars. Round the downbeat to the nearest sample, then
    // integrate tempo so a DAW loop wrap cannot end a take early.
    void push(float sample,bool rolling=false,double bar=0,double step=0){
        int s=state.load();
        if(s!=Armed&&s!=Recording)return;
        if(bars){
            if(!rolling||!(step>0)){
                if(s==Recording){issue.store(1);stop();}
                return;
            }
            if(s==Armed){
                if(std::abs(bar-std::round(bar))>step*.500001)return;
                if(bars/step>limit+.5){issue.store(2);state.store(Empty);return;}
                state.store(Recording);
            }
            elapsed+=step;
        }
        else if(s==Armed&&std::abs(sample)>.00001f){s=Recording;state.store(s);}
        if(!bars&&s!=Recording)return;
        auto& peak=peaks[std::min(239,int(24.*pos/rate))];
        if(std::abs(sample)>peak.load())peak.store(std::abs(sample));
        audio[size_t(pos++)]=sample;
        if(bars&&elapsed+step*.5>=bars)stop();
        else if(pos>=limit){if(bars)issue.store(1);stop();}
    }
    bool wav(juce::MemoryBlock& result){
        int expected=Ready;
        if(!state.compare_exchange_strong(expected,Copying))return false;
        struct Release{std::atomic<int>& state;~Release(){state.store(Ready);}} release{state};
        juce::WavAudioFormat format;
        auto out=std::make_unique<juce::MemoryOutputStream>(result,false);
        std::unique_ptr<juce::AudioFormatWriter> writer(format.createWriterFor(out.get(),rate,1,24,{},0));
        if(!writer)return false;
        out.release();
        const float* source=audio.data();
        return writer->writeFromFloatArrays(&source,1,samples.load());
    }
};
