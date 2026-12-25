#!/usr/bin/env python3
"""Print the decompiled text of functions by address: dfn.py ADDR... (from decomp/*.txt)"""
import glob, os, re, sys
R = os.getcwd()
want = {int(a, 16) for a in sys.argv[1:]}
for fn in sorted(glob.glob(R + '/decomp/*.txt')):
    for p in re.split(r'(?m)^(?=// =====)', open(fn).read()):
        m = re.match(r'// ===== ([0-9a-f]+)', p)
        if m and int(m.group(1), 16) in want:
            print(p)
