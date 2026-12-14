#include "shared.hpp"
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <sys/stat.h>
#include <poll.h>
#include <cstdlib>
#include <sys/file.h>
#include <sys/prctl.h>
#include <signal.h>
extern "C" Pixmap XCompositeNameWindowPixmap(Display*,Window);
static Frame frame;
static int errors;
static int bad(Display*,XErrorEvent*){errors++;return 0;}
bool match(Display*d,Window w){
 XWindowAttributes a{};char*name=nullptr;
 if(!XGetWindowAttributes(d,w,&a)||a.width!=1920||a.height!=1080||a.map_state!=IsViewable||!XFetchName(d,w,&name)||!name)return false;
 bool ok=!strcmp(name,"MO Station (RT-600)");XFree(name);return ok;
}
Window find(Display*d){
 Window root,parent,*children=nullptr,found=0;unsigned n=0;
 if(XQueryTree(d,DefaultRootWindow(d),&root,&parent,&children,&n)){
  for(unsigned i=0;i<n;i++)if(match(d,children[i])){found=children[i];break;}
  if(children)XFree(children);
 }
 return found;
}
void event(Display*d,Window w,int x,int y,int button,int type){
 XEvent e{};auto &b=e.xbutton;
 b.display=d;b.window=w;b.root=DefaultRootWindow(d);b.same_screen=True;
 b.x=x;b.y=y;Window child=None;XTranslateCoordinates(d,w,b.root,x,y,&b.x_root,&b.y_root,&child);b.button=button;
 b.type=type;b.state=type==ButtonRelease&&button==1?Button1Mask:0;
 XSendEvent(d,w,False,type==ButtonPress?ButtonPressMask:ButtonReleaseMask,&e);XFlush(d);
}
int main(){
 prctl(PR_SET_PDEATHSIG,SIGTERM);
 umask(0077);Display*d=XOpenDisplay(nullptr);if(!d)return 2;XSetErrorHandler(bad);
 int fd=open(endpoint("frame").sun_path,O_CREAT|O_WRONLY|O_NOFOLLOW|O_CLOEXEC,0600);
 if(fd<0||flock(fd,LOCK_EX|LOCK_NB))return 5;
 int s=socket(AF_UNIX,SOCK_DGRAM|SOCK_NONBLOCK|SOCK_CLOEXEC,0);
 auto a=endpoint("control");unlink(a.sun_path);
 if(fd<0||bind(s,(sockaddr*)&a,sizeof a))return 3;
 Window w=0;uint64_t next=0;pollfd p{s,POLLIN,0};
 while(true){
  if(nowms()>=next){
   if(!w||!match(d,w))w=find(d);
   next=nowms()+(w?100:1200);
   if(w){
    errors=0;Pixmap pix=XCompositeNameWindowPixmap(d,w);XSync(d,False);
    if(errors){w=0;continue;}
    XImage*im=XGetImage(d,pix,1152,90,720,800,AllPlanes,ZPixmap);XFreePixmap(d,pix);
    if(im&&im->bits_per_pixel==32&&im->bytes_per_line==2880){
     memcpy(frame.pixels,im->data,sizeof frame.pixels);
     frame.end=frame.tick=nowms();
     if(pwrite(fd,&frame,sizeof frame,0)!=sizeof frame)return 4;
    }
    if(im)XDestroyImage(im);
   }
  }
  if(poll(&p,1,25)>0){
   Click c{};
   if(recv(s,&c,sizeof c,0)!=sizeof c||!w||!match(d,w))continue;
   if(!((c.x>=1155&&c.x<1276&&c.y>=100&&c.y<815)||(c.x>=1360&&c.x<1820&&c.y>=100&&c.y<560)||(c.x>=1310&&c.x<1870&&c.y>=580&&c.y<874)))continue;
   if(c.action==1||c.action==2)event(d,w,c.x,c.y,1,c.action==1?ButtonPress:ButtonRelease);
   if(c.action==4||c.action==5){event(d,w,c.x,c.y,c.action,ButtonPress);event(d,w,c.x,c.y,c.action,ButtonRelease);}
  }
 }
}
