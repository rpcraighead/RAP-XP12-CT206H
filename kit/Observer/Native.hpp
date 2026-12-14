#pragma once
#include <XPLMDataAccess.h>
#include <XPLMSound.h>
#include <cmath>
#include <filesystem>
namespace native {
static bool linked, powered, valid, rx, available, enabled=true, fm=true;
static int volume=60, memory=0;
static float signalLevel,bearing;
static int frequencies[]={121500000,121600000};
static int band=0;
static FMOD_CHANNEL* tone;
static short samples[12000];
static const char* radio[]={"com1","com2","nav1","nav2"};
static XPLMDataRef audio(int i){
 return XPLMFindDataRef((std::string("sim/cockpit2/radios/actuators/audio_selection_")+radio[i]+"_copilot").c_str());
}
static int flag(const char* name){
 auto r=XPLMFindDataRef(name);return r?XPLMGetDatai(r):0;
}
static float value(const char* name){
 auto r=XPLMFindDataRef(name);return r?XPLMGetDataf(r):0;
}
static void set(const char* name,int v){
 auto r=XPLMFindDataRef(name);if(r&&XPLMCanWriteDataRef(r)&&XPLMGetDatai(r)!=v)XPLMSetDatai(r,v);
}
#include "Gma.hpp"
static void silence(){
 if(tone){XPLMStopAudio(tone);tone=nullptr;}
}
static void init(){
 registerRoutes();
 char path[2048]={};XPLMGetPluginInfo(XPLMGetMyID(),nullptr,path,nullptr,nullptr);
 linked=std::filesystem::exists(std::filesystem::path(path).parent_path()/"observer-bridge");
 for(int i=0;i<12000;i++){
  double t=i/24000.;
  samples[i]=short(6500*sin(6.2831853*(1450*t-1000*t*t))*std::min(1.,std::min(t,.5-t)*70));
 }
}
static void tick(bool live){
 powered=flag("rap/capvsar/electrical_ready");
 gmaTick(live);
 if(live){silence();return;}
 available=flag("rap/capvsar/df_available");
 if(!linked&&available){
  set("cap/df/head_type",1);set("cap/df/active_freq_hz",frequencies[band]);
  set("cap/df/power",powered&&enabled);
 }
 valid=powered&&enabled&&available&&flag("rap/capvsar/bearing_valid");
 rx=powered&&enabled&&available&&flag("rap/capvsar/receiver_open");
 signalLevel=std::clamp(value("cap/df/signal"),0.f,1.f);
 bearing=value("cap/df/bearing_rel");
 if(!std::isfinite(bearing)||!std::isfinite(signalLevel)){valid=rx=false;signalLevel=0;}
 if(!routes[2]||!rx||!volume||flag("sim/time/paused")||linked){silence();return;}
 if(!tone)tone=XPLMPlayPCMOnBus(samples,sizeof(samples),FMOD_SOUND_FORMAT_PCM16,24000,1,1,xplm_AudioInterior,nullptr,nullptr);
 if(tone&&XPLMSetAudioVolume(tone,volume*.009f*signalLevel*value(volRef))!=FMOD_OK)silence();
 routes[3]=tone&&value(volRef)>0;
}
static void press(int x,int y,int delta=0){
 if(!powered)return;
 if(x>=4&&x<125){gmaPress(x,y,delta);return;}
 if(x>=133&&x<593&&y>=4&&y<464){
  if(delta)volume=std::clamp(volume+delta*2,0,100);
  else if(y>=380){
   if(x<250)volume=std::max(0,volume-5);
   else if(x<370)volume=std::min(100,volume+5);
   else if(!linked&&x<485)band^=1;
   else if(!linked)enabled=!enabled;
  }
 }else if(x>=133&&x<593&&y>=620&&y<715&&!delta){
  if(x<270)fm=!fm;else if(fm)memory^=1;
 }
}
static void rect(int x,int y,int w,int h,float a,float b,float c){
 XPLMSetGraphicsState(0,0,0,0,0,0,0);
 auto cull=glIsEnabled(GL_CULL_FACE);glDisable(GL_CULL_FACE);glColor3f(a,b,c);glRecti(x,H-y-h,x+w,H-y);if(cull)glEnable(GL_CULL_FACE);
}
static void text(int x,int y,const char* s,int scale=2,int color=0){
 float cols[][3]={{.85,.9,.86},{.37,1,.75},{1,.71,.24},{.61,1,.6}};
 glPushMatrix();glTranslatef(x,H-y,0);glScalef(scale,scale,1);
 XPLMDrawString(cols[color],0,0,const_cast<char*>(s),nullptr,xplmFont_Proportional);glPopMatrix();
}
static void lamps(bool live){
 for(int i=0;i<22;i++)if(usable(i)){
  bool lit=powered&&(live?lamp[i]:(testing()||lamp[i]));
  float c=lit?1.f:.065f;
  rect(16+55*(i%2),15+50*(i/2),36,24,c,c,c);
 }
}
static void draw(){
 rect(4,3,121,715,.09,.11,.13);rect(133,4,460,460,.08,.1,.11);rect(133,473,460,242,.09,.11,.13);
 text(185,49,"DIRECTION FINDER");
 text(171,518,"CAP    /    FM MEMORY");
 if(!powered)return;
 char line[80];
 if(enabled){
  rect(152,70,422,298,.04,.115,.06);
  snprintf(line,sizeof line,"%.3f MHz     %s",flag("cap/df/active_freq_hz")/1e6,rx?"RX":"");text(182,115,line,2,3);
  if(valid){
   auto deg=(int(std::round(bearing))%360+360)%360;
   snprintf(line,sizeof line,"%03d REL",deg);text(241,203,line,4,3);
   double a=bearing*3.14159265/180;
   for(int i=0;i<54;i++)rect(357+i*sin(a),266-i*cos(a),7,7,.65,1,.59);
   rect(354,263,12,12,.65,1,.59);
  }else text(181,216,available?"NO BEARING":"DF OFFLINE",3,3);
  snprintf(line,sizeof line,"SIG %02d%%      VOL %d",int(100*signalLevel),volume);text(181,349,line,2,3);
 }
 text(157,432,"VOL-");text(267,432,"VOL+");
 if(!linked){text(389,432,"FREQ");text(500,432,"PWR");}
 rect(149,535,428,80,.015,.025,.025);
 if(fm)text(163,588,memory?"002   CC2   141.000":"001   CC1   141.575",2,2);
 if(fm&&routes[0])text(485,518,routes[1]?"MIC":"MON",2,1);
 text(171,673,"PWR");text(290,673,"< PREV");text(446,673,"NEXT >");
}
}
