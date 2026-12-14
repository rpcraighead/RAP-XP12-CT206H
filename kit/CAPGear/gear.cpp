#include <XPLMPlugin.h>
#include <XPLMDataAccess.h>
#include <cstring>
#include <string_view>
static XPLMDataRef pathRef,hideRef;
static int cap(void*){
 char path[2048]={};
 if(!pathRef)return 0;
 XPLMGetDatab(pathRef,path,0,sizeof(path)-1);
 std::string_view s(path);
 while(!s.empty()&&s.back()=='/')s.remove_suffix(1);
 return s.substr(s.rfind('/')+1)=="Civil Air Patrol N429CP";
}
static float value(void*){return float(cap(nullptr));}

// Display correction only. Apply separately to each loaded wheel on the CAP paint.
#include <algorithm>
#include <string>
static int gearNumber[3]={0,1,2};
static XPLMDataRef compression,shiftRef[3];
static float shift(void *ref){
 if(!compression || !cap(nullptr))return 0;
 int i=*static_cast<int*>(ref);
 float deflection=0;
 if(XPLMGetDatavf(compression,&deflection,i,1)!=1 || !(deflection>0))return 0;
 const float height=i?0.04f:0.02f;
 const float travel=i?0.04f:0.018f;
 return height*std::min(1.f,deflection/travel);
}
PLUGIN_API int XPluginStart(char*n,char*s,char*d){
 strcpy(n,"CAP 206 exposed wheels");strcpy(s,"rap.ct206h.capgear");strcpy(d,"Wheel fairings and ground contact for the CAP N429CP paint.");
 pathRef=XPLMFindDataRef("sim/aircraft/view/acf_livery_path");
 compression=XPLMFindDataRef("sim/flightmodel2/gear/tire_vertical_deflection_mtr");
 if(!pathRef || !compression)return 0;
 hideRef=XPLMRegisterDataAccessor("rap/ct206h/cap_bare_wheels",xplmType_Int|xplmType_Float,0,cap,nullptr,value,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr);
 for(int i=0;i<3;i++){
  std::string name="rap/ct206h/gear_lift_m_"+std::to_string(i);
  shiftRef[i]=XPLMRegisterDataAccessor(name.c_str(),xplmType_Float,0,nullptr,nullptr,shift,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,&gearNumber[i],nullptr);
 }
 return hideRef&&shiftRef[0]&&shiftRef[1]&&shiftRef[2];
}
PLUGIN_API int XPluginEnable(){return 1;}
PLUGIN_API void XPluginDisable(){}
PLUGIN_API void XPluginStop(){
 for(auto r:shiftRef)if(r)XPLMUnregisterDataAccessor(r);
 if(hideRef)XPLMUnregisterDataAccessor(hideRef);
}
PLUGIN_API void XPluginReceiveMessage(XPLMPluginID,int,void*){}
