#include <cairo.h>
#include <cstdio>
#include <algorithm>
using namespace std;
using U=unsigned;
constexpr int N=4096;
static U layer[N*N];
int main(int argc,char**argv){
 if(argc!=3||fread(layer,sizeof layer,1,stdin)!=1)return 1;
 auto s=cairo_image_surface_create_from_png(argv[1]);
 if(cairo_surface_status(s)||cairo_image_surface_get_width(s)!=N||cairo_image_surface_get_height(s)!=N||cairo_image_surface_get_stride(s)!=4*N)return 2;
 U *base=(U*)cairo_image_surface_get_data(s);
 constexpr U white=0xffffff;
 for(int i=0;i<N*N;i++){U p=base[i],o=p&0xff000000;if(!layer[i]||layer[i]==white)continue;
 for(int j:{0,8,16})o|=U(min(double(o>>24),((p>>j)&255)*((layer[i]>>j)&255)/206.))<<j;
 base[i]=o;}
 s=cairo_image_surface_create_for_data((unsigned char*)base,CAIRO_FORMAT_ARGB32,N,N,4*N);return cairo_surface_write_to_png(s,argv[2]);
}
