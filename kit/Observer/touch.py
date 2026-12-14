"""Add one separate touchscreen mesh without moving any original indices."""
import sys,hashlib
from pathlib import Path
src,dst=map(Path,sys.argv[1:])
raw=src.read_bytes()
if hashlib.sha256(raw).hexdigest()!='6238571bd13dbfb9c5965ce9c762f5d877a01719d0cf09514d4379f1e162f2d4':raise ValueError('Unexpected cockpit revision')
s=raw.replace(b'ANIM_trans 0.33391 0.36332 -1.37719 0.33391',b'ANIM_trans 0.38591 0.36332 -1.37719 0.38591').decode().splitlines()
n=next(i for i,l in enumerate(s) if l.startswith('POINT_COUNTS '))
s[n]='POINT_COUNTS 18780 0 0 46920'
verts=[l for l in Path(__file__).with_name('RAPObserver.obj').read_text().splitlines() if l.startswith('VT ')][:12]
i=next(i for i,l in enumerate(s) if l.startswith('IDX'))
s[i:i]=verts
i=max(i for i,l in enumerate(s) if l.startswith('IDX'))+1
s[i:i]=[f'IDX {18768+j+k}' for j in [0,4,8] for k in [0,3,2,0,2,1]]
i=s.index('TRIS 39819 12')+1
s[i:i]=['ATTR_draw_disable','ATTR_no_shadow','ATTR_cockpit_device RAP_MO 1 0 1','ATTR_manip_device hand RAP_MO Mission observer','TRIS 46902 18','ATTR_manip_none','ATTR_no_cockpit']
dst.write_bytes(('\r\n'.join(s)+'\r\n').encode())
