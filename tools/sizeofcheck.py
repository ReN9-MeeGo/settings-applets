#!/usr/bin/env python3
"""sizeof of our classes against every `operator new(N)` + ctor site of the target binary.

Usage: sizeofcheck.py [-v]   (repo root, after `make target`)
A class whose sizeof is smaller than the target's allocation overflows the heap when the
original's size is what a caller allocates or our ctor writes the original's fields.
Classes are looked up in the headers of the target; others are skipped."""
import collections, glob, os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from newsizes import scan
import project

verbose = '-v' in sys.argv
T = collections.defaultdict(set)
for o in sorted(glob.glob('build/target/*.o')):
    for k, v in scan(o).items():
        T[k] |= {n for n, f in v}

hdr = {}
for h in project.headers():
    for m in re.finditer(r'^class\s+(?:\w+_EXPORT\s+)?(\w+)\s*(?::|\{|$)', open(h, errors='replace').read(), re.M):
        hdr.setdefault(m.group(1), []).append(h)
# A class can have a stale draft header in another directory: prefer the header next to
# its .cpp, then the biggest one.
hdr = {c: os.path.basename(max(hs, key=lambda h: (os.path.exists(h[:-2] + '.cpp'), os.path.getsize(h))))
       for c, hs in hdr.items()}
groups = collections.defaultdict(list)
for cls in T:
    if '<' in cls or '::' in cls or cls not in hdr:
        continue
    groups[hdr[cls]].append(cls)

cmd = project.cxx()
ours = {}
for h, classes in sorted(groups.items()):
    src = '#include "%s"\n' % h + ''.join(
        'template<int N> struct SZ_%s; SZ_%s<sizeof(%s)> sz_%s;\n' % (c, c, c, c) for c in classes)
    open('build/szcheck.cpp', 'w').write(src)
    line = cmd + ' -fsyntax-only build/szcheck.cpp'
    err = subprocess.run(line, shell=True, capture_output=True, text=True).stderr
    for c, n in re.findall(r'SZ_(\w+)<(\d+)', err):
        ours[c] = int(n)
    for c in classes:
        if c not in ours and verbose:
            print('?    %-36s %s: no sizeof (%s)' % (c, h, 'header error' if 'error' in err else ''))
bad = 0
for cls in sorted(T):
    if cls not in ours:
        continue
    t = T[cls]
    flag = 'SMALL' if ours[cls] < max(t) else ('BIG' if ours[cls] > max(t) else '')
    if flag or verbose:
        print('%-5s %-36s target new %s, our sizeof %d' % (flag, cls, sorted(t), ours[cls]))
    bad += bool(flag)
print('%d classes checked, %d differ' % (len(ours), bad))
