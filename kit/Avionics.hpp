// Included once in Monitor.cpp. No interception of native G1000 inputs.
namespace flightdeck {
XPLMWindowID window{};
XPLMAvionicsID screens[2]{};
XPLMDataRef master,backup,active,standby,source,servo,fd,adjust,lights[3];
XPLMCommandRef openCmd,swapCmd,flip,pop[2];
navcycle::Status data;
int lastMaster=-1;
int wasActive=0,wasStandby=0;
float deadline=0;
bool requested=false,checking=false;
const char* result="Ready";
int read(XPLMDataRef r){return r?XPLMGetDatai(r):-1;}
const char* yes(int v){return v<0?"?":v?"ON":"OFF";}
void request(){
    if(requested||checking)return;
    if(blocked()){result="Unavailable in pause or replay";return;}
    if(!flip||!active||!standby){result="Command or radio data unavailable";return;}
    if(read(master)==0){result="Avionics master off";return;}
    requested=true;
}
void updateRadio(){
    const int state=read(master);
    if(state!=lastMaster){
        lastMaster=state;
        if(!checking)result=state==0?"Avionics master off":"Ready";
    }
    if(requested){
        requested=false;
        if(blocked()||read(master)==0){result="Cancelled before transfer";return;}
        wasActive=read(active);wasStandby=read(standby);
        if(wasActive<=0||wasStandby<=0||wasActive==wasStandby){result="Check active and standby frequencies";return;}
        checking=true;deadline=XPLMGetElapsedTime()+.65f;
        result="Checking transfer";
        XPLMCommandOnce(flip);
    }
    if(checking){
        if(read(active)==wasStandby&&read(standby)==wasActive){
            result="Transfer confirmed";checking=false;
        }else if(XPLMGetElapsedTime()>=deadline){
            result="Unconfirmed. Check radio. No retry.";checking=false;
        }
    }
}
void drawPanel(XPLMWindowID id,void*){
    int l,t,r,b;XPLMGetWindowGeometry(id,&l,&t,&r,&b);
    auto plugin=XPLMFindPluginBySignature("1-sim SASLCarenado");
    bool loaded=plugin!=XPLM_NO_PLUGIN_ID&&XPLMIsPluginEnabled(plugin);
    label(l+20,t-26,amber,"STATIONAIR    /    G1000                              RAP   1.0 RC1");
    label(l+20,t-52,white,"Avionics master   %s      Carenado SASL   %s",yes(read(master)),loaded?"Enabled":"Check plugin");
    int rev[2]={-1,-1};if(backup)XPLMGetDatavi(backup,rev,0,2);
    for(int i=0;i<2;i++){
        int y=t-83-i*26;
        auto h=screens[i];
        const char* name=i?"MFD":"PFD";
        if(!h||!XPLMIsAvionicsBound(h)){label(l+20,y,amber,"%s    Device unavailable",name);continue;}
        auto volts=XPLMGetAvionicsBusVoltsRatio(h),bright=XPLMGetAvionicsBrightnessRheo(h);
        label(l+20,y,(volts<.1f||bright<.01f)?amber:white,"%s     Bus %3.0f%%      Brightness %3.0f%%      Backup %s",name,100*volts,100*bright,yes(rev[i]));
    }
    if(read(master)==0)
        label(l+20,t-135,amber,"Master off. Bus voltage alone does not power the MFD.");
    else {
    int c=read(source);const char* names[]={"NAV1","NAV2","GPS1","GPS2"};
    label(l+20,t-138,white,"CDI   %s        Flight director   %s        Servos   %s",c>=0&&c<4?names[c]:"?",yes(read(fd)),yes(read(servo)));
    }
    label(l+20,t-168,mint,"[ Native PFD ]");
    label(l+190,t-168,mint,"[ Native MFD ]");
    label(l+20,t-207,amber,"NAVIGATION    /    FILE HEADERS");
    label(l+20,t-231,data.warning?amber:white,"%s",data.message.c_str());
    label(l+20,t-255,white,"Check the native MFD at startup. The 3D dates can differ.");
    label(l+20,t-293,amber,"COM1    /    MHz");
    if(active&&standby)label(l+20,t-318,white,"Active   %.3f        Standby   %.3f",read(active)/1000.,read(standby)/1000.);
    label(l+20,t-345,mint,"[ Swap COM1 ]");label(l+161,t-345,white,"%s",result);
    label(l+20,t-383,amber,"INSTRUMENTS    /    LIGHT OUTPUT");
    if(adjust)label(l+20,t-407,white,"Standby pitch reference   %+.1f deg",XPLMGetDataf(adjust));
    float pct[3]{};
    for(int i=0;i<3;i++){
        float values[16]{};
        int n=lights[i]?XPLMGetDatavf(lights[i],values,0,16):0;
        pct[i]=n>0?100*(*std::max_element(values,values+n)):-1;
    }
    if(pct[0]>=0&&pct[1]>=0&&pct[2]>=0)
        label(l+20,t-432,white,"Nav   %.0f%%         Taxi   %.0f%%         Landing   %.0f%%",pct[0],pct[1],pct[2]);
    else label(l+20,t-432,amber,"Light data unavailable");
    label(l+20,t-462,gray,"Reported values only. Inspect the aircraft for visible light.");
}
int clickPanel(XPLMWindowID id,int x,int y,XPLMMouseStatus s,void*){
    if(s!=xplm_MouseDown)return 1;
    int l,t,r,b;XPLMGetWindowGeometry(id,&l,&t,&r,&b);x-=l;y=t-y;
    if(y>=149&&y<179){
        int i=x>=15&&x<135?0:x>=185&&x<307?1:-1;
        if(i>=0&&pop[i])XPLMCommandOnce(pop[i]);
    }
    if(y>=325&&y<357&&x>12&&x<144)request();
    return 1;
}
void open(){
    if(!window){
        int l,t,r,b;XPLMGetScreenBoundsGlobal(&l,&t,&r,&b);
        XPLMCreateWindow_t w{};w.structSize=sizeof(w);
        w.left=l+55;w.top=t-85;w.right=w.left+width;w.bottom=w.top-height;
        w.visible=1;w.drawWindowFunc=drawPanel;w.handleMouseClickFunc=clickPanel;
        w.handleKeyFunc=[](XPLMWindowID,char,XPLMKeyFlags,char,void*,int){};
        w.handleCursorFunc=[](XPLMWindowID,int,int,void*){return int(xplm_CursorDefault);};
        w.handleMouseWheelFunc=[](XPLMWindowID,int,int,int,int,void*){return 1;};
        w.handleRightClickFunc=[](XPLMWindowID,int,int,XPLMMouseStatus,void*){return 1;};
        w.decorateAsFloatingWindow=xplm_WindowDecorationRoundRectangle;
        w.layer=xplm_WindowLayerFloatingWindows;
        window=XPLMCreateWindowEx(&w);
        if(!window)return;
        XPLMSetWindowTitle(window,"RAP   /   Avionics health");
        XPLMSetWindowResizingLimits(window,width,height,width,height);
    }
    XPLMSetWindowIsVisible(window,1);XPLMBringWindowToFront(window);
}
int handler(XPLMCommandRef c,XPLMCommandPhase phase,void*){
    if(phase==xplm_CommandBegin){if(c==openCmd)open();else request();}
    return 0;
}
void init(){
    master=XPLMFindDataRef("sim/cockpit/electrical/avionics_on");
    backup=XPLMFindDataRef("sim/cockpit2/EFIS/G1000_reversionary_mode");
    active=XPLMFindDataRef("sim/cockpit2/radios/actuators/com1_frequency_hz_833");
    standby=XPLMFindDataRef("sim/cockpit2/radios/actuators/com1_standby_frequency_hz_833");
    source=XPLMFindDataRef("sim/cockpit2/radios/actuators/HSI_source_select_pilot");
    servo=XPLMFindDataRef("sim/cockpit2/autopilot/servos_on");
    fd=XPLMFindDataRef("sim/cockpit2/autopilot/flight_director_mode");
    adjust=XPLMFindDataRef("sim/cockpit2/gauges/actuators/artificial_horizon_adjust_deg_pilot");
    lights[0]=XPLMFindDataRef("sim/flightmodel2/lights/nav_lights_brightness_ratio");
    lights[1]=XPLMFindDataRef("sim/flightmodel2/lights/taxi_lights_brightness_ratio");
    lights[2]=XPLMFindDataRef("sim/flightmodel2/lights/landing_lights_brightness_ratio");
    for(int i=0;i<2;i++){
        XPLMCustomizeAvionics_t spec{};spec.structSize=sizeof(spec);
        spec.deviceId=i?xplm_device_G1000_MFD:xplm_device_G1000_PFD_1;
        screens[i]=XPLMRegisterAvionicsCallbacksEx(&spec);
        pop[i]=XPLMFindCommand(i?"sim/GPS/g1000n3_popup":"sim/GPS/g1000n1_popup");
    }
    char root[2048]{};XPLMGetSystemPath(root);
    try{data=navcycle::inspect(root,std::time(nullptr));}
    catch(...){data={"Cannot inspect navigation files"};}
    lastMaster=-1;result="Ready";checking=requested=false;
    flip=XPLMFindCommand("sim/radios/com1_standy_flip");
    openCmd=XPLMCreateCommand("rap/ct206h/avionics","RAP CT206H - Show avionics health");
    swapCmd=XPLMCreateCommand("rap/ct206h/swap_com1","RAP CT206H - Swap COM1 and verify");
    for(auto cmd:{openCmd,swapCmd})if(cmd)XPLMRegisterCommandHandler(cmd,handler,1,nullptr);
    if(openCmd)XPLMAppendMenuItemWithCommand(menu,"Avionics health...",openCmd);
    if(swapCmd)XPLMAppendMenuItemWithCommand(menu,"Swap COM1 and verify",swapCmd);
}
void shutdown(){
    for(auto cmd:{openCmd,swapCmd})if(cmd)XPLMUnregisterCommandHandler(cmd,handler,1,nullptr);
    if(window){XPLMDestroyWindow(window);window=nullptr;}
    for(auto &h:screens)if(h){XPLMUnregisterAvionicsCallbacks(h);h=nullptr;}
}
}
