// Included in namespace native. Indices run across each row of the GMA 1347.
static constexpr int rowY[]={92,185,277,370,462,555,647,740,832,925,1021};
static bool usable(int k){
 return k>=0&&k<22&&k!=6&&k!=8&&k!=12&&k!=14&&k!=17&&k!=19;
}
static int keyAt(int x,int y){
 if(x<4||x>=125||y<16||y>550)return -1;
 int k=2*int(std::round((y-40)/48.45))+(x>=65);
 return usable(k)?k:-1;
}
static Click linkedHit(int x,int y,int op){
 int k=keyAt(x,y);
 if(k>=0&&op==1)return {1155+(k%2?89:32),100+rowY[k/2]*715/1422,op};
 if(y>=567&&y<651)return {1215+(op==1?0:17),711,op};
 if(y>=651&&y<716&&op==1)return {1215,772,op};
 return {};
}
static bool lamp[22],started,wasOn,sqMode,restoreAfterTest;
static int mic=1,sq=50;
static float testEnd;
static constexpr const char* volRef="sim/operation/sound/radio_copilot_audio_panel_volume_ratio";
static constexpr const char* txRef="sim/cockpit2/radios/actuators/audio_com_selection_man_copilot";
static constexpr const char* mkrRef="sim/cockpit2/radios/actuators/audio_marker_enabled_copilot";
static int routes[6];
static XPLMDataRef handles[6];
static int readRoute(void*p){return *static_cast<int*>(p);}
static void registerRoutes(){
 const char* names[]={"rap/mo/com3_audio","rap/mo/com3_mic","rap/mo/aux","rap/mo/df_audio","rap/mo/ics","rap/mo/live"};
 for(int i=0;i<6;i++)handles[i]=XPLMRegisterDataAccessor(names[i],xplmType_Int,0,readRoute,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,routes+i,nullptr);
}
static void unregisterRoutes(){for(auto h:handles)if(h)XPLMUnregisterDataAccessor(h);}
static void route(bool on,bool live){
 routes[0]=on&&lamp[5];routes[1]=on&&lamp[4];routes[2]=on&&lamp[16];
 routes[3]=0;routes[4]=on?lamp[20]+2*lamp[21]:0;routes[5]=live;
}
static void command(const char* name){if(auto c=XPLMFindCommand(name))XPLMCommandOnce(c);}
static void monitor(int i,bool on){
 auto r=audio(i);if(r&&XPLMCanWriteDataRef(r))XPLMSetDatai(r,on);
}
static void transmit(int i){
 // XP has two aviation transmitters. CAP FM selection stays on the mission bus.
 if(i<2){
  set(txRef,6+i);
  monitor(i,true);
 }
 lamp[0]=lamp[2]=lamp[4]=false;
 mic=i;lamp[i*2]=lamp[i*2+1]=true;
}
static constexpr int monitors[]={1,3,13,15};
static bool testing(){return powered&&XPLMGetElapsedTime()<testEnd;}
static void gmaTick(bool live){
 if(live){started=false;wasOn=false;route(powered&&!(lamp[0]&&lamp[2]),true);return;}
 if(!started){
  started=true;mic=flag(txRef)==6?0:1;
  for(int i=0;i<4;i++)if(auto r=audio(i))lamp[monitors[i]]=XPLMGetDatai(r);
  lamp[10]=flag(mkrRef);
 }
 if(powered&&!wasOn){
  testEnd=XPLMGetElapsedTime()+2;
  restoreAfterTest=true;
 }else if(powered&&restoreAfterTest){
  if(testing()){route(false,false);return;}
  restoreAfterTest=false;
  // The simulator resets receiver bits while the avionics bus is starting.
  transmit(mic);
  for(int i=0;i<4;i++)monitor(i,lamp[monitors[i]]);
  set(mkrRef,lamp[10]);
 }else if(!powered&&wasOn){
  set(txRef,7);for(int i=0;i<4;i++)monitor(i,i==1);
  set(mkrRef,0);
 }else if(powered){
  int tx=flag(txRef)-6;
  if(mic!=2&&tx>=0&&tx<2&&tx!=mic)transmit(tx);
  for(int i=0;i<4;i++)if(auto r=audio(i))lamp[monitors[i]]=XPLMGetDatai(r);
  if(mic<2&&!lamp[mic*2+1]){monitor(mic,true);lamp[mic*2+1]=true;}
 }
 wasOn=powered;route(powered&&!testing(),false);
}
static void gmaPress(int x,int y,int delta){
 if(testing()||restoreAfterTest)return;
 if(y>=651&&y<716&&!delta){command("sim/GPS/G1000_display_reversion");return;}
 if(y>=567&&y<651){
  if(!delta){if(lamp[18])sqMode=!sqMode;}
  else if(sqMode)sq=std::clamp(sq+delta*2,0,100);
  else if(auto r=XPLMFindDataRef(volRef))XPLMSetDataf(r,std::clamp(value(volRef)+.025f*delta,0.f,1.f));
  return;
 }
 int k=keyAt(x,y);
 if(delta||k<0||k==mic*2+1)return;
 if(k==0||k==2||k==4){transmit(k/2);return;}
 lamp[k]=!lamp[k];
 for(int i=0;i<4;i++)if(k==monitors[i])monitor(i,lamp[k]);
 if(k==10)set(mkrRef,lamp[k]);
 if(k==18&&!lamp[k])sqMode=false;
}
