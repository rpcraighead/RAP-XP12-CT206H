#include "NavCycle.hpp"
#include <cassert>
#include <iostream>
#include <cstdlib>
int main(){
    using namespace navcycle;
    namespace fs=std::filesystem;
    char name[]="/tmp/rap-nav-XXXXXX";
    auto temp=mkdtemp(name);assert(temp);
    fs::path root(temp),base=root/"Resources/default data",custom=root/"Custom Data";
    fs::create_directories(base);fs::create_directories(custom);
    auto now=utc(2026,12,13);
    auto write=[](fs::path d,const char* cycle){
        for(auto file:{"earth_nav.dat","earth_fix.dat","earth_awy.dat"})
            std::ofstream(d/file)<<"I\n1200 Version - data cycle "<<cycle<<", build 1\n";
    };
    assert(inspect(root,now).warning);
    write(base,"2406");
    assert(!inspect(root,utc(2024,6,13)).warning);
    assert(!inspect(root,utc(2024,7,11)-1).warning);
    assert(inspect(root,utc(2024,7,11)).warning);
    assert(inspect(root,now).message=="Default 2406    EXPIRED    Rollover 2024-07-11 UTC");
    write(custom,"2613");
    assert(inspect(root,now).warning);
    assert(!inspect(root,utc(2026,12,24)).warning);
    write(custom,"2612");assert(!inspect(root,now).warning);
    assert(inspect(root,utc(2026,12,24)).warning);
    write(custom,"2613");
    assert(inspect(root,utc(2025,12,13)).message.find("FUTURE")!=std::string::npos);
    std::ofstream(custom/"earth_awy.dat")<<"I\n1200 Version - data cycle 2612, build 1\n";
    assert(inspect(root,now).message.find("Mixed")!=std::string::npos);
    fs::remove(custom/"earth_fix.dat");assert(inspect(root,now).warning);
    write(custom,"2699");assert(inspect(root,now).warning);
    write(custom,"2613");std::ofstream(custom/"earth_424.dat")<<"test";
    assert(inspect(root,now).warning);
    fs::remove_all(root);
    std::cout<<"Navigation cycle tests passed\n";
}
