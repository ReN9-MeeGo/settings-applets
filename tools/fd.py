#!/usr/bin/env python3
"""fdiff.py with only the differing hunks. usage: fd.py unit name[,name...] [context]"""
import re, subprocess, sys
c = int(sys.argv[3]) if len(sys.argv) > 3 else 1
import os
MAX = int(os.environ.get('MAX', 50))
def noise(l):
    a, b = l[:60].strip(), l[63:].strip()
    if not a or not b: return False
    f = lambda s: re.sub(r'^[0-9a-f]{4}  ', '', s)
    a, b = f(a), f(b)
    if '_ABS' in a and '_ABS' in b and '.LC' in a and '.LC' in b: return True
    if 'GOTPC' in a or ('.word' in a and '.word' in b): return True
    if 'GOTOFF32' in a and 'GOTOFF32' in b: return True
    if a.split()[0] == b.split()[0] and re.match(r'(bl?|b[a-z]{2})\b', a): return True
    if a.split('\t')[0] == b.split('\t')[0] and re.search(r'\[pc, #', a) and re.search(r'\[pc, #', b): return a.split(',')[0] == b.split(',')[0]
    return False
for nm in sys.argv[2].split(','):
    o = subprocess.run(['python3', os.path.dirname(os.path.abspath(__file__)) + '/fdiff.py', sys.argv[1], nm], capture_output=True, text=True).stdout.split('\n')
    L = [l for l in o if l]
    bad = [i for i, l in enumerate(L[:-1]) if l[60:63] == ' | ' and not noise(l)]
    show = {j for i in bad for j in range(i - c, i + c + 1)}
    last = -1; cnt = 0
    for i, l in enumerate(L[:-1]):
        if i in show:
            cnt += 1
            if cnt > MAX: print('...'); break
            if i != last + 1: print('--')
            print(l[:46].ljust(46) + l[60:63] + l[63:109]); last = i
    print('##', nm, L[-1] if L else 'none', '' if bad else 'NO REAL DIFF')
