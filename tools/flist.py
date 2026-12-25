#!/usr/bin/env python3
"""List the target's functions in a range: address, size, name, how it was named.
Usage: flist.py START END (hex)"""
import json, os, sys
H = os.path.dirname(os.path.abspath(__file__))
fi = json.load(open('data/funcinfo.json'))
lo, hi = (int(x, 16) for x in sys.argv[1:3])
for a in sorted(fi):
    if lo <= int(a, 16) < hi:
        f = fi[a]
        print(a[3:], '%5d' % f['size'], (f.get('demangled') or f['name'])[:110], '|', f.get('class'), f.get('class_from') or f.get('evidence') or '')
