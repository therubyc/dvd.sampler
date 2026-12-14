#pragma once
// Svf and cutoff mapping from therubyc/dvd.drum 509ecbb, dsp/Chain.
namespace md {
struct Svf
{
    float a1 = 0, a2 = 0, a3 = 0, k = 1;
    float ic1 = 0, ic2 = 0;

    void setCutoff (double sampleRate, float hz, float q);
    void reset() { ic1 = ic2 = 0; }

    void tick (float x, float& low, float& band, float& high)
    {
        const float v3 = x - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        low = v2;
        band = v1;
        high = x - k * v1 - v2;
    }

    float lowpass (float x) { float l, b, h; tick (x, l, b, h); return l; }
    float highpass (float x) { float l, b, h; tick (x, l, b, h); return h; }
};

inline void Svf::setCutoff (double sampleRate, float hz, float q)
{
    const double g = std::tan (3.141592653589793 * hz / sampleRate);
    k = 1.0f / q;
    a1 = static_cast<float> (1.0 / (1.0 + g * (g + k)));
    a2 = static_cast<float> (g * a1);
    a3 = static_cast<float> (g * a2);
}


struct Controls {
    float base=0,width=1,q=.09f,rate=1,warp=1,x=.5f,y=.5f;
    int slices=1,grit=0,take=0;
    bool reverse=false;
};
struct Motion {
    static constexpr int N=512;
    struct Tape {
        std::atomic<int> length{0};
        std::array<std::atomic<int>,N> points{};
    };
    Tape tapes[8];
    std::atomic<int> display{0}, selected{0};
    int active=0,record=0,previous=0;
    double phase=0;
    float x=.5f,y=.5f;
    void choose(int n){ active=n;phase=0;selected.store(n); }
    void start(int n){record=n;choose(n);tapes[n-1].length.store(0);}
    void finish(){record=0;phase=0;}
    void tick(const Controls& c,double delta){
        if(previous!=c.take){previous=c.take;finish();choose(c.take);}
        float a=c.x,b=c.y;
        if(active){
            auto& t=tapes[active-1];
            if(record){
                int i=std::min(N-1,int(phase));
                t.points[i].store(int(a*4095)*4096+int(b*4095));
                t.length.store(i+1);phase+=delta;
                if(phase>=N)finish();
            }else if(int n=t.length.load()){
                if(phase>=n)phase=std::fmod(phase,double(n));
                int v=t.points[int(phase)].load();
                a=float(v/4096)/4095;b=float(v%4096)/4095;
                phase+=delta;
            }
        }
        x+=(a-x)*.12f;y+=(b-y)*.12f;
        display.store(int(x*4095)*4096+int(y*4095));
    }
};
struct Band {
    Svf hp,lp;
    bool high=false,low=false;
    void update(double sr,const Controls& c,float y){
        float guard=float(sr*.45),base=20*std::pow(900.f,c.base);
        float top=base*std::exp2(10*std::clamp(c.width+(y-.5f)*1.5f,0.f,1.f));
        float q=.5f*std::pow(40.f,c.q);
        high=c.base>0;low=top<std::min(18000.f,guard);
        if(high)hp.setCutoff(sr,std::min(base,guard),q);else hp.reset();
        if(low)lp.setCutoff(sr,std::min(top,guard),q);else lp.reset();
    }
    float process(float v){if(high)v=hp.highpass(v);return low?lp.lowpass(v):v;}
};
}
