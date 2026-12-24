#pragma once
// Inside namespace md. Choke rules for the single sampler.
struct ChokeRules {
    bool hat=false;
    float tight=0;
    int turnBars=0,group=65535;
    // Last off-beat eighth of every N bars, within half a sixteenth.
    bool turn(double bar,double beats)const{
        if(turnBars<1)return false;
        const double base=std::floor(bar);
        const int64_t n=int64_t(base);
        if(((n%turnBars)+turnBars)%turnBars!=turnBars-1)return false;
        return std::abs((bar-base)*beats-(beats-.5))<.125;
    }
    // Fade in ms for a voice struck ageBeats ago, or a negative number to leave it alone.
    float fade(double ageBeats,double ageSeconds,float edgeMs)const{
        if(tight<=0||ageSeconds<.006)return -1;
        const float near=tight*clip(float((.5-ageBeats)/.375),0.f,1.f);
        if(near<=0)return -1;
        return edgeMs+600*(1-near)*(1-near);
    }
};
