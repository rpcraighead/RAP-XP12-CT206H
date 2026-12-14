"""Opt-in integration with the installed G1000 SAR XPPython3 extension."""
import json,sys
from pathlib import Path
from core import safe,require,write,sha
MODEL='CT206H_G1000.acf'
def apply_grids(base,restore):
 import zipfile
 archive=Path(__file__).resolve().parent/'Optional/g1000-sar-0.1.0-grids.zip'
 require(sha(archive.read_bytes())=='b456c892718c2500bdb7eea2293a7ad1674d5ee6b71a9cf422c17fc00a76ca9c','Unexpected grid archive')
 changes=[]
 with zipfile.ZipFile(archive) as z:
  originals={'data/cap_grids.json': '87c90488f523d03377fe2cbdbba36f8522333d11908bb5e3f9c54391cc006c4f', 'mission.py': '13fca15ce7a540681016cb672e1a466421b51d46e5b7c2d2e99a44d9b56cc2fb', 'editor.py': 'c272d82139a35ec84df081a16359ef495d83ba11750a0d0c9936672ad93c893e'}
  originals['plugin.py']='cc6fcd7c8ac8273406a2c56f735cd05729f283aea389692d7a6ad13936646a35'
  for name,original in originals.items():
   path=safe(base,'g1000_sar/'+name)
   backup=safe(base,'.rap-grids-original/'+name)
   before=path.read_bytes()
   after=z.read('Resources/plugins/PythonPlugins/g1000_sar/'+name)
   if name=='plugin.py' and sha(before) in ('247290c01a1113a7ab3ecb349b9a15b198df07492bea38b360928cb12b4015c3','09b26206e40b806d4870a77e80e1432e427ce307e8013016ee99fdf47ea793d2'):
    original='247290c01a1113a7ab3ecb349b9a15b198df07492bea38b360928cb12b4015c3'
    if sha(before)==original:
     mark=b'        count = len(self.controller.mission.points())'
     insert=Path(__file__).with_name('Optional').joinpath('guard.txt').read_bytes()
     after=before.replace(mark,insert+mark)
     require(sha(after)=='09b26206e40b806d4870a77e80e1432e427ce307e8013016ee99fdf47ea793d2','Guard patch mismatch')
    else:after=before
   if restore:
    if sha(before)==original:continue
    require(before==after and backup.is_file() and sha(backup.read_bytes())==original,'No matching original for '+name)
    after=backup.read_bytes()
   else:
    if before==after:continue
    require(sha(before)==original,'Custom SAR file left intact. Review '+name)
    require(not backup.exists() or backup.read_bytes()==before,'Different backup for '+name)
   changes.append((path,backup,before,after))
 if not changes:return 'Shared grid files already in requested state'
 if not restore:
  for path,backup,before,after in changes:write(backup,before)
 done=[]
 try:
  for path,backup,before,after in changes:
   write(path,after)
   done.append((path,before))
 except Exception:
  for path,before in reversed(done):write(path,before)
  raise
 return 'Restored previous grid files' if restore else 'Installed shared grid lookup and 206 FMS protection'

def update(root,action):
 base=root.resolve(strict=True)/'Resources/plugins/PythonPlugins'
 require((base/'PI_g1000_sar.py').is_file() and (base/'g1000_sar/plugin.py').is_file(),'Install XPPython3 and G1000 SAR first')
 if action in ('grids','restore-grids'):return apply_grids(base,action=='restore-grids')
 if action in ('repair-display','restore-display'):
  p=safe(base,'g1000_sar/renderer_tex.py')
  prior='6f301c20ebaefab60a70eeb85fd574ee9d4bd2baaa08a4c6a16bff13d5bcab21'
  updated='e3529349e9f48a954abd18c7d92dbaa2afee18db610c23764100cab97ef15a6e'
  state=p.read_bytes()
  backup=safe(base,'.rap-sar-display.orig')
  if action=='repair-display':
   if sha(state)==updated:return 'Already patched'
   require(sha(state)==prior,'Different G1000 SAR build. No renderer changes.')
   require(not backup.exists() or sha(backup.read_bytes())==prior,'Unexpected backup')
   data=state.replace(b'        data = render',b'        prior = self.gl.glGetError()\n        if prior and not getattr(self,"prior_logged",False):\n            self.xp.log(f"G1000 SAR pre-existing GL error before upload {prior:#x}")\n            self.prior_logged = True\n        self.xp.setGraphicsState(0, 1, 0, 0, 1, 0, 0)\n'+b'        data = render')
   require(sha(data)==updated,'Renderer patch mismatch')
   write(backup,state)
  else:
   require(sha(state)==updated and backup.exists(),'Different renderer or no backup')
   data=backup.read_bytes()
   require(sha(data)==prior,'Damaged backup')
  write(p,data)
  return 'Updated shared G1000 SAR renderer'
 p=safe(base,'g1000_sar_config.json')
 data=json.loads(p.read_text()) if p.exists() else {}
 names=data.get('aircraft_basenames',['Cessna_182T_G1000.acf'])
 require(isinstance(names,list) and names and all(isinstance(n,str) and n.endswith('.acf') for n in names),'Invalid G1000 SAR aircraft list')
 if action=='check':return 'Enabled' if MODEL in names else 'Available'
 require(action in ('enable','disable'),'Expected enable, disable or check')
 if (MODEL in names)==(action=='enable'):return 'Unchanged'
 names=[n for n in names if n!=MODEL]
 if action=='enable':names.append(MODEL)
 require(names,'Refusing to remove the only allowed aircraft')
 data['aircraft_basenames']=names
 if p.exists():
  import time
  save=safe(base,'.rap-sar-'+str(time.time_ns())+'.bak')
  write(save,p.read_bytes())
 write(p,(json.dumps(data,indent=2)+'\n').encode())
 return 'G1000 SAR '+action+'d for '+MODEL
if __name__=='__main__':
 try:print(update(Path(sys.argv[2]),sys.argv[1]))
 except Exception as e:raise SystemExit(str(e))
