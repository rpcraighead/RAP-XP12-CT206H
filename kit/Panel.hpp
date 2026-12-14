// Included once by Monitor.cpp, inside its private namespace.
using namespace rap;
Model model;
Sample sample;
XPLMDataRef ground,gs,brakes,running,starter,mixRef,air,tanks;
struct Setting {
    XPLMDataRef ref{};
    bool array=false,initialized=false,conflict=false;
    float base=0,lastSet=0;
    bool init(const char* name,bool arr=false){
        ref=XPLMFindDataRef(name);array=arr;
        initialized=conflict=false;
        return ref&&XPLMCanWriteDataRef(ref);
    }
    float read(){return array?engine(ref):XPLMGetDataf(ref);}
    void apply(double scale,double extra=0){
        if(conflict)return;
        float now=read();
        if(!initialized){base=lastSet=now;initialized=true;}
        if(std::abs(now-lastSet)>std::max(.00001f,.000001f*std::abs(base))){conflict=true;return;}
        float target=base*scale+extra;
        if(now==target)return;
        if(array)XPLMSetDatavf(ref,&target,0,1);else XPLMSetDataf(ref,target);
        lastSet=target;
    }
    void release(){if(initialized)apply(1);}
} torque,delay,power;
std::string statePath;
bool protectedFile=false,ioError=false;
double saveClock=0;
int inspect=0,confirm=-1,openToken,menuIndex;
XPLMWindowID board=nullptr;
float tank[2]={};
const char* note="Select each inspection item to record your check.";
bool blocked(){return XPLMGetDatai(paused)||XPLMGetDatai(replay);}
int flag(XPLMDataRef ref){int v=0;XPLMGetDatavi(ref,&v,0,1);return v;}
void readSample(){
    sample={engine(rpmRef)*9.54929659,engine(mpRef),engine(chtRef),engine(mixRef),
        XPLMGetDataf(air),XPLMGetDataf(gs),XPLMGetDataf(brakes),bool(XPLMGetDatai(ground)),
        bool(flag(running)),bool(flag(starter))};
    XPLMGetDatavf(tanks,tank,0,2);
}
void save(){
    if(model.dirty&&!protectedFile){
        ioError=!model.book.save(statePath);
        if(!ioError)model.dirty=false;
    }
    saveClock=0;
}
void applyEffects(){
    torque.apply(model.torque);
    delay.apply(1,model.delay);
    power.apply(model.power);
}
void tick(double dt){
    readSample();
    if(!sample.parked())confirm=-1;
    if(!sample.ground||sample.speed>2)inspect=0;
    if(blocked()||dt<=0||dt>5)return;
    bool wasArmed=model.armed;
    model.step(sample,dt);
    applyEffects();
    saveClock+=dt;
    if(saveClock>=15 || (wasArmed&&!model.armed) || (model.dirty&&sample.stopped()))save();
}
bool check(int i){
    switch(i){
        case 0:return sample.brake>.8;
        case 1:return model.book.wear<.9;
        case 2:return tank[0]>.1;
        case 3:return tank[1]>.1;
        case 4:return XPLMGetDataf(total)*2.20462262<=3600.5;
        case 5:return model.book.plugs<.6;
        default:return false;
    }
}
int validChecks(){
    int mask=0;
    for(int i=0;i<6;i++)if(check(i))mask|=1<<i;
    return mask;
}
float amber[]={1,.74f,.34f},white[]={.94f,.97f,1},mint[]={.44f,.96f,.76f},gray[]={.72f,.8f,.88f};
template<class... A> void label(int x,int y,float* color,const char* fmt,A... a){
    char text[192];if constexpr(sizeof...(A))snprintf(text,sizeof(text),fmt,a...);else snprintf(text,sizeof(text),"%s",fmt);
    XPLMDrawString(color,x,y,text,nullptr,xplmFont_Proportional);
}
constexpr int width=520,height=480;
void draw(XPLMWindowID id,void*){
    int l,t,r,b;XPLMGetWindowGeometry(id,&l,&t,&r,&b);
    auto& m=model.book;
    label(l+18,t-25,amber,"RAP   /   CT206H      02                                       ENGINE LOG");
    label(l+18,t-50,white,"Total %.2f h     Since overhaul %.2f h     Starts %u     Overhauls %u",m.hours,m.since,m.starts,m.rebuilds);
    label(l+18,t-73,white,"Wear %.3f%%     Plug fouling %.1f%%     Cleanings %u     Stress %.0f s",100*m.wear,100*m.plugs,m.cleanings,m.stress);
    label(l+18,t-96,gray,"CHT %.0f C     OAT %.0f C     Starter %.0f%%     Fuel delay +%.1f s",sample.cht,sample.ambient,100*model.torque,model.delay);
    int mask=validChecks()&inspect;
    label(l+18,t-129,amber,"PREFLIGHT     /     %d of 6 checked",__builtin_popcount(unsigned(mask)));
    label(l+331,t-129,mint,"[ Reset checks ]");
    char values[6][64];
    snprintf(values[0],64,"%s",sample.brake>.8?"Set":"Released");
    snprintf(values[1],64,"%.2f%% remaining",100*(1-m.wear));
    snprintf(values[2],64,"%.1f US gal",tank[0]/2.721554);
    snprintf(values[3],64,"%.1f US gal",tank[1]/2.721554);
    snprintf(values[4],64,"%.0f / 3600 lb",XPLMGetDataf(total)*2.20462262);
    snprintf(values[5],64,"%.1f%% fouled",100*m.plugs);
    const char* names[]={"Parking brake","Engine condition","Left tank","Right tank","Gross weight","Spark plugs"};
    for(int i=0;i<6;i++){
        int y=t-157-i*26;
        bool done=mask&(1<<i);
        label(l+18,y,done?mint:check(i)?white:amber,"%s   %s",done?"[x]":check(i)?"[  ]":"[!] ",names[i]);
        label(l+300,y,gray,"%s",values[i]);
    }
    label(l+18,t-319,amber,"GROUND SERVICE     /     %s",sample.parked()&&!blocked()?"Available":"Park with brake set and engine off");
    const char* actions[]={"Preheat","Clean plugs","Overhaul"};
    for(int i=0;i<3;i++)label(l+18+164*i,t-349,confirm==i?amber:mint,"[ %s%s ]",confirm==i?"Confirm ":"",actions[i]);
    label(l+18,t-381,white,"%s",note);
    label(l+18,t-406,gray,"Preheat %.0f%%     Modeled power %.2f%%     %s",model.heat*100,model.power*100,
        (torque.conflict||delay.conflict||power.conflict)?"External control detected":"");
    label(l+18,t-431,(protectedFile||ioError)?amber:gray,"%s",protectedFile?"Invalid log. Session only. Original preserved.":ioError?"Save failed. Check folder access.":model.dirty?"Log pending autosave":"Log current");
    label(l+18,t-456,gray,"Simulation only. Checks do not establish fuel sufficiency or airworthiness.");
}
int click(XPLMWindowID id,int x,int y,XPLMMouseStatus st,void*){
    if(st!=xplm_MouseDown)return 1;
    int l,t,r,b;XPLMGetWindowGeometry(id,&l,&t,&r,&b);
    x-=l;y=t-y;
    readSample();
    if(y>=111&&y<139&&x>315){inspect=0;confirm=-1;note="Checks reset.";return 1;}
    if(blocked()||!sample.stopped()){note="Stop the aircraft and engine, then exit pause or replay.";confirm=-1;return 1;}
    if(y>=140&&y<296){
        int i=(y-140)/26;
        confirm=-1;
        if(!check(i)){note="Review this item before checking it off.";return 1;}
        inspect^=1<<i;
        note=(inspect&validChecks())==63?"All six checks recorded.":"Inspection updated.";
    }else if(y>=328&&y<361 && x>=10 && x<502){
        int i=(x-10)/164;
        if(!sample.parked()){note="Set the parking brake for service.";return 1;}
        if(i&&confirm!=i){confirm=i;note="Select the same service again to confirm.";return 1;}
        if(model.service(sample,i)){
            note=i==0?"Preheat applied. Effect fades over 15 sim minutes.":i==1?"Plugs cleaned. Recheck them.":"Engine overhauled. Lifetime hours retained.";
            confirm=-1;
            if(i)inspect&=i==1?~32:~34;
            save();
        }
    }else confirm=-1;
    return 1;
}
void openBoard(){
    if(!board){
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
        board=XPLMCreateWindowEx(&w);
        if(!board)return;
        XPLMSetWindowTitle(board,"RAP   /   Preflight & maintenance");
        XPLMSetWindowResizingLimits(board,width,height,width,height);
    }
    confirm=-1;XPLMSetWindowIsVisible(board,1);XPLMBringWindowToFront(board);
}
bool initModel(){
    ground=XPLMFindDataRef("sim/flightmodel/failures/onground_any");
    gs=XPLMFindDataRef("sim/flightmodel/position/groundspeed");
    brakes=XPLMFindDataRef("sim/flightmodel/controls/parkbrake");
    running=XPLMFindDataRef("sim/flightmodel2/engines/engine_is_burning_fuel");
    starter=XPLMFindDataRef("sim/flightmodel2/engines/starter_is_running");
    mixRef=XPLMFindDataRef("sim/cockpit2/engine/actuators/mixture_ratio");
    air=XPLMFindDataRef("sim/weather/aircraft/temperature_ambient_deg_c");
    tanks=XPLMFindDataRef("sim/flightmodel/weight/m_fuel");
    if(!ground||!gs||!brakes||!running||!starter||!mixRef||!air||!tanks
       ||!torque.init("sim/aircraft/engine/acf_starter_torque_ratio")
       ||!delay.init("sim/aircraft/engine/acf_fuel_intro_time_prop")
       ||!power.init("sim/aircraft/engine/acf_pmax_per_engine",true))return false;
    char name[256]{},path[2048]{};
    XPLMGetNthAircraftModel(0,name,path);
    if(strcmp(name,"CT206H_G1000.acf"))return false;
    statePath=std::filesystem::path(path).parent_path()/"plugins/RAP/condition-v2.txt";
    model={};inspect=0;confirm=-1;ioError=false;saveClock=0;
    std::error_code ec;
    protectedFile=(std::filesystem::exists(statePath,ec)||ec)&&!model.book.load(statePath);
    XPLMDebugString("RAP 1.0 RC1: engine model and inspection window enabled.\n");
    return true;
}
