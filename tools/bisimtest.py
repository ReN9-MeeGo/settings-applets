#!/usr/bin/env python3
"""Self-test of bisim.py.
Usage: bisimtest.py UNIT NAME [STEP] [bisim options]   change every STEP-th word of a matching
         function, one at a time, and expect DIFFERENT. The changes that are not found are listed;
         they have to be harmless (a leftover register, a branch to an equal block).
       bisimtest.py -all [UNIT...]   run bisim on all functions that match; every one has to be equal."""
import json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, H)
def run(*x):
    try: return subprocess.run([sys.executable, H + '/bisim.py'] + list(x), capture_output=True, text=True, timeout=300)
    except subprocess.TimeoutExpired as e: return subprocess.CompletedProcess(x, 9, 'TIMEOUT', '')
P = ThreadPoolExecutor(2)

if '-all' in sys.argv:
    import objfuncs
    J = []
    for u in [a for a in sys.argv[1:] if a[0] != '-'] or json.load(open('data/units.json')):
        if not os.path.exists('build/base/%s.o' % u): continue
        B, T = objfuncs.load('build/base/%s.o' % u), objfuncs.load('build/target/%s.o' % u)
        J += [(u, n) for n in T if n in B and objfuncs.compare(B[n], T[n]) == 'ok']
    bad = 0
    for (u, n), r in zip(J, P.map(lambda j: run(*j), J)):
        if 'RESULT: equal' in r.stdout: continue
        bad += 1; L = [l for l in r.stdout.split('\n') if 'PROBLEM' in l]
        print(u, n, (L[0].strip()[:200] if L else r.stderr.strip().split('\n')[-1]))
    print('%d matching functions, bisim says equal for %d' % (len(J), len(J) - bad)); sys.exit()

opts = [a for a in sys.argv[1:] if a[0] == '-']; a = [x for x in sys.argv[1:] if x[0] != '-']
unit, name, step = a[0], a[1], int(a[2]) if len(a) > 2 else 1
r = run(unit, name, *opts).stdout; print(r.split('\n')[0]); assert 'RESULT: equal' in r, r
n = int(re.search(r'O: \d+ of (\d+) words', r).group(1))
dead = {int(x, 16) // 4 for x in re.search(r'O: .*not:(.*)', r).group(1).split()}
L = [i for i in range(0, n, step) if i not in dead]; miss = 0
for i, q in zip(L, P.map(lambda i: run(unit, name, '-m%d' % i, *opts), L)):
    m = re.search(r'mutant.*', q.stdout)
    if 'RESULT: equal' in q.stdout: miss += 1; print('  not found:', m.group(0) if m else i)
    elif 'Traceback' in q.stderr: print('  crash, counted as found:', m and m.group(0), q.stderr.strip().split('\n')[-1])
print('%d changes found, %d not found; %d words are never executed (literals)' % (len(L) - miss, miss, n - len(L) if step == 1 else len(dead)))
