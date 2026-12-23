// Inside namespace md. Recording, selection and playback are independent.
struct Motion {
    static constexpr int N=512, K=17;
    struct Tape {
        std::atomic<int> offset{0},length{0},mask{0};
        std::array<std::atomic<int>,N> points{};
        std::array<std::array<std::atomic<unsigned short>,K>,N> dials{};
    };
    Tape tapes[8];
    struct Corner {std::atomic<bool> valid{false};std::atomic<float> value[K]{};} corners[4];
    std::atomic<bool> blend{false};
    std::array<std::atomic<float>,K> shown{};
    std::atomic<int> display{0},selected{0},writing{0};
    std::atomic<float> progress{0};
    int limit=N;bool rolling=false;
    int active=0,record=0,previous=0;
    double phase=0;
    float x=.5f,y=.5f;
    static float low(int j){return j<2?.25f:j==7?20.f:0.f;}
    static float high(int j){return j==0?2.f:j==1?4.f:j==2?.95f:j==7?1000.f:1.f;}
    void choose(int n){active=n;phase=0;selected.store(n);}
    void finish(){record=0;writing.store(0);phase=0;choose(0);}
    void start(int n,int mask=0,int bars=0){
        if(n<1||n>8)return;
        choose(0);rolling=bars==2||bars==4;limit=rolling?128*bars:N;
        progress.store(0);tapes[n-1].offset.store(0);record=n;writing.store(n);
        tapes[n-1].length.store(0);tapes[n-1].mask.store(mask);
    }
    float map(int j,float base)const{
        if(blend.load()){
            float sum=0;
            for(int i=0;i<4;i++){
                float w=(i%2?x:1-x)*(i>=2?y:1-y);
                sum+=w*(corners[i].valid.load()?corners[i].value[j].load():base);
            }
            base=sum;
        }
        if(active){
            auto& t=tapes[active-1];int n=t.length.load();
            if(n&&(t.mask.load()&(1<<j))){
                const int k=(t.offset.load()+int(phase))%n;
                const float f=float(phase-std::floor(phase));
                float a=t.dials[k][j].load(),b=t.dials[(k+1)%n][j].load();
                base=low(j)+(high(j)-low(j))*(a+f*(b-a))/65535.f;
            }
        }
        return base;
    }
    void capture(int j,float base){
        if(!record)return;
        auto& t=tapes[record-1];if(!(t.mask.load()&(1<<j)))return;
        t.dials[int(phase)%limit][j].store(static_cast<unsigned short>(std::clamp((base-low(j))/(high(j)-low(j)),0.f,1.f)*65535.f+.5f));
    }
    void tick(const Controls& c,double delta){
        if(previous!=c.take){previous=c.take;finish();choose(c.take);}
        float a=c.x,b=c.y;
        if(record){
            auto& t=tapes[record-1];int i=int(phase)%limit;
            t.points[i].store(int(a*4095)*4096+int(b*4095));
            if(t.length.load()<limit)t.length.store(i+1);
            else t.offset.store((i+1)%limit);
            phase+=delta;progress.store(float(phase/limit));
            if(phase>=limit){if(rolling)phase-=limit;else finish();}
        }else if(active){
            auto& t=tapes[active-1];int n=t.length.load();
            if(n){
                if(phase>=n)phase=std::fmod(phase,double(n));
                int v=t.points[(t.offset.load()+int(phase))%n].load();
                a=float(v/4096)/4095;b=float(v%4096)/4095;
                phase+=delta;progress.store(float(phase/n));
            }
        }
        x+=(a-x)*.12f;y+=(b-y)*.12f;
        display.store(int(x*4095)*4096+int(y*4095));
    }
};
