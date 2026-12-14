#!/usr/bin/env python3
"""Realism Augmentation Pack - XP12 | CT206H G1000 v1.0"""
from pathlib import Path
import hashlib
import json
import lzma
import os
import platform
import shutil
import sys
import tempfile

HOME = Path(__file__).resolve().parent
ACF = 'CT206H_G1000.acf'
COCKPIT = 'CT206H_G1000_cockpit.obj'
IMAGE = 'CT206H_G1000_cockpit.png'
PANEL = 'objects/panel.png'
MONITOR = 'plugins/RAP/lin_x64/RAP.xpl'
BACKUP = '.rap-xp12-backup'
GAUGE = 'objects/CT206H_G1000_GAU_CLASSIC.obj'
BAD = b'sim/cockpit2/gauges/actuator/artificial_horizon_adjust_deg_pilot'
GOOD = BAD.replace(b'/actuator/', b'/actuators/')
INPUTS = {
    GAUGE:'d7693c8a9b236fd8c57f6874a71808bc8f990c1c35c2414a717c3476bd507852',
    COCKPIT: '2d94159aff547626c82a9a12d3407b96942a500e9ed43186a2b9534a2f90245b',
    'objects/'+COCKPIT: '7a5989f711672c5bebdd59420d53b8e90b50c0a2424ec2daf111abfe3065ad23',
    IMAGE:'9f69106800020b41114258d6f9b1f4977059317d7498206f97765e8820a435fd',
}
COMMANDS = {
    b'noCarenado/Switch/pitchTrimDown': b'sim/flight_controls/pitch_trim_down',
    b'Carenado/Switch/pitchTrimDown': b'sim/flight_controls/pitch_trim_down',
    b'Carenado/Switch/pitchTrimUp': b'sim/flight_controls/pitch_trim_up',
    b'Carenado/Autopilot/C_AP_disconect': b'sim/autopilot/ap_disc_trim_interrupt',
    b'Carenado/popup/PFD': b'sim/GPS/g1000n1_popup',
    b'Carenado/popup/MFD': b'sim/GPS/g1000n3_popup',
}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def safe(root, name):
    path = root/name
    require(not path.is_symlink() and path.resolve()==path and path.is_relative_to(root) and ".." not in Path(name).parts, 'Symlink or unsafe path: '+name)
    return path


def layout(data, recipe):
    # Map the purchaser's original XP11 property values into Plane Maker's
    # XP12 layout. Negative references request nine-decimal formatting.
    text = data.decode('utf-8')
    src = [line.split(' ',2)[2] for line in text.splitlines() if line.startswith('P ')]
    tail = text.replace('\r\n','\n').split('PROPERTIES_END',1)[1]
    lines = ['I','1200 Version','ACF','','PROPERTIES_BEGIN']
    for key, op in recipe['fields']:
        value = op if isinstance(op,str) else src[op] if op>=0 else format(float(src[-1-op]),'.9f')
        lines.append('P '+key+' '+value)
    out = ('\n'.join(lines)+'\nPROPERTIES_END'+tail).encode()
    require(sha(out)==recipe['target'], 'Conversion checksum mismatch')
    return out


def plan(root):
    recipe = json.loads(lzma.decompress((HOME/'layout.xz').read_bytes()))
    original = {}
    for name, digest in {ACF:recipe['src'],**INPUTS}.items():
        data = safe(root,name).read_bytes()
        require(sha(data)==digest, 'Expected unmodified CT206H G1000 XP11 v1.0: '+name)
        original[name] = data
    require((root/'plugins/SASLCarenado').is_dir(), 'Missing Carenado plugin folder')
    out = {ACF:layout(original[ACF],recipe),PANEL:original[IMAGE]}
    out[GAUGE] = original[GAUGE].replace(BAD,GOOD)
    for name in [COCKPIT,'objects/'+COCKPIT]:
        data = original[name]
        for old,new in COMMANDS.items():
            data = data.replace(old,new)
        out[name] = data
    if sys.platform.startswith('linux') and platform.machine()=='x86_64':
        out[MONITOR] = (HOME/'Monitor.xpl').read_bytes()
    for name in out:
        path = safe(root,name)
        require(name in original or not path.exists(), 'Will not overwrite existing '+name)
    return out


def write(path,data):
    path.parent.mkdir(exist_ok=True,parents=True)
    with tempfile.NamedTemporaryFile(dir=path.parent,delete=False) as tmp:
        tmp.write(data)
    try:
        os.replace(tmp.name,path)
    finally:
        Path(tmp.name).unlink(missing_ok=True)


