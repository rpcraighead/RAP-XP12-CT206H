#include "Condition.hpp"
#include <cassert>
#include <iostream>
using namespace rap;
int main(){
    Sample s;s.ground=true;s.brake=1;s.ambient=s.cht=-10;
    Model cold;
    cold.step(s,.1);
    assert(cold.torque<.8 && cold.delay>3);
    assert(cold.service(s,0));
    cold.step(s,.1);
    assert(cold.torque>.99 && cold.delay<.01);
    Model m;
    m.step(s,.1);
    s.running=true;s.rpm=850;s.mp=13;s.mix=1;
    for(int n=0;n<6000;n++)m.step(s,.1);
    assert(m.book.starts==1 && std::abs(m.book.plugs-.5)<.001 && m.power<.99);
    assert(!m.service(s,1));
    std::cout<<"Rich idle 600 s, fouling "<<m.book.plugs<<" power multiplier "<<m.power<<"\n";
    auto before=m.book.wear;
    s.rpm=2400;s.mp=26;s.mix=.85;s.cht=170;
    for(int n=0;n<1800;n++)m.step(s,.1);
    assert(m.book.plugs<.001);
    double normal=m.book.wear-before;
    before=m.book.wear;
    s.mp=41;
    for(int n=0;n<1800;n++)m.step(s,.1);
    assert(m.book.wear-before>normal*100 && m.book.stress>179.9);
    auto hours=m.book.hours;
    m.step(s,0);m.step(s,100);
    assert(m.book.hours==hours);
    std::string f="/tmp/rap-check-XXXXXX";
    auto fd=mkstemp(f.data());assert(fd>=0);close(fd);
    assert(m.book.save(f));
    Model loaded;assert(loaded.book.load(f));
    assert(loaded.book.hours==hours && loaded.book.wear==m.book.wear && loaded.book.starts==1);
    std::ofstream(f)<<"RAP2 invalid";
    assert(!loaded.book.load(f) && loaded.book.hours==hours);
    std::remove(f.c_str());
    s.running=false;s.rpm=0;s.ground=false;
    assert(!m.service(s,2));s.ground=true;s.speed=4;assert(!m.service(s,2));
    s.speed=0;s.brake=0;assert(!m.service(s,2));
    s.brake=1;s.cranking=true;assert(!m.service(s,2));s.cranking=false;
    m.book.plugs=.8;
    assert(m.service(s,1)&&m.book.plugs==0&&m.book.wear>0);
    assert(m.service(s,2)&&m.book.wear==0&&m.book.since==0&&m.book.hours==hours);
    std::cout<<"Cold start, preheat, stress, clearing, save/load, service locks and overhaul passed\n";
}
