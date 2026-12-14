from pathlib import Path
import sys,hashlib
src,dst=map(Path,sys.argv[1:])
raw=src.read_bytes()
if hashlib.sha256(raw).hexdigest()!='19c1f35089ff076524c25d9a9d9375e8466bb4689363430ebb687611e7e0c059':
 raise ValueError("Unexpected aircraft revision")
lines=raw.splitlines(keepends=True)
obj=b''.join(s.replace(b'_obja/5/',b'_obja/20/').replace(b'6173',b'29').replace(b'CT206H_G1000_cockpit.obj',b'RAPObserver.obj') for s in lines if s.startswith(b'P _obja/5/'))
antenna=b''.join(s.replace(b'_obja/0/',b'_obja/21/').replace(b'CT206H_G1000_Ext.obj',b'RAPAntenna.obj') for s in lines if s.startswith(b'P _obja/0/'))
out=raw.replace(b'P _obja/count 21',obj+antenna+b'P _obja/count 23')
out=out.replace(b'P acf/_m_empty 2304.000000000',b'P acf/_m_empty 2316.000000000').replace(b'P _body/0/_part_cd 0.155\n',b'P _body/0/_part_cd 0.156\n')
dst.write_bytes(out)
