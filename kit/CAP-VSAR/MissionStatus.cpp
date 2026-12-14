#include <XPLMPlugin.h>
#include <XPLMDataAccess.h>
#include <XPLMProcessing.h>
#include <cstdio>
#include <cstring>
static int df_available, electrical_ready, df_powered, bearing_valid, receiver_open;
static float bus_volts;
static XPLMDataRef handles[6]{};
static int readi(void*p){return *static_cast<int*>(p);}
static float readf(void*p){return *static_cast<float*>(p);}
static float tick(float,float,int,void*){
 auto valid=XPLMFindDataRef("cap/df/valid");
 auto power=XPLMFindDataRef("cap/df/power");
 auto scenario=XPLMFindDataRef("cap/scenario/active");
 auto rx=XPLMFindDataRef("cap/df/rx_open");
 auto bus=XPLMFindDataRef("sim/cockpit2/electrical/bus_volts");
 auto master=XPLMFindDataRef("sim/cockpit2/switches/avionics_power_on");
 bus_volts=0;
 if(bus)XPLMGetDatavf(bus,&bus_volts,0,1);
 electrical_ready=master && XPLMGetDatai(master) && bus_volts>=10.f;
 df_available=valid && power && scenario;
 // Air Manager owns the master and breakers. Never write over its panel inputs.
 df_powered=electrical_ready && df_available && XPLMGetDatai(power);
 bool active=df_powered && XPLMGetDatai(scenario);
 bearing_valid=active && XPLMGetDatai(valid);
 receiver_open=active && rx && XPLMGetDatai(rx);
 return .25f;
}
PLUGIN_API int XPluginStart(char*n,char*s,char*d){
 strcpy(n,"RAP CAP-VSAR status");strcpy(s,"rap.ct206h.capvsar.status");strcpy(d,"Aircraft mission interface discovery and electrical monitoring");
 const char*names[]={"rap/capvsar/df_available","rap/capvsar/electrical_ready","rap/capvsar/df_powered","rap/capvsar/bearing_valid","rap/capvsar/receiver_open"};
 int*values[]={&df_available,&electrical_ready,&df_powered,&bearing_valid,&receiver_open};
 for(int i=0;i<5;i++)handles[i]=XPLMRegisterDataAccessor(names[i],xplmType_Int,0,readi,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,values[i],nullptr);
 handles[5]=XPLMRegisterDataAccessor("rap/capvsar/bus_volts",xplmType_Float,0,nullptr,nullptr,readf,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,&bus_volts,nullptr);
 return 1;
}
PLUGIN_API void XPluginStop(){for(auto h:handles)if(h)XPLMUnregisterDataAccessor(h);}
PLUGIN_API int XPluginEnable(){XPLMRegisterFlightLoopCallback(tick,.25f,nullptr);return 1;}
PLUGIN_API void XPluginDisable(){XPLMUnregisterFlightLoopCallback(tick,nullptr);}
PLUGIN_API void XPluginReceiveMessage(XPLMPluginID,int,void*){}
