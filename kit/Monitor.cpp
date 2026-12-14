#include "NavCycle.hpp"
// RAP XP12 • CT206H. Engine condition, service and preflight.
// Build against Laminar's X-Plane SDK. No private plugin APIs or network I/O.
#include "Condition.hpp"
#include <XPLMDisplay.h>
#include <XPLMGraphics.h>
#include <XPLMPlanes.h>
#include <XPLMPlugin.h>
#include <XPLMProcessing.h>
#include <XPLMMenus.h>
#include <XPLMDataAccess.h>
#include <XPLMUtilities.h>
#include <cstdio>
#include <cmath>
#include <cstring>
#include <algorithm>

namespace {
XPLMMenuID menu;
XPLMFlightLoopID flightLoop{};
XPLMDataRef seconds, rpmRef, mpRef, chtRef, flowRef, replay, paused, tas, total;
struct History {
    double running=0, fuel=0, over=0;
    float peak=0, maxMP=0, maxRPM=0;
} history;
float last=-1, priorCHT=0, trend=0;
int resetToken;
float engine(XPLMDataRef ref) {
    float value=0;
    XPLMGetDatavf(ref,&value,0,1);
    return value;
}
#include "Panel.hpp"
#include "Avionics.hpp"
#include "Guidance.hpp"
template<typename... Args> void line(int index,const char* fmt,Args... args) {
    char buf[180];
    snprintf(buf,sizeof buf,fmt,args...);
    XPLMSetMenuItemName(menu,index,buf,0);
}
void reset(void*,void* item) {
    if(item==&openToken)openBoard();
    if(item==&resetToken) {history={}; last=-1; trend=0;}
}
float update(float,float,int,void*) {
    flightdeck::updateRadio();
    float now=XPLMGetDataf(seconds);
    guidance::tick(now);
    float dt=now-last;
    tick(last>=0?dt:0);
    float cht=engine(chtRef)*1.8f+32;
    float rpm=engine(rpmRef)*9.54929659f;
    float mp=engine(mpRef);
    // Estimate from mass assuming 6 lb per US gal. Track only forward sim time.
    double gph=std::max(0.0,engine(flowRef)*3600.0/(6*0.45359237));
    if(last>=0 && dt>0 && dt<5 && !XPLMGetDatai(paused) && !XPLMGetDatai(replay)) {
        trend+=(60*(cht-priorCHT)/dt-trend)*(1-std::exp(-dt/15));
        if(rpm>400 && gph>0) {
            history.running+=dt;
            history.fuel+=gph*dt/3600;
            history.peak=std::max(history.peak,cht);
            history.maxMP=std::max(history.maxMP,mp);
            history.maxRPM=std::max(history.maxRPM,rpm);
            if(cht>500 || mp>39 || rpm>2500)history.over+=dt;
        }
    } else trend=0;
    last=now;
    priorCHT=cht;
    line(0,"Engine   %.0f RPM   /   %.1f inHg   /   %.1f US gal/h",rpm,mp,gph);
    line(1,"CHT   %.0f F   /   trend %+.0f F/min",cht,trend);
    line(2,"Airframe   %.0f lb   /   %.1f KTAS",XPLMGetDataf(total)*2.20462262,XPLMGetDataf(tas)*1.943844);
    line(3,"Run time   %.1f min   /   fuel used %.2f US gal",history.running/60,history.fuel);
    line(4,"Peaks   %.0f RPM   /   %.1f inHg   /   %.0f F",history.maxRPM,history.maxMP,history.peak);
    line(5,"Time above modeled limits   %.1f sec",history.over);
    return -1;
}
}
PLUGIN_API int XPluginStart(char*n,char*s,char*d) {
    strcpy(n,"RAP - XP12");strcpy(s,"rap.ct206h.xp12.monitor");
    strcpy(d,"CT206H engine trends and independent native avionics controls");
    return 1;
}
PLUGIN_API int XPluginEnable() {
    seconds=XPLMFindDataRef("sim/time/total_flight_time_sec");
    paused=XPLMFindDataRef("sim/time/paused");
    replay=XPLMFindDataRef("sim/time/is_in_replay");
    rpmRef=XPLMFindDataRef("sim/flightmodel/engine/ENGN_tacrad");
    mpRef=XPLMFindDataRef("sim/flightmodel/engine/ENGN_MPR");
    chtRef=XPLMFindDataRef("sim/flightmodel2/engines/CHT_deg_cel");
    flowRef=XPLMFindDataRef("sim/flightmodel/engine/ENGN_FF_");
    tas=XPLMFindDataRef("sim/flightmodel/position/true_airspeed");
    total=XPLMFindDataRef("sim/flightmodel/weight/m_total");
    if(!seconds||!paused||!replay||!rpmRef||!mpRef||!chtRef||!flowRef||!tas||!total)return 0;
    if(!initModel())return 0;
    XPLMCreateFlightLoop_t loop{};
    loop.structSize=sizeof(loop);
    loop.phase=xplm_FlightLoop_Phase_BeforeFlightModel;
    loop.callbackFunc=update;
    flightLoop=XPLMCreateFlightLoop(&loop);
    if(!flightLoop)return 0;
    auto parent=XPLMFindPluginsMenu();
    int i=XPLMAppendMenuItem(parent,"RAP - XP12",nullptr,0);
    menuIndex=i;
    menu=XPLMCreateMenu("RAP - XP12",parent,i,reset,nullptr);
    for(int j=0;j<6;j++) XPLMAppendMenuItem(menu,"Measuring...",nullptr,0);
    XPLMAppendMenuSeparator(menu);
    XPLMAppendMenuItem(menu,"Preflight and maintenance...",&openToken,0);
    XPLMAppendMenuItem(menu,"Reset session peaks and totals",&resetToken,0);
    for(auto name:{"sim/GPS/g1000n1_popup","sim/GPS/g1000n3_popup"}) {
        auto command=XPLMFindCommand(name);
        if(command)XPLMAppendMenuItemWithCommand(menu,strstr(name,"n1")?"Toggle native PFD":"Toggle native MFD",command);
    }
    flightdeck::init();
    guidance::init();
    last=-1;
    XPLMScheduleFlightLoop(flightLoop,-1,1);
    return 1;
}
PLUGIN_API void XPluginDisable(){
    if(!flightLoop)return;
    XPLMDestroyFlightLoop(flightLoop);
    flightLoop=nullptr;
    guidance::shutdown();
    flightdeck::shutdown();
    save();torque.release();delay.release();power.release();
    if(board){XPLMDestroyWindow(board);board=nullptr;}
    if(menu){XPLMDestroyMenu(menu);XPLMRemoveMenuItem(XPLMFindPluginsMenu(),menuIndex);}
    menu=nullptr;
}
PLUGIN_API void XPluginStop(){}
PLUGIN_API void XPluginReceiveMessage(XPLMPluginID,int,void*){}
