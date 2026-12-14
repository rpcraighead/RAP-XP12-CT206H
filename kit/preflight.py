"""Local compatibility checks. No aircraft or system files are changed."""
import ctypes, os, platform, sys

def check_host(edition, gui=False):
    if sys.version_info < (3,10):
        raise RuntimeError('Install Python 3.10 or newer.')
    if platform.system() != 'Linux' or platform.machine() != 'x86_64':
        raise RuntimeError('This RC1 package requires Linux x86-64.')
    libc = os.confstr('CS_GNU_LIBC_VERSION') or ''
    if not libc.startswith('glibc ') or tuple(map(int,libc.split()[1].split('.')[:2])) < (2,38):
        raise RuntimeError('The RAP monitor requires glibc 2.38 or newer. Found '+(libc or 'unknown libc'))
    if gui:
        try: import tkinter
        except ImportError: raise RuntimeError('Install Tk for Python 3 or use the command line in README.md.')
        if not (os.getenv('DISPLAY') or os.getenv('WAYLAND_DISPLAY')):
            raise RuntimeError('Use a desktop terminal or the command line in README.md.')
    if edition in ('cap','linked'):
        for name in ['libcairo.so.2','libGL.so.1'] + (['libX11.so.6','libXcomposite.so.1'] if edition=='linked' else []):
            try: ctypes.CDLL(name)
            except OSError as e: raise RuntimeError('Missing CAP dependency '+str(e)) from e
