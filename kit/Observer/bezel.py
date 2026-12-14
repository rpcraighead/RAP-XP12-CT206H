from pathlib import Path
from math import sqrt
# Map each existing tile to an independent face with a matching touch surface.
tiles=[(.30759,.17013,.35095,.39278,4,3,121,715),
       (.364,.229,.457,.322,133,4,460,460),
       (.369,.132,.529,.216,133,473,460,242)]
verts=[];idx=[]
def rect(x,y,X,Y,m,d):
 return [(x-m,y-m,d),(X+m,y-m,d),(X+m,Y+m,d),(x-m,Y+m,d)]
def quad(points,n,uv=(0,0,1,1)):
 start=len(verts)
 a,b,c=n
 mag=sqrt(a*a+b*b+c*c)
 l,bottom,r,top=uv
 for (x,y,d),(u,v) in zip(points,[(l,bottom),(r,bottom),(r,top),(l,top)]):
  z=-1.38364+(y-.17013)*.0468+d
  verts.append(f'VT {x:.6f} {y:.6f} {z:.6f} {a/mag:.5f} {(b-c*.0468)/mag:.5f} {(c+b*.0468)/mag:.5f} {u:.7f} {v:.7f}')
 idx.extend(start+i for i in [0,3,2,0,2,1])
for x,y,X,Y,l,t,w,h in tiles:
 quad(rect(x,y,X,Y,.0,.003 if l==4 else .001),(0,0,1),(l/600,1-(t+h)/720,(l+w)/600,1-t/720))
# The first quad is touch-only. Each white annunciator samples a dedicated patch.
for k in range(22):
 if k in (6,8,12,14,17,19):continue
 x=.32927+(.01025 if k%2 else -.00965)
 y=.38745-.0151*(k//2)
 u,v=(34+55*(k%2))/600,1-(27+50*(k//2))/720
 i=len(verts)
 for a,b in [(x,y-.00085),(x-.00155,y+.00085),(x+.00155,y+.00085)]:
  z=-1.38364+(b-.17013)*.0468+.0008
  verts.append(f'VT {a:.6f} {b:.6f} {z:.6f} 0 -.0468 .9989 {u:.7f} {v:.7f}')
 idx.extend([i,i+1,i+2])
end=len(idx)
for x,y,X,Y,*rest in tiles[1:]:
 layers=[(0,.001),(.0009,.0018),(.0018,.0018),(.0027,0),(.0027,-.012)]
 for (m,d),(mm,dd) in zip(layers,layers[1:]):
  r,t=rect(x,y,X,Y,m,d),rect(x,y,X,Y,mm,dd)
  for i,(a,b) in enumerate([(0,-1),(1,0),(0,1),(-1,0)]):
   j=(i+1)%4
   quad([t[i],t[j],r[j],r[i]],(a*(d-dd),b*(d-dd),mm-m))
lines=['I','800','OBJ','TEXTURE RAPObserver.png','GLOBAL_cockpit_lit',f'POINT_COUNTS {len(verts)} 0 0 {len(idx)}',*verts,*[f'IDX {i}' for i in idx],'ATTR_cockpit_device RAP_MO 1 0 1','ATTR_manip_none',f'TRIS 6 {end-6}','ATTR_no_cockpit',f'TRIS {end} {len(idx)-end}']
Path(__file__).with_name('RAPObserver.obj').write_text('\n'.join(lines)+'\n')
