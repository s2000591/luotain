#pragma once
#include "Space.h"
struct Scene {
    static constexpr int count=7;
    inline static constexpr const char* names[]={"Hull","Descent","Storm","Signal","Bloom","Gas","Echo"};
    inline static constexpr std::array<double,count> defaults={.73,.65,.59,.56,.82,.71,.72};
    Space sky;
    double z=0,air=0,gale=0,bolt=0,phase=0,signal=0,side=0;
    void step(double t,double fs,const auto& p,double n) {
        z=p[1];
        air+=(n-air)*(3300-2930*z)/fs;
        gale+=(air-gale)*155/fs;
        if(n>1-(.34+2.7*z*z)/fs) {bolt=1;side=std::sin(72*t);}
        bolt-=bolt*(6-4*z)/fs;
        double u=std::fmod(t,7.27);
        signal=0;
        for(double start:{.81,1.18,2.4}) {
            double q=u-start;
            if(q>0 && q<.31) signal=std::pow(std::sin(tau*.5*q/.31),2);
        }
        phase+=tau*(923-370*z+18*std::sin(.45*t))/fs;
    }
    void voice(const auto& v,const auto& p,double t,double,double& l,double& r) {
        double a=v.phase,b=v.companion;
        double x=.5+.5*std::sin(.38*t+v.drift*5);
        double resonant=std::sin(a+(z+.16)*std::sin(2*b)+bolt*p[2]*.74);
        double ion=(1-z)*(.24*std::sin(3*b)+.19*std::sin(5*a+.6*std::sin(b)));
        double hull=p[0]*v.amp*((.23+.46*z)*resonant+(.26+.53*x)*ion+.16*std::sin(b));
        l+=hull*(1-v.pan);r+=hull*(1+v.pan);
    }
    void environment(const auto& p,double sampleRate,double t,double bass,double n,double,double& l,double& r,double env) {
        phaseBass+=tau*bass*(.98+.04*z)/sampleRate;
        double wind=p[5]*(.33+z)*(.77*air+1.6*gale);
        double storm=p[2]*bolt*(.24*n*std::pow(bolt,8)+.57*std::sin(phaseBass)+2*gale);
        double radio=p[3]*signal*(.21*std::sin(phase)+.055*n);
        double pan=.82*std::sin(.41*t);
        l+=env*(wind+storm*(1-side)+radio*(1-pan));
        r+=env*(wind+storm*(1+side)+radio*(1+pan));
    }
    double phaseBass=0;
    void space(double& l,double& r,double fs,const auto& p) {sky.run(l,r,fs,p[6],.68-.52*z,.8);}
};
