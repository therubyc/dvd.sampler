#pragma once
// Included in namespace md. No heap work or locks in the voice renderer.
struct Timbre {
    int style=0,mode=1,gate=1;
    float wear=.2f,input=0,cut=8000,drive=.34f,sweep=1.2f,fall=95,
          attack=.6f,decay=260,sustain=.28f,release=95,chance=0,shortMs=70,edge=9,filterAttack=.2f,filterSustain=0,filterRelease=75,routing=1;
};
struct Contour {
    float amp=0,coeff=0,dec=0,sus=0,rel=0,normal=0;
    int attackLeft=0,releaseLeft=-1,gateAt=-1,shortAt=-1;
    bool enabled=false,byNote=false;
    static float pole(double n){return float(1-std::exp(-6./std::max(1.,n)));}
    void start(const Timbre& a,double sr,double seconds,bool held,bool keyed,float roll,float length){
        const double ms=sr*.001;
        enabled=a.gate!=0;byNote=a.gate==2&&keyed;
        attackLeft=std::max(1,int(ms*a.attack));coeff=pole(attackLeft);
        dec=pole(ms*a.decay*length);sus=a.sustain;normal=float(ms*a.release);
        if(!byNote&&!held)gateAt=std::max(1,int(sr*seconds));
        if(roll<a.chance)shortAt=int(ms*a.shortMs);
    }
    void off(int frames){
        frames=std::max(1,frames);
        if(releaseLeft>=0&&releaseLeft<=frames)return;
        releaseLeft=frames;rel=pole(frames);
    }
    float advance(int age,int edge){
        if(age==shortAt)off(edge);
        if(enabled&&age==gateAt)off(int(normal));
        if(releaseLeft>=0){
            amp*=1-rel;
            if(releaseLeft>0)--releaseLeft;
        }else if(!enabled)amp=1;
        else if(attackLeft>0){amp+=(1-amp)*coeff;--attackLeft;}
        else amp+=(sus-amp)*dec;
        return amp;
    }
};
struct ColourVoice {
    float held=0,z=0,prev=0,feedback=0,phase=1,pre=1,wear=0,slow=0;
    float bp=0,lp=0,last=0,top=0,hat=0,g=0,k=1,amount=1;
    float dg=0,dk=0,da=0,mix=1,high=0,weight[6]{},trim=0;
    int tick=0;
    static float soft(float x){return x/std::sqrt(1.f+x*x);}
    void start(const Timbre& a,double sr){
        wear=a.wear;pre=std::exp2(a.input/6.0206f);
        mix=a.routing;
        if(a.mode<6)weight[a.mode]=1;
    }
    double wobble(int style,double t)const{
        if(style!=5&&style!=7)return 1;
        return 1+(style==7?.015:.006)*wear*(std::sin(12*t)+.25*std::sin(74*t));
    }
    float convert(float x,const Timbre& a,double sr,int age){
        if((age&31)==0){
            float smooth=float(1-std::exp(-32./(.01*sr)));
            wear+=smooth*(a.wear-wear);pre+=smooth*(std::exp2(a.input/6.0206f)-pre);
        }
        const int model=a.style;
        float delta=x-prev;prev=x;
        x*=pre;
        if(!model&&pre==1)return x;
        if(model==0)return x/std::sqrt(1+x*x*std::max(0.f,pre-1)*.12f);
        const float u=wear;
        float hz=44100,bits=32768,cutoff=16000;
        switch(model){
            case 1: hz=26040*(1-.5f*u);bits=2048;cutoff=10400-6000*u;break;
            case 2: hz=40000-8500*u;bits=2048;cutoff=15400-4800*u;x+=delta*(.35f+.5f*u);break;
            case 3: hz=30000-12500*u;bits=2048;cutoff=6900-3800*u;x+=slow*.22f;break;
            case 4: hz=22050-14500*u;bits=128;cutoff=8200-5200*u;break;
            case 5: hz=40000-13500*u;cutoff=10700-6700*u;x=1.3f*soft(x*(1+u));break;
            case 6: hz=44100-9000*u;cutoff=18500-3900*u;x+=delta*.44f;break;
            case 7: hz=32000-9000*u;cutoff=6000-3300*u;x+=feedback*(.17f+.47f*u);break;
            case 8: hz=18100-11900*u;bits=512;cutoff=8700-5000*u;break;
        }
        phase+=float(std::min(1.,hz/sr));
        if(phase>=1||age==0){
            phase-=std::floor(phase);
            if(model!=8||((age*73u+17u)%101u)>u*48)
                held=std::round(soft(x*(.72f+u*.44f))*bits)/bits*1.35f;
        }
        if(model==6)held=.65f*held+.35f*x;
        if((age&31)==0)trim=float(1-std::exp(-6.283185*cutoff/sr));
        z+=trim*(held-z);slow+=float(900/sr)*(z-slow);feedback=z;
        return z;
    }
    // Trapezoidal SVF at 2x. Solve the monotone cubic band damping
    // b*(1+g*(g+k))+g*d*b^3=rhs by two Newton corrections.
    float filter(float x,const Timbre& a,const Controls& c,double sr,float y,float shape=1){
        const float dry=x;
        if((tick&7)==0){
            float base=20*std::exp2(c.base*9.81378f);
            float cap=base*std::exp2(10*std::clamp(c.width+(y-.5f)*1.5f,0.f,1.f));
            float hz=std::clamp(std::min(cap,a.cut*std::exp2(a.sweep*shape)),18.f,float(sr*.44));
            float next=float(std::tan(3.14159265*hz/(2*sr)));
            float damp=2*std::exp2(-5.32193f*c.q);
            float gain=1+6*a.drive;
            float m=tick==0?1.f:float(1-std::exp(-8/(.003*sr)));
            if(!tick){g=next;k=damp;amount=gain;}
            dg=(next-g)*m/8;dk=(damp-k)*m/8;da=(gain-amount)*m/8;
            high+=m*((c.base>0?float(1-std::exp(-6.283185*base/sr)):0)-high);
            for(int j=0;j<6;++j)weight[j]+=m*((a.mode==j?1.f:0.f)-weight[j]);
            mix+=m*(a.routing-mix);
        }
        ++tick;g+=dg;k+=dk;amount+=da;
        top+=high*(x-top);
        x-=std::min(1.f,high*float(sr*.009))*top;
        float sum=0;
        for(int i=0;i<2;++i){
            float in=i?x:(x+last)*.5f;
            float aIn=soft(in*amount);
            float rhs=bp+g*(aIn-lp),den=1+g*(k+g),non=g*(amount-1)*.095f;
            float b=rhs/den;
            for(int n=0;n<2;++n){
                float term=non*b*b;
                b-=(b*(den+term)-rhs)/(den+3*term);
            }
            float l=lp+g*b,h=aIn-l-k*b;
            bp=2*b-bp;lp=2*l-lp;
            float low=(g*aIn+hat)/(1+g);hat=2*low-hat;
            float v=weight[1]*l+weight[2]*b+weight[3]*h+weight[4]*low+weight[5]*(aIn-low);
            sum+=soft(v*.85f)*1.18f/std::sqrt(amount);
        }
        last=x;
        return dry+mix*((dry*weight[0]+.5f*sum)-dry);
    }
};
