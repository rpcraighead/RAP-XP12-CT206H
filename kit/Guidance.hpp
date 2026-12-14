// Read-only pilot-side guidance monitor. All flight controls belong to X-Plane.
namespace guidance {
XPLMWindowID panel{};
XPLMCommandRef show{},record{};
struct Channel {const char* name;const char* path;XPLMDataRef ref=nullptr;};
#define RAP_AP "sim/cockpit2/autopilot/"
#define RAP_RI "sim/cockpit2/radios/indicators/"
#define RAP_GI "sim/cockpit2/gauges/indicators/"
Channel channels[]={
 {"servos",RAP_AP "servos_on"},{"fd",RAP_AP "flight_director_mode"},
 {"source","sim/cockpit2/radios/actuators/HSI_source_select_pilot"},
 {"HDG",RAP_AP "heading_status"},{"NAV",RAP_AP "nav_status"},{"GPSS",RAP_AP "gpss_status"},{"ROLL",RAP_AP "roll_status"},
 {"ALT",RAP_AP "altitude_hold_status"},{"VS",RAP_AP "vvi_status"},{"FLC",RAP_AP "speed_status"},
 {"VPATH",RAP_AP "vnav_status"},{"GS_GP",RAP_AP "glideslope_status"},{"PIT",RAP_AP "pitch_status"},
 {"heading_mag",RAP_GI "heading_AHARS_deg_mag_pilot"},{"heading_bug",RAP_AP "heading_dial_deg_mag_pilot"},
 {"alt_ft",RAP_GI "altitude_ft_pilot"},{"selected_ft",RAP_AP "altitude_dial_ft"},
 {"vvi_fpm",RAP_GI "vvi_fpm_pilot"},{"ias_kt","sim/flightmodel/position/indicated_airspeed"},
 {"lateral_dots",RAP_RI "hsi_hdef_dots_pilot"},{"vertical_dots",RAP_RI "hsi_vdef_dots_pilot"},
 {"to_from",RAP_RI "hsi_flag_from_to_pilot"},{"gs_flag",RAP_RI "hsi_flag_glideslope_pilot"},
 {"gps_xtk_nm",RAP_RI "gps_xtk"},{"vnav_error_ft",RAP_RI "fms_vtk_pilot"},
 {"bank_deg","sim/flightmodel/position/phi"},{"pitch_deg","sim/flightmodel/position/theta"},
 {"nav1_type",RAP_RI "nav1_type"},{"nav2_type",RAP_RI "nav2_type"}
};
#undef RAP_AP
#undef RAP_RI
#undef RAP_GI
constexpr int count=sizeof(channels)/sizeof(Channel);
double reading[count]{};
bool complete=false;
std::string events[3],prior,notice;
float nextSample=0,lastTime=-1;
FILE* logFile=nullptr;
int rows=0;
std::string src(){
    int i=int(reading[2]);const char* names[]={"NAV1","NAV2","GPS1","GPS2"};
    return (i>=0&&i<4)?names[i]:"?";
}
std::string modes(int a,int b,int state){
    std::string text;
    for(int i=a;i<=b;++i)if(reading[i]==state){
        if(!text.empty())text+=" ";
        if(i==11)text+=reading[2]>=2?"GP":"GS";
        else text+=channels[i].name;
    }
    return text.empty()?"-":text;
}
void closeFile(bool failed=false){
    if(!logFile)return;
    bool bad=fclose(logFile)!=0;logFile=nullptr;
    notice=(failed||bad)?"Write failed. Check aircraft folder.":"Saved "+std::to_string(rows)+" samples in plugins/RAP";
}
void toggle(){
    if(logFile){closeFile();return;}
    if(!complete||blocked()){notice="Resume live flight before recording.";return;}
    auto folder=std::filesystem::path(statePath).parent_path();
    for(int i=1;i<=9999;i++){
        char name[40];snprintf(name,sizeof name,"guidance-%04d.csv",i);
        auto path=folder/name;
        logFile=fopen(path.c_str(),"wx");
        if(logFile){
            fprintf(logFile,"sim_sec");
            for(auto &c:channels)fprintf(logFile,",%s",c.name);
            fprintf(logFile,"\n");
            rows=0;notice=name;nextSample=0;return;
        }
        if(errno!=EEXIST)break;
    }
    notice="Cannot create file in plugins/RAP";
}
void tick(float now){
    if(!complete||blocked())return;
    if(now<lastTime){closeFile();prior.clear();for(auto &e:events)e.clear();nextSample=0;}
    lastTime=now;
    if(now<nextSample)return;
    nextSample=now+.2f;
    for(int i=0;i<count;i++){
        auto ref=channels[i].ref;
        reading[i]=XPLMGetDataRefTypes(ref)&xplmType_Float?XPLMGetDataf(ref):XPLMGetDatai(ref);
    }
    std::string current=(reading[0]?"AP ":reading[1]?"FD ":"OFF ")+src()+"   "+modes(3,6,2)+" / "+modes(7,12,2)+"   Arm "+modes(3,12,1);
    if(current!=prior){
        events[2]=events[1];events[1]=events[0];
        char stamp[30];snprintf(stamp,sizeof stamp,"%02d:%02d   ",int(now)/60,int(now)%60);
        events[0]=stamp+current;prior=current;
    }
    if(logFile){
        fprintf(logFile,"%.3f",now);
        for(auto v:reading)fprintf(logFile,",%.5f",v);
        fprintf(logFile,"\n");
        if((++rows%20==0&&fflush(logFile)!=0)||ferror(logFile))closeFile(true);
    }
}
void draw(XPLMWindowID w,void*){
    int l,t,r,b;XPLMGetWindowGeometry(w,&l,&t,&r,&b);
    auto v=reading;
    label(l+18,t-26,amber,"FLIGHT GUIDANCE     /     RAP   0.3");
    if(!complete||lastTime<0){label(l+18,t-60,white,"%s",complete?"Waiting for live flight":"Required simulator channel unavailable");return;}
    label(l+18,t-55,v[0]?mint:amber,"%s     CDI   %s      %s",v[0]?"SERVOS ON":v[1]?"DIRECTOR ONLY":"SERVOS OFF",src().c_str(),blocked()?"FROZEN":"");
    label(l+18,t-88,gray,"                         LATERAL                              VERTICAL");
    for(int i=0;i<2;i++){
        int y=t-116-i*27;auto color=i?white:mint;
        label(l+18,y,color,"%s",i?"Armed":"Active");
        label(l+128,y,color,"%s",modes(3,6,2-i).c_str());label(l+308,y,color,"%s",modes(7,12,2-i).c_str());
    }
    label(l+18,t-181,white,"Heading %03.0f     Bug %03.0f      IAS %.0f kt      Bank %+.1f deg",v[13],v[14],v[18],v[25]);
    label(l+18,t-208,white,"Altitude %.0f ft     Selected %.0f ft     VS %+.0f ft/min",v[15],v[16],v[17]);
    label(l+18,t-242,gray,"HSI deflection in dots     /     raw simulator readings");
    label(l+18,t-267,white,"Lateral %+.2f      Vertical %+.2f     %s",v[19],v[20],v[22]?"GS flag":"");
    label(l+18,t-303,amber,"MODE HISTORY     /     SIM TIME");
    for(int i=0;i<3;i++)label(l+18,t-327-22*i,white,"%s",events[i].c_str());
    label(l+18,t-413,mint,"%s",logFile?"[ Stop recording ]":"[ Record CSV ]");
    label(l+177,t-413,white,"%s",notice.c_str());
    label(l+18,t-454,gray,"Mode status alone does not prove guidance accuracy.");
}
int click(XPLMWindowID w,int x,int y,XPLMMouseStatus s,void*){
    int l,t,r,b;XPLMGetWindowGeometry(w,&l,&t,&r,&b);
    if(s==xplm_MouseDown&&x-l>=10&&x-l<=160&&t-y>=390&&t-y<=428)toggle();
    return 1;
}
void open(){
    if(!panel){
        int l,t,r,b;XPLMGetScreenBoundsGlobal(&l,&t,&r,&b);
        XPLMCreateWindow_t w{};w.structSize=sizeof(w);
        w.left=l+55;w.top=t-85;w.right=w.left+width;w.bottom=w.top-height;
        w.visible=1;w.drawWindowFunc=draw;w.handleMouseClickFunc=click;
        w.handleKeyFunc=[](XPLMWindowID,char,XPLMKeyFlags,char,void*,int){};
        w.handleCursorFunc=[](XPLMWindowID,int,int,void*){return int(xplm_CursorDefault);};
        w.handleMouseWheelFunc=[](XPLMWindowID,int,int,int,int,void*){return 1;};
        w.handleRightClickFunc=[](XPLMWindowID,int,int,XPLMMouseStatus,void*){return 1;};
        w.decorateAsFloatingWindow=xplm_WindowDecorationRoundRectangle;
        w.layer=xplm_WindowLayerFloatingWindows;
        panel=XPLMCreateWindowEx(&w);
        if(!panel)return;
        XPLMSetWindowTitle(panel,"RAP   /   Flight guidance");
        XPLMSetWindowResizingLimits(panel,width,height,width,height);
    }
    XPLMSetWindowIsVisible(panel,1);XPLMBringWindowToFront(panel);
}
int handle(XPLMCommandRef cmd,XPLMCommandPhase phase,void*){
    if(phase==xplm_CommandBegin){if(cmd==show)open();else toggle();}
    return 0;
}
void init(){
    complete=true;
    for(auto &c:channels){c.ref=XPLMFindDataRef(c.path);if(!c.ref)complete=false;}
    prior.clear();notice="Local recording off";lastTime=-1;nextSample=0;
    for(auto &e:events)e.clear();
    show=XPLMCreateCommand("rap/ct206h/guidance","RAP CT206H - Show flight guidance");
    record=XPLMCreateCommand("rap/ct206h/record_guidance","RAP CT206H - Start or stop local guidance CSV");
    for(auto cmd:{show,record})if(cmd)XPLMRegisterCommandHandler(cmd,handle,1,nullptr);
    if(show)XPLMAppendMenuItemWithCommand(menu,"Flight guidance...",show);
}
void shutdown(){
    closeFile();
    for(auto cmd:{show,record})if(cmd)XPLMUnregisterCommandHandler(cmd,handle,1,nullptr);
    if(panel){XPLMDestroyWindow(panel);panel=nullptr;}
}
}
