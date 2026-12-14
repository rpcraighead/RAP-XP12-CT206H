"""Use the licensed pilot GMA mesh in a second location, without copying any vendor assets into the kit."""
from pathlib import Path
import sys
def fit(p):
 b=p.read_bytes()
 key=b'TRIS 30111 846'
 if not (b.count(key)==1 and all(k in b for k in (b'TRIS 32670 234',b'TRIS 36363 138',b'TRIS 36501 234'))):raise ValueError('Unexpected GMA geometry')
 # Original centre -0.07399 m, observer centre 0.32927 m. Keep the original pitch, depth and instrument lighting.
 rows=['ANIM_begin','ANIM_trans 0.40326 0 0 0.40326 0 0 0 0 none','TRIS 30111 246','TRIS 32670 234','TRIS 36363 138','TRIS 36501 234','ANIM_end']
 p.write_bytes(b.replace(key,('\r\n'.join(rows)+'\r\n').encode()+key))
if __name__=='__main__':fit(Path(sys.argv[1]))
