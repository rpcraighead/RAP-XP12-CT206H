#include "shared.hpp"
#include <XPLMPlugin.h>
#include <XPLMDisplay.h>
#include <XPLMGraphics.h>
#include <XPLMUtilities.h>
#include <XPLMProcessing.h>
#include <GL/gl.h>
#include <algorithm>
#include <spawn.h>
#include <sys/wait.h>
#include <signal.h>
#include <string>
#include <cstdlib>
#include "Native.hpp"
extern char** environ;
static pid_t child=-1;
static void launch(){
 // The isolated simulator has its own external bridge on the operator display.
 const char* display=getenv("DISPLAY");
 if(!display||!native::linked)return;
 char path[2048]={};
 XPLMGetPluginInfo(XPLMGetMyID(),nullptr,path,nullptr,nullptr);
 std::string bin(path);
 bin=bin.substr(0,bin.rfind('/')+1)+"observer-bridge";
 char*av[]={bin.data(),nullptr};
 pid_t pid;
 if(!posix_spawn(&pid,bin.c_str(),nullptr,nullptr,av,environ))child=pid;
 else XPLMDebugString("RAP observer bridge did not start.\n");
}
static void stopBridge(){
 if(child>0&&waitpid(child,nullptr,WNOHANG)==0){
  kill(child,SIGTERM);waitpid(child,nullptr,0);
 }
 child=-1;
}
static XPLMAvionicsID device;
static int sock=-1,texture=0;
static Frame frame, staging;
static uint64_t uploaded=0;
static bool live;
struct Tile{int x,y,w,h,l,t,r,b;};
static constexpr Tile tiles[]={{4,3,121,715,1155,100,121,715},{133,4,460,460,1360,100,460,460},{133,473,460,242,1310,580,560,294}};
static Click down;
static void post(Click c){
 auto a=endpoint("control");
 sendto(sock,&c,sizeof c,MSG_DONTWAIT,(sockaddr*)&a,sizeof a);
}
static Click hit(int x,int y,int op){
 y=H-1-y;
 if(x>=4&&x<125)return native::linkedHit(x,y,op);
 for(auto t:tiles)if(x>=t.x&&x<t.x+t.w&&y>=t.y&&y<t.y+t.h)
  return {t.l+(x-t.x)*t.r/t.w,t.t+(y-t.y)*t.b/t.h,op};
 return {};
}
static void release(){if(down.action){down.action=2;post(down);down={};}}
static int touch(int x,int y,XPLMMouseStatus m,void*){
 if(m==xplm_MouseDown&&!live)native::press(x,H-1-y);
 if(m==xplm_MouseDown&&live){
  release();down=hit(x,y,1);if(down.action)post(down);
 }
 if(m==xplm_MouseUp)release();
 return 1;
}
static int wheel(int x,int y,int axis,int steps,void*){
 if(!live&&!axis)native::press(x,H-1-y,steps);
 if(live&&!axis){
  auto c=hit(x,y,steps>0?4:5);
  if(c.action)for(int k=0;k<std::min(8,std::abs(steps));k++)post(c);
 }
 return 1;
}
static float readPanel(float,float,int,void*){
 if(!native::linked){native::tick(false);return .1f;}
 int fd=open(endpoint("frame").sun_path,O_RDONLY|O_NONBLOCK|O_NOFOLLOW|O_CLOEXEC);
 bool got=false;
 if(fd>=0){
  got=pread(fd,&staging,sizeof staging,0)==sizeof staging&&staging.tick==staging.end;
  if(got&&staging.tick!=frame.tick) frame=staging;
  close(fd);
 }
 live=frame.tick&&nowms()-frame.tick<1500;
 static int ctr=0;if(++ctr==15){char buf[200];snprintf(buf,sizeof buf,"Observer bound=%d live=%d texture=%d\n",XPLMIsAvionicsBound(device),live,texture);XPLMDebugString(buf);}
 if(!live)frame.tick=0;
 // Read only the tiny GMA annunciators from the same frame used for the two screens.
 if(live)for(int k=0;k<22;k++){
  int x=3+(k%2?89:32),y=10+(native::rowY[k/2]-38)*715/1422;
  bool on=false;
  for(int j=y-2;j<=y+2;j++)for(int i=x-3;i<=x+3;i++){
   auto p=frame.pixels[j][i];on|=p[0]>180&&p[1]>180&&p[2]>180;
  }
  native::lamp[k]=native::usable(k)&&on;
 }
 native::tick(live);
 return .1f;
}
static void draw(void*){
 glClearColor(.08,.1,.12,1);glClear(GL_COLOR_BUFFER_BIT);
 XPLMSetGraphicsState(0,0,0,0,0,0,0);
 glColor3f(.055,.063,.074);glRecti(0,0,W,H);
 if(!live){
  native::draw();native::lamps(false);return;
 }
 XPLMSetGraphicsState(0,1,0,0,0,0,0);
 if(!texture)XPLMGenerateTextureNumbers(&texture,1);
 XPLMBindTexture2d(texture,0);
 if(uploaded!=frame.tick){
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
  if(!uploaded)glTexImage2D(GL_TEXTURE_2D,0,GL_RGB8,720,800,0,GL_BGRA,GL_UNSIGNED_BYTE,frame.pixels);
  else glTexSubImage2D(GL_TEXTURE_2D,0,0,0,720,800,GL_BGRA,GL_UNSIGNED_BYTE,frame.pixels);
  uploaded=frame.tick;
 }
 glColor3f(1,1,1);
 GLboolean cull=glIsEnabled(GL_CULL_FACE);glDisable(GL_CULL_FACE);
 glBegin(GL_QUADS);
 for(auto t:tiles){
  float u=(t.l-1152)/720.f,v=(t.t-90)/800.f,U=u+t.r/720.f,V=v+t.b/800.f;
  int x=t.x,y=H-t.y;
  glTexCoord2f(u,v);glVertex2i(x,y);
  glTexCoord2f(u,V);glVertex2i(x,y-t.h);
  glTexCoord2f(U,V);glVertex2i(x+t.w,y-t.h);
  glTexCoord2f(U,v);glVertex2i(x+t.w,y);
 }
 glEnd();if(cull)glEnable(GL_CULL_FACE);
 native::lamps(true);
}
PLUGIN_API int XPluginStart(char*n,char*s,char*d){
 strcpy(n,"RAP Mission Observer");strcpy(s,"rap.ct206h.observer");strcpy(d,"Air Manager RT-600, GMA 1347 and TDFM-136B");
 XPLMCreateAvionics_t a{};a.structSize=sizeof a;
 a.screenWidth=a.bezelWidth=W;a.screenHeight=a.bezelHeight=H;
 static char id[]="RAP_MO",label[]="CAP observer";
 a.deviceID=id;a.deviceName=label;a.drawCallback=draw;a.screenTouchCallback=touch;a.screenScrollCallback=wheel;
 device=XPLMCreateAvionicsEx(&a);if(!device)return 0;
 sock=socket(AF_UNIX,SOCK_DGRAM|SOCK_CLOEXEC|SOCK_NONBLOCK,0);
 native::init();return 1;
}
PLUGIN_API void XPluginStop(){
 native::unregisterRoutes();
 release();stopBridge();
 if(device)XPLMDestroyAvionics(device);
 if(sock>=0)close(sock);
 if(texture){GLuint id=texture;glDeleteTextures(1,&id);}
}
PLUGIN_API int XPluginEnable(){launch();XPLMRegisterFlightLoopCallback(readPanel,.1f,nullptr);return 1;}
PLUGIN_API void XPluginDisable(){release();native::silence();stopBridge();XPLMUnregisterFlightLoopCallback(readPanel,nullptr);}
PLUGIN_API void XPluginReceiveMessage(XPLMPluginID,int,void*){}
