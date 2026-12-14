from pathlib import Path
import sys,hashlib
old,new=map(Path,sys.argv[1:])
gauges='CT206H_G1000_GAU_CLASSIC.obj'
texts='CT206H_G1000_texts.obj'
for name,sha,moves in [
 (gauges,'89b4665498958f29651adcb8160f4c09214fa2e5a9f9725b8a05b6fd8d7e0fe5',[(12387,12808,.052,0),(53683,54024,.052,0),(72335,72364,.052,0)]),
 (texts,'061e20cfb28b6123c79c7f0b772c329bd05854db840550fbbfbd4bb20d4929b1',[(439,446,.052,0),(447,450,.142,-.057),(451,454,.125,-.05)])]:
 raw=(old/name).read_bytes()
 if hashlib.sha256(raw).hexdigest()!=sha:raise ValueError(name)
 lines=raw.splitlines(keepends=True);v=-1
 for i,line in enumerate(lines):
  if line.startswith(b'VT '):
   v+=1
   for lo,hi,dx,dy in moves:
    if lo<=v<=hi:
     _,x,y,z,tail=line.split(b' ',4)
     lines[i]=('VT %.5f %.5f %.5f '%(float(x)+dx,float(y)+dy,float(z)+dy*.0468)).encode()+tail
  if line.startswith(b'ANIM_trans 0.33391 0.36332'):lines[i]=line.replace(b'0.33391',b'0.38591')
 (new/name).write_bytes(b''.join(lines))
# Two flush infill pieces use the same panel material and a clear region of its UV map.
p=new/gauges
s=p.read_text().splitlines()
s[s.index('POINT_COUNTS 73146 0 0 101982')]='POINT_COUNTS 73154 0 0 101994'
v=[]
for left,right,bottom,top in [(.31,.349,.331,.398),(.358,.413,.351,.396)]:
 for x,y in ((left,bottom),(right,bottom),(right,top),(left,top)):
  z=-1.38663+(y-.1751)*.04671+.00052
  v.append(f'VT {x} {y} {z:.6f} 0 -0.04671 0.99891 {.29264+(.304+(x-.31)*.22 if left<.35 else .416+(x-.358)*.28)*.35035:.6f} {.60643+(y-.1751)*.3506:.6f}')
i=next(i for i,l in enumerate(s) if l.startswith('IDX'))
s[i:i]=v
i=max(i for i,l in enumerate(s) if l.startswith('IDX'))+1
s[i:i]=[f'IDX {73146+j+k}' for j in [0,4] for k in [0,3,2,0,2,1]]
s.insert(s.index('TRIS 44619 53400')+1,'TRIS 101982 12')
p.write_bytes(('\r\n'.join(s)+'\r\n').encode())
