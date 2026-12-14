"""Optional integration for the CAP-VSAR MO Station. Preserve the two installed revisions."""
from pathlib import Path
import hashlib,sys
def change(s,a,b):
 if s.count(a)!=1:raise ValueError('Unexpected source version')
 return s.replace(a,b)
def gma(s):
 s=change(s,'local function effective_audio(id)','''-- The RAP dual-panel profile only applies with an active 206 bridge.
local rap206 = false
local disabled = {split=true,pa=true,adf=true,dme=true,play=true}
local df_monitor = si_variable_create("rap_gma_df_monitor","BOOL",true)
local function route_df()
    si_variable_write(df_monitor, not rap206 or
        (st.powered and not st.self_test and st.audio.aux == true))
end
local function effective_audio(id)''')
 s=change(s,'local function push_audio()','local function push_audio()\n    route_df()')
 s=change(s,'local function toggle_audio(id)','local function toggle_audio(id)\n    if rap206 and id == st.mic then return end')
 s=change(s,'local function annunciated(id)','local function annunciated(id)\n    if rap206 and disabled[id] then return false end')
 s=change(s,'if k.id ~= "play" and st.playback_active then','if rap206 and disabled[k.id] then return end\n            if k.id ~= "play" and st.playback_active then')
 s=change(s,'    st.powered = powered','''    st.powered = powered
    if rap206 and not powered then
        xpl_command(CMD_MIC.com2)
        for id, ref in pairs(DR) do
            xpl_dataref_write(ref,"INT",id=="com2" and 1 or 0)
        end
    end
    if not powered then route_df() end''')
 s=change(s,'    st.self_test = true','    st.self_test = true\n    route_df()')
 return s+'''
xpl_dataref_subscribe("rap/mo/live","INT",function(v)
    local active = v == 1
    if active == rap206 then return end
    rap206 = active
    if active then
        st.split, st.pa, st.audio.adf, st.audio.dme = false,false,false,false
        st.audio[st.mic] = true
        if st.playback_active then stop_playback() end
    end
    route_df()
    if st.powered and not st.self_test then push_mic() end
    refresh()
end)
'''
def df(s):
 return change(s,'local function sync_audio()\n    df_audio.update(st.power','local aux_monitor = true\nlocal function sync_audio()\n    df_audio.update(aux_monitor and st.power')+'''
si_variable_subscribe("rap_gma_df_monitor","BOOL",function(v)
    aux_monitor = (v == true or v == 1)
    sync_audio()
end)
'''
def run(root,mode):
 jobs=[]
 for uuid,sha,apply in [('1337420b-7420-4843-80eb-9d10c57a97d1','1219327a8938b0f61e11e0299e42bc8eca93fdb39a559e65cf3d3909e8a61fd7',gma),('d783d409-9bfa-49f2-ad5d-883af29848d6','41fea9f62ff7888700aa83f6c37688a30afa962e84ae48af6da9c06093fefc02',df)]:
  p=root/uuid/'logic.lua'
  b=p.with_name('logic.pre-rap206.bak')
  old=b.read_bytes() if b.exists() else p.read_bytes()
  if hashlib.sha256(old).hexdigest()!=sha:raise ValueError(f'Unsupported revision {uuid}')
  new=apply(old.decode()).encode()
  if p.read_bytes() not in (old,new):raise ValueError(f'Locally edited {uuid}')
  jobs.append((p,b,old,new))
 for p,b,old,new in jobs:
  if mode=='check':continue
  if not b.exists():b.write_bytes(old)
  t=p.with_suffix('.rap-new')
  with t.open('xb') as f:f.write(old if mode=='restore' else new)
  t.replace(p)
 print('CAP-VSAR MO Station',mode,'complete')
if __name__=='__main__':
 if len(sys.argv)!=3 or sys.argv[1] not in ('check','install','restore'):sys.exit('airmanager.py check|install|restore OPEN_DIRECTORY')
 run(Path(sys.argv[2]),sys.argv[1])
