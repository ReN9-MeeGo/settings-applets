#!/usr/bin/env python3
"""Apply "// objdiff-rename: OLD NEW" lines of a source to its object file.
Usage: rename.py <objcopy> <obj> <src>. OLD "T.*" is the object's only T.nnn symbol, "T.@N" the
N-th one (from 0) in address order."""
import re, subprocess, sys
objcopy, obj, src = sys.argv[1:4]
pairs = re.findall(r'^// objdiff-rename: (\S+) (\S+)$', open(src).read(), re.M)
if not pairs:
    sys.exit(0)
nm = objcopy[:-len('objcopy')] + 'nm'
syms = subprocess.run([nm, '-n', obj], capture_output=True, text=True).stdout.split()
clones = [s for s in syms if re.fullmatch(r'T\.\d+', s)]
args = []
for old, new in pairs:
    if old == 'T.*':
        if len(clones) != 1:
            sys.exit('%s: T.* needs exactly one clone, found %s' % (src, clones))
        old = clones[0]
    if old.startswith('T.@'):
        old = clones[int(old[3:])]
    args.append('--redefine-sym=%s=%s' % (old, new))
subprocess.run([objcopy] + args + [obj], check=True)
