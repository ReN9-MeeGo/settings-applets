#!/usr/bin/env python3
"""Symlink the original's NEEDED libraries into build/linklibs and print the -l flags in
the original order (g++ adds the C and C++ runtime itself).
Usage: linklibs.py <orig.so> <lib dir>..."""
import os, re, subprocess, sys

orig, dirs = sys.argv[1], sys.argv[2:]
RUNTIME = ('libstdc++.so.6', 'libm.so.6', 'libgcc_s.so.1', 'libc.so.6')
dyn = subprocess.run(['readelf', '-d', orig], capture_output=True, text=True).stdout
out = os.path.abspath('build/linklibs')
os.makedirs(out, exist_ok=True)
flags = ['-L' + out]
for so in re.findall(r'\(NEEDED\).*\[(.*)\]', dyn):
    if so in RUNTIME:
        continue
    name = so[3:so.index('.so')]
    if name != 'pthread':     # libpthread.so is a linker script in the sysroot
        src = next((os.path.join(d, so) for d in dirs if os.path.exists(os.path.join(d, so))), None)
        if src is None:
            sys.exit('linklibs: %s not found' % so)
        p = os.path.join(out, 'lib%s.so' % name)
        if not os.path.lexists(p):
            os.symlink(os.path.realpath(src), p)
    flags.append('-l' + name)
print(' '.join(flags))
