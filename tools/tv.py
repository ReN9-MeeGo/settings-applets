#!/usr/bin/env python3
"""Try source variants. usage: tv.py [-a] [-x] unit func-substring[,func2..] < variants
Blocks '@@OLD' text then '@@NEW [label]' text...; several OLD groups are tried one by one,
or all combinations with -x. Prints instruction similarity per variant; -a applies the best."""
import difflib, io, itertools, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
argv = [a for a in sys.argv[1:] if a[0] != '-']; A = '-a' in sys.argv; X = '-x' in sys.argv
unit, want = argv[0], argv[1].split(',')
sys.argv = ['x', 'no-such-unit']; o_ = sys.stdout; sys.stdout = io.StringIO()
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import objfuncs as Q, project
sys.stdout = o_
parts = re.split(r'^@@(OLD|NEW)(.*)\n', sys.stdin.read(), flags=re.M)[1:]
G = []
for k, l, b in zip(parts[0::3], parts[1::3], parts[2::3]):
    if k == 'OLD': G.append((b, []))
    else: G[-1][1].append((l.strip() or 'v%d' % (len(G[-1][1]) + 1), b))
sf = project.source(unit); src = open(sf).read()
for o, n in G: assert src.count(o) >= 1, 'OLD not found: ' + o[:80]
V = [('current', src)]
if X:
    for c in itertools.product(*[[(None, None)] + n for o, n in G]):
        s, l = src, []
        for (o, n), (lab, b) in zip(G, c):
            if lab: s = s.replace(o, b); l.append(lab)
        if l: V.append(('+'.join(l), s))
else:
    for o, n in G:
        for lab, b in n: V.append((lab, src.replace(o, b)))
D_ = os.path.dirname(sf); cmd = 'cd %s && %s -o %s/build/base/%s.o %s.cpp' % (D_, project.cxx(), os.getcwd(), unit, unit)
os.makedirs('build/try', exist_ok=True)
T = Q.funcs('build/target/%s.o' % unit)
dm = lambda F: dict(zip(F, subprocess.run(['c++filt'], input='\n'.join(F), capture_output=True, text=True).stdout.split('\n')))
D = dm(T); names = [n for n in T if any((D[n].startswith(w[1:]) if w[0] == '^' else w in D[n]) for w in want) and 'thunk' not in D[n]]
def run(a):
    i, (lab, s) = a; t = '_tv%d_%d_%s' % (os.getpid(), i, unit)
    open(D_ + '/%s.cpp' % t, 'w').write(s)
    c = cmd.replace('build/base/%s.o' % unit, 'build/try/%s.o' % t).replace(' %s.cpp' % unit, ' %s.cpp' % t).replace('/%s.cpp' % unit, '/%s.cpp' % t)
    r = subprocess.run(c, shell=True, capture_output=True, text=True); os.remove(D_ + '/%s.cpp' % t)
    if r.returncode: return lab, -1, ' '.join(x for x in r.stderr.split('\n') if 'error' in x)[:300], s
    B = Q.funcs('build/try/%s.o' % t); os.remove('build/try/%s.o' % t); res = []
    for n in names:
        if n not in B: res.append(0.0); continue
        a, b = Q.norm(T[n]), Q.norm(B[n])
        res.append(1.0 if Q.same(a, b) else min(0.9999, difflib.SequenceMatcher(None, a, b, autojunk=False).ratio()))
    return lab, sum(res) / max(1, len(res)), ' '.join('%.4f' % x for x in res), s
with ThreadPoolExecutor(2) as ex: R = list(ex.map(run, enumerate(V)))
print('functions:', ', '.join(D[n][:60] for n in names))
for lab, sc, d, s in R: print('%-28s %s' % (lab, d))
best = max(R, key=lambda r: r[1])
if A and best[1] > R[0][1]: open(sf, 'w').write(best[3]); print('applied', best[0])
