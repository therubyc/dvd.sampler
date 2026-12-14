#pragma once
// Shared supply and transport, per-channel recovery. Time constants in seconds.
struct MachineControls {
    bool enabled=false;
    float supply=0, heat=0, bleed=0, fatigue=0, tolerance=0, wow=0, recovery=0;
};
struct Circuit {
    float load=0, warmth=0, previous=0;
    double phase=0,pitch=1;
    float sagRelease=0,heatRise=0,heatFall=0,sagAttack=0;
    std::array<double,16> stamps{};
    std::array<float,16> tired{};
    void reset(double sr){
        load=warmth=previous=0;pitch=1;phase=0;
        stamps.fill(-1);tired.fill(0);
        auto pole=[sr](double seconds){return float(1-std::exp(-1/(sr*seconds)));};
        sagAttack=pole(.002);sagRelease=pole(.085);heatRise=pole(1.7);heatFall=pole(6.);
    }
    void strike(const MachineControls& knobs,int id,double now,float velocity,uint32_t seed,Hit& h){
        if(!knobs.enabled)return;
        auto& stamp=stamps[id];auto& memory=tired[id];
        const float pressure=stamp<0?0:memory*float(std::exp(-(now-stamp)/(.045+.92*knobs.recovery)));
        stamp=now;memory=std::min(1.f,pressure+.48f*velocity);
        uint32_t hash=seed+0x9e3779b9u*uint32_t(id+1);
        hash=(hash^(hash>>16))*0x7feb352du;hash=(hash^(hash>>15))*0x846ca68bu;hash^=hash>>16;
        const float part=(float(hash&65535u)/32767.5f-1)*knobs.tolerance;
        const float fatigue=pressure*knobs.fatigue;
        h.gain*=1-.32f*fatigue;
        h.decay*=1+.19f*part-.26f*fatigue;
        h.cents+=part*22-38*fatigue;
        h.attack*=std::max(.35f,1+part*.32f+fatigue*2.7f);
        h.tone+=part*.2f-.48f*fatigue;
    }
    void tick(const MachineControls& knobs,double sr){
        if(!knobs.enabled){pitch=1;return;}
        phase+=32*2*pi*.57/sr;
        if(phase>2*pi)phase-=2*pi;
        pitch=1+knobs.wow*(.006*std::sin(phase)+.002*std::sin(phase*7));
    }
    float colour(float signal,const MachineControls& c){
        if(!c.enabled)return signal;
        const float demand=std::min(1.f,std::abs(signal)*2.1f);
        load+=(demand-load)*(demand>load?sagAttack:sagRelease);
        warmth+=(demand-warmth)*(demand>warmth?heatRise:heatFall);
        const float sag=c.supply*load;
        const float hot=c.heat*std::min(1.f,warmth*4);
        const float dry=signal*(1-.46f*sag);
        if(hot<.00001f)return dry;
        const float drive=1+hot*4;
        return dry+(std::tanh(dry*drive)/std::sqrt(drive)-dry)*hot;
    }
};
