#pragma once
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <string>
#include <filesystem>
#include <unistd.h>

namespace rap {
inline double unit(double x){return std::clamp(x,0.,1.);}
struct Sample {
    double rpm=0,mp=0,cht=15,mix=0,ambient=15,speed=0,brake=0;
    bool ground=false,running=false,cranking=false;
    bool stopped()const{return ground && speed<.3 && !running && !cranking && rpm<5;}
    bool parked()const{return stopped() && brake>.8;}
};
struct Record {
    double hours=0,since=0,wear=0,plugs=0,stress=0;
    unsigned starts=0,cleanings=0,rebuilds=0;
    bool load(const std::string& path) {
        Record r;std::ifstream f(path);std::string tag,extra;
        if(!(f>>tag>>r.hours>>r.since>>r.wear>>r.plugs>>r.stress>>r.starts>>r.cleanings>>r.rebuilds)
            ||tag!="RAP2"||f>>extra||!std::isfinite(r.hours)||!std::isfinite(r.stress)
            ||r.since<0||r.hours<r.since||r.stress<0||r.wear<0||r.wear>1||r.plugs<0||r.plugs>1)return false;
        *this=r;return true;
    }
    bool save(const std::string& path)const{
        auto tmp=path+".XXXXXX";
        int fd=mkstemp(tmp.data());
        if(fd<0)return false;
        close(fd);
        std::ofstream f(tmp);
        f<<"RAP2 "<<std::setprecision(17)<<hours<<" "<<since<<" "<<wear<<" "<<plugs<<" "
         <<stress<<" "<<starts<<" "<<cleanings<<" "<<rebuilds<<"\n";
        f.close();
        if(f && std::rename(tmp.c_str(),path.c_str())==0)return true;
        std::remove(tmp.c_str());return false;
    }
};
struct Model {
    Record book;
    double heat=0,phase=0,torque=1,delay=0,power=1;
    bool armed=false,dirty=false;
    double cold(const Sample&s)const{
        return unit((45-std::max(s.ambient,s.cht))/60.)*(1-heat);
    }
    void resetTransient(){heat=phase=delay=0;torque=power=1;armed=false;}
    bool service(const Sample&s,int action){
        if(!s.parked())return false;
        if(action==0){heat=1;return true;}
        if(action==1){book.plugs=0;book.cleanings++;}
        else if(action==2){book.wear=book.plugs=book.since=0;book.rebuilds++;}
        else return false;
        dirty=true;return true;
    }
    void step(const Sample&s,double dt){
        if(dt<=0||dt>5)return;
        heat=std::max(0.,heat-dt/900.);
        if(s.stopped())armed=true;
        double chill=cold(s);
        if(s.running && s.rpm>400){
            if(armed){
                book.starts++;book.wear=unit(book.wear+.000001+.000012*chill);
                armed=false;
            }
            double stress=std::max({0.,(s.cht*1.8+32-500)/25,(s.rpm-2500)/150,(s.mp-39)/2});
            if(stress>0)book.stress+=dt;
            book.hours+=dt/3600;book.since+=dt/3600;
            // Gameplay assumptions, not measured wear rates.
            book.wear=unit(book.wear+dt*(1./7200000+std::min(stress,4.)/36000
                                  +chill*unit((s.mp-23)/10)/180000));
            double deposit=unit((1250-s.rpm)/400)*unit((s.mix-.72)/.24);
            double burn=unit((s.rpm-1350)/450)*unit((s.cht-90)/50)*unit((.98-s.mix)/.12);
            book.plugs=unit(book.plugs+dt*(deposit/1200-burn/360));
            dirty=true;
        }
        bool starting=s.ground && s.speed<2 && s.rpm<450 && !s.running;
        torque=starting?1-.27*chill-.16*book.plugs:1;
        delay=starting?3.5*chill+3*book.plugs:0;
        phase=std::fmod(phase+dt*12.4,6.2831853);
        double rough=unit((book.plugs-.18)/.82);
        power=1-.08*book.wear-rough*(.045+.075*unit((1450-s.rpm)/550)*(.5+.5*std::sin(phase)));
    }
};
}
