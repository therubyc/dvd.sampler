#pragma once
#include <cmath>
#include <algorithm>
namespace md {
struct Fill {
    bool active=false, audition=false;
    int bars=4, shape=0;
    double length=.25, bar=0, increment=0;
    double phase(int frame) const {
        const double pos=bar+frame*increment;
        return pos-bars*std::floor(pos/bars);
    }
    float value(int frame) const {
        if(audition) return 1;
        if(!active) return 0;
        const double t=1+(phase(frame)-bars)/length;
        if(t<0) return 0;
        switch(shape){
            case 1:return 1;
            case 2:return float(1-t);
            case 3:return float(1-std::abs(2*t-1));
            case 4:return float(1-std::fmod(t*4,1.));
            default:return float(t);
        }
    }
};
}
