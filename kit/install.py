#!/usr/bin/env python3
"""RAP 1.0 RC1. Build editions in isolation, then publish only managed files."""
from preflight import check_host
from core import HOME,ACF,INPUTS,COCKPIT,GAUGE,PANEL,MONITOR,BACKUP,plan,sha,require,write,safe
from pathlib import Path
import os,sys,tempfile,shutil,subprocess,json,gzip,platform,fcntl
VERSION='1.0 RC1 + dual GMA preview'
EXT='objects/CT206H_G1000_Ext.obj'
TEXT='objects/CT206H_G1000_texts.obj'
BASE='objects/CDCS_ext1.png'
PAINT='liveries/Civil Air Patrol N429CP/objects/CDCS_ext1.png'
STORE='.rap-1'
ADD={'objects/RAPObserver.'+s:'Observer/RAPObserver.'+s for s in ('obj','png')}
for folder,src,names in [('CAPGear','CAPGear',['lin_x64/CAPGear.xpl']),('RAPMission','CAP-VSAR',['lin_x64/RAPMission.xpl','antenna.json','ESCON-C1.json','ESCON-grid.json','ct206h.json','README.md']),('RAPObserver','Observer',['lin_x64/RAPObserver.xpl','README.md'])]:
 for n in names:ADD['plugins/'+folder+'/'+n]=src+'/'+n
ADD["objects/RAPAntenna.obj"]="Observer/RAPAntenna.obj"
BRIDGE='plugins/RAPObserver/lin_x64/observer-bridge'
ADD[BRIDGE]='Observer/lin_x64/observer-bridge'
STD={ACF,COCKPIT,'objects/'+COCKPIT,GAUGE,MONITOR,PANEL}
CAP=STD|{EXT,TEXT,PAINT,*ADD}
def read(root,n):
 p=safe(root,n)
 return p.read_bytes() if p.exists() else None
def digest(b):return sha(b) if b is not None else None
def save(p,b):
 if b is None:p.unlink(missing_ok=True)
 else:
  write(p,b)
  if p.name=='observer-bridge':p.chmod(0o755)
def build(src,edition,temp):
 out=airframe(src,edition,temp)
 # Adjust the three measured engine parameters only after the base and
 # observer recipes have checked the vendor input and original geometry.
 model=out[ACF]
 for key,old,new in [('full_hi_PRP','0.57','0.603'),('full_lo_PRP','0.565','0.598'),('recip_rich_ratio','1.000000000','1.135')]:
  marker=('P acf/_SFC_'+key+' '+old+chr(10)).encode()
  require(model.count(marker)==1,'Engine parameter mismatch '+key)
  model=model.replace(marker,('P acf/_SFC_'+key+' '+new+chr(10)).encode())
 out[ACF]=model
 if edition!='standard':
  require(sha(model)=='a439d49ee833e527f6af0b198d603bfb92d45ba44859e05e61d6fd66e53e0165','CAP engine calibration mismatch')
 return out
def airframe(src,edition,temp):
 original=temp/'base'
 (original/'plugins/SASLCarenado').mkdir(parents=True)
 for n in [ACF,*INPUTS]:save(original/n,src[n])
 out=plan(original)
 if edition=='standard':return out
 def run(script,*args):subprocess.run([sys.executable,HOME/'Observer'/script,*args],check=True)
 dst=temp/'out'
 for n in (ACF,'objects/'+COCKPIT,GAUGE,TEXT):save(original/n,out.get(n,src[n]))
 (dst/'objects').mkdir(parents=True)
 run('fit.py',original/ACF,dst/ACF)
 run('touch.py',original/'objects'/COCKPIT,dst/'objects'/COCKPIT)
 run('relocate.py',original/'objects',dst/'objects')
 run('gma.py',dst/GAUGE)
 for n in (ACF,'objects/'+COCKPIT,GAUGE,TEXT):out[n]=(dst/n).read_bytes()
 require(sha(src[EXT])=='1980a4bd0a6f4e62428f86ea722cf2e08c5b167cae92dd4a824ae04700afc3e7','Unexpected exterior')
 hide=b'ANIM_hide 1.00000 1.00000 Carenado/visibilities/FairingVisible'
 out[EXT]=src[EXT].replace(hide,hide+b'\r\nANIM_hide 1.00000 1.00000 rap/ct206h/cap_bare_wheels')
 for index,mark in enumerate([b'ANIM_trans_begin sim/flightmodel2/gear/tire_vertical_deflection_mtr[0]',b'ANIM_trans -0.49672 -0.56711',b'ANIM_trans 0.49283 -0.56711']):
  require(out[EXT].count(mark)==1,'Wheel anchor missing')
  out[EXT]=out[EXT].replace(mark,('ANIM_trans 0 0 0 0 1 0 0 1 rap/ct206h/gear_lift_m_'+str(index)+chr(13)+chr(10)).encode()+mark)
 require(sha(out[EXT])=='0c0de2d8bf4a779e6d8a040b49954f09ae6c95b986d61f60f5ec56cfd3b46011','Wheel patch mismatch')
 require(sha(src[BASE])=='824dbc0ee922b8bc605615f5c705d295433cba6681a4a854f5be6c731be19a3c','Unexpected paint base')
 save(original/BASE,src[BASE])
 helper=temp/'paint'
 shutil.copyfile(HOME/'paint',helper);helper.chmod(0o700)
 subprocess.run([helper,original/BASE,dst/'paint.png'],input=gzip.decompress((HOME/'colors.gz').read_bytes()),check=True)
 out[PAINT]=(dst/'paint.png').read_bytes()
 for n,p in ADD.items():
  if n!=BRIDGE or edition=='linked':out[n]=(HOME/p).read_bytes()
 return out
def inventory(root):
 backup=safe(root,STORE)
 beta=safe(root,BACKUP)
 old={}
 edition='original'
 if backup.exists() or beta.exists():
  rc=backup.exists()
  folder=backup if rc else beta
  info=json.loads(safe(folder,'files.json').read_text())
  edition=info['edition'] if rc else 'beta'
  records=info['files'] if rc else info
  allowed=[STD,CAP,CAP-{BRIDGE},CAP-{'plugins/RAPMission/ESCON-grid.json',BRIDGE}] if rc else [STD,STD-{GAUGE},STD-{MONITOR,GAUGE}]
  require(set(records) in allowed,'Invalid restore list')
  if not rc and safe(root,'.rap-observer-originals').is_dir():
   preview=json.loads((HOME/'preview.json').read_text())
   require(set(preview)==CAP-{'objects/RAPAntenna.obj','plugins/RAPMission/ESCON-grid.json'},'Preview list mismatch')
   for n,h in preview.items():
    require(digest(read(root,n))==h,'Modified preview file: '+n)
    old[n]=None
   old[EXT]=read(root,'.capgear-original')
   old[TEXT]=read(root,'.rap-observer-originals/'+Path(TEXT).name)
   require(digest(old[EXT])=='1980a4bd0a6f4e62428f86ea722cf2e08c5b167cae92dd4a824ae04700afc3e7' and digest(old[TEXT])=='061e20cfb28b6123c79c7f0b772c329bd05854db840550fbbfbd4bb20d4929b1','Damaged preview backups')
   edition='preview'
  for i,(name,(before,after)) in enumerate(records.items()):
   require(edition=="preview" or digest(read(root,name))==after and after is not None,'Modified file: '+name)
   old[name]=read(folder,str(i)+'.orig') if before else None
   require(digest(old[name])==before,'Damaged original: '+name)
 return edition,old
def run(mode,folder,edition='standard'):
 if mode in ('check','install'):check_host(edition)
 root=Path(folder).expanduser().resolve(strict=True)
 require(platform.system()=='Linux' and platform.machine()=='x86_64','Linux x86-64 required')
 require((root/'plugins/SASLCarenado/64/lin.xpl').is_file(),'Choose the extracted v1.0 aircraft folder')
 with open_lock(root),tempfile.TemporaryDirectory() as td:
  current,old=inventory(root)
  if mode=='verify':
   require(old,'No installation found')
   return 'Verified '+current+' · '+str(len(old))+' files'
  require(mode in ('install','restore','check') and edition in ('standard','cap','linked'),'Invalid action or edition')
  require(current not in ('beta','preview') or mode!='restore','Upgrade to RC1 before using this restore action')
  names=set(old)|(set() if mode=='restore' else STD if edition=='standard' else CAP)
  now={n:read(root,n) for n in names}
  src={**now,**old}
  if mode=='restore':
   require(current not in ('original','beta','preview'),'RC installation required')
   out={}
  else:
   src['CT206H_G1000_cockpit.png']=read(root,'CT206H_G1000_cockpit.png')
   if edition!='standard':src[BASE]=read(root,BASE)
   out=build(src,edition,Path(td))
   for n in out:
    require(n in {ACF,COCKPIT,'objects/'+COCKPIT,GAUGE,EXT,TEXT} or src[n] is None,'Existing file: '+n)
  if mode=='check':return 'Ready for '+edition+' from '+current
  target={n:out[n] if n in out else src[n] for n in names}
  backup=root/STORE
  with tempfile.TemporaryDirectory(dir=root,prefix='.rap-stage-') as tmp:
   new=Path(tmp)/'new';prior=Path(tmp)/'prior'
   new.mkdir()
   records={}
   for i,n in enumerate(sorted(out)):
    if src[n] is not None:save(new/(str(i)+'.orig'),src[n])
    records[n]=[digest(src[n]),sha(out[n])]
   save(new/'files.json',json.dumps(dict(version=VERSION,edition=edition,files=records)).encode())
   changed=[]
   try:
    for n in sorted(names):
     if now[n]==target[n]:continue
     require(read(root,n)==now[n],'Concurrent change: '+n)
     changed.append(n);save(root/n,target[n])
    if backup.exists():backup.rename(prior)
    if out:new.rename(backup)
   except BaseException:
    if prior.exists():prior.rename(backup)
    for n in reversed(changed):save(root/n,now[n])
    raise
  for n in sorted(names,key=len,reverse=True):
   p=(root/n).parent
   while p!=root and target[n] is None:
    try:p.rmdir()
    except OSError:break
    p=p.parent
  if not out and (root/BACKUP).exists():
   # Retain beta restore copies outside the active manifest name.
   import uuid
   (root/BACKUP).rename(root/('.rap-retired-'+uuid.uuid4().hex))
  return 'Installed RAP '+VERSION+' · '+edition if out else 'Restored original aircraft'
from contextlib import contextmanager
@contextmanager
def open_lock(root):
 fd=os.open(root,os.O_DIRECTORY)
 try:
  fcntl.flock(fd,fcntl.LOCK_EX|fcntl.LOCK_NB);yield
 finally:os.close(fd)
def gui():
 import tkinter as tk
 from tkinter import messagebox,filedialog
 w=tk.Tk();w.title('RAP XP12 • CT206H • '+VERSION)
 path=tk.StringVar();ed=tk.StringVar(value='standard')
 tk.Label(w,text='Close X-Plane and Plane Maker first. Select the extracted CT206H G1000 v1.0 folder.').pack(padx=16,pady=10)
 tk.Entry(w,textvariable=path,width=75).pack()
 tk.Button(w,text='Choose aircraft',command=lambda:path.set(filedialog.askdirectory())).pack()
 for val,title in [('standard','Standard'),('cap','CAP Mission • built-in observer'),('linked','CAP Mission • optional Air Manager bridge')]:
  tk.Radiobutton(w,text=title,value=val,variable=ed).pack(anchor='w',padx=16)
 def action(mode):
  if not path.get():return
  try:
   if mode=='restore' and not messagebox.askyesno('Restore original?',path.get()):return
   messagebox.showinfo('RAP',run(mode,path.get(),ed.get()))
  except Exception as e:messagebox.showerror('RAP',str(e))
 def sar_action(action):
  from sar import update
  try:
   aircraft=next(p for p in Path(path.get()).resolve().parents if p.name=='Aircraft')
   messagebox.showinfo('G1000 SAR',update(aircraft.parent,action))
  except StopIteration:messagebox.showerror('G1000 SAR','Choose a folder under X-Plane/Aircraft')
  except Exception as e:messagebox.showerror('G1000 SAR',str(e))
 for action_name in ('enable','disable'):
  tk.Button(w,text=action_name.title()+' 206 in installed G1000 SAR',command=lambda a=action_name:sar_action(a)).pack()
 tk.Button(w,text='Update shared CAP grids and 206 FMS protection',command=lambda:sar_action('grids')).pack()
 for m in ('check','install','verify','restore'):tk.Button(w,text=m.title(),command=lambda s=m:action(s)).pack(side='left',expand=True,pady=12)
 w.mainloop()
if __name__=='__main__':
 if len(sys.argv)==1:
  try:check_host('standard',gui=True);gui()
  except Exception as e:raise SystemExit(str(e))
 elif sys.argv[1]=='preflight' and len(sys.argv) in (2,3):
  ed=sys.argv[2] if len(sys.argv)==3 else 'standard'
  if ed not in ('standard','cap','linked'):raise SystemExit('Choose standard, cap or linked')
  try:check_host(ed)
  except Exception as e:raise SystemExit(str(e))
  print('RAP 1.0 RC1 • host dependencies available for '+ed+'. Check aircraft separately.')
 elif len(sys.argv) in (3,4):
  try:print(run(*sys.argv[1:]))
  except Exception as e:raise SystemExit(str(e))
 else:raise SystemExit('install.py check|install|verify|restore FOLDER [standard|cap|linked]')
