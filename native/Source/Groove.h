#pragma once
// Inside namespace md. Position-based hit variation and choke rules for the single sampler.
// No running random state: the same song position, note and seed always give the same hit.
struct Groove {
    float db=0,cents=0,decay=1,tilt=0,offset=0;
    static uint32_t mix(uint32_t h){
        h=(h^(h>>16))*0x7feb352du;h=(h^(h>>15))*0x846ca68bu;return h^(h>>16);
    }
    static float noise(uint32_t seed,int64_t place,int lane){
        const uint32_t h=mix(mix(seed+0x9e3779b9u*uint32_t(place))+0x85ebca6bu*uint32_t(lane+1));
        return float(h&0xffffffu)/8388607.5f-1;
    }
    // One new target per bar, joined smoothly.
    static float slow(uint32_t seed,double bar,int lane){
        const double base=std::floor(bar);
        float f=float(bar-base);f=f*f*(3-2*f);
        const float a=noise(seed,int64_t(base),lane),b=noise(seed,int64_t(base)+1,lane);
        return a+f*(b-a);
    }
    // Two-bar dynamics: strong beats, light in-between sixteenths, small lift at the turn.
    static float accentAt(int64_t sixteenth,int perBar){
        const int64_t bar=sixteenth>=0?sixteenth/perBar:-((perBar-1-sixteenth)/perBar);
        const int s=int(sixteenth-bar*perBar),beat=s/4,sub=s%4;
        float a=sub==0?(beat%2?1.4f:1.f):sub==2?.2f:-1.1f;
        if(sub==3&&beat%2)a+=.3f;
        if((bar&1)&&s>=perBar-4&&sub)a+=.35f;
        return a;
    }
    static float accent(double bar,double beats){
        const int perBar=std::max(1,int(std::lround(beats*4)));
        const double pos=bar*perBar,base=std::floor(pos);
        const float f=float(pos-base);
        const float a=accentAt(int64_t(base),perBar),b=accentAt(int64_t(base)+1,perBar);
        return a+f*(b-a);
    }
    // place identifies the hit: a 1/96 beat tick while the host runs, a hit counter otherwise.
    static Groove make(float life,double bar,double beats,bool synced,int64_t place,int note,double gapMs,float memoryMs,float drift,uint32_t seed){
        Groove g;if(life<=0)return g;
        const uint32_t own=seed+uint32_t(note+1)*7919u;
        const float n0=noise(own,place,0),n1=noise(own,place,1),n2=noise(own,place,2),n3=noise(own,place,3),n4=noise(own,place,4);
        const float d0=slow(seed,bar,8),d1=slow(seed,bar,9),d2=slow(seed,bar,10),d3=slow(seed,bar,11);
        const float acc=synced?accent(bar,beats):0.f;
        const float dense=float(std::exp(-std::max(0.,gapMs)/std::max(20.f,memoryMs)));
        // The DRIFT knob scales slow pitch, decay and tone movement. 5 % is the neutral setting.
        const float wander=drift<.05f?drift*20:1+4*(drift-.05f)/.95f;
        g.db=life*(2.25f*acc+1.4f*d0+1.f*n0-.8f*dense);
        g.cents=life*(8*wander*d1+7*n1);
        g.decay=clip(float(std::exp(life*(.24f*wander*d2+.18f*n2-.15f*dense))),.35f,2.2f);
        g.tilt=clip(life*(.12f*acc+.16f*wander*d3+.3f*n3-.12f*dense),-.6f,.6f);
        g.offset=life*.0005f*(1+n4);
        return g;
    }
};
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
