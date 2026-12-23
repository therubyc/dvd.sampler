// Additional Character processors. Offsets are in source seconds.
case 13: { // Scratch
    double period=.16-.13*c,u=std::fmod(std::abs(t),period)/period;
    wet=read(v,stage-1,index-c*s.rate*period*(1-std::cos(2*pi*u))*.45);break;}
case 14: // Laser
    wet=float(dry*std::sin(2*pi*(45*t+(.3+c*26)*(1-std::exp(-t*32)))));break;
case 15: { // Buffer
    double span=.007+.10*(1-c);
    wet=read(v,stage-1,v.first+std::abs(std::remainder(t,span*2))*s.rate);break;}
case 16: { // Skip
    double span=.022+.092*(1-c),k=std::floor(t/span);
    wet=read(v,stage-1,index-std::fmod(k,3.)*span*s.rate);break;}
case 17: { // Rot
    double h=std::sin(std::floor(t*610.)*31.73)*43758.54;
    wet=dry*float(1-.8*c*(h-std::floor(h)));break;}
case 18: // Melt
    wet=read(v,stage-1,v.first+s.rate*std::log1p(std::max(0.,t)*(1+12*c))/(1+12*c));break;
case 19: // Bleed
    wet=.68f*dry+.46f*read(v,stage-1,index-(.004+c*.082)*s.rate);break;
case 20: { // Error
    double q=std::pow(2.,std::round(3+7*(1-c)));
    // Do not normalise the residual to full scale. Quiet tails stay quiet.
    float error=float(std::round(dry*q)/q-dry);
    wet=.7f*dry+error*std::min(1.4f,6.f*std::abs(dry));break;}
case 21: { // Seek
    double span=.015+.08*(1-c),k=std::floor(std::max(0.,t)/span);
    wet=read(v,stage-1,v.first+std::fmod((t+span*std::fmod(k*7.,5.))*s.rate,std::max(1.,v.end-v.first)));break;}
case 22: // Ghost
    wet=read(v,stage-1,index+s.rate*(.008+c*.066))*.72f-dry*.38f;break;
case 23: { // Fragment
    double span=(.003+.041*(1-c))*s.rate;
    wet=read(v,stage-1,index+span-2*std::fmod(index-v.first,span));break;}
case 24: // Spindle
    wet=read(v,stage-1,index+s.rate*c*(.003*std::sin(19*t)+.00031*std::sin(102*t)));break;
case 25: // Layer
    wet=.58f*(dry+read(v,stage-1,v.first+(index-v.first)*std::exp2(c-1.)));break;
case 26: { // Rewrite
    double a=std::max(0.,t)*12;
    wet=float(std::tanh(dry*(1+5*c))/(1+c)*(.56+.44*std::cos(a*pi)));break;}
case 27: // Eject
    wet=float(read(v,stage-1,v.first+s.rate*(1-std::exp(-std::max(0.,t)*(4+c*24)))/(4+c*24))*std::exp(-std::max(0.,t)*(1+6*c)));break;
case 28: { // 12-bit clock
    double step=std::max(1.,s.rate/(26040.-c*19530.));
    float held=read(v,stage-1,v.first+std::floor((index-v.first)/step)*step);
    wet=float(std::round(std::tanh(held*1.35)*2048.)/2048.);break;}
