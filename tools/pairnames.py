#!/usr/bin/env python3
"""Name the target's unnamed functions from our build.

1. Per unit, unnamed target functions and our unpaired functions are aligned in address order,
   scored by equality of the code (names aside) or instruction similarity.
2. From every function that is equal except for names, the FUN_ callees take our names.
Usage: pairnames.py [--apply] [--min 0.8] [unit...]   (no unit: every built unit)
--apply writes data/manual_names.json; then run "make rescan" and repeat until nothing is new."""
import difflib, json, os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import objfuncs
from objfuncs import OPEN, compare

args = sys.argv[1:]
mn = 0.8
if '--min' in args:
    k = args.index('--min'); mn = float(args[k + 1]); del args[k:k + 2]
apply = '--apply' in args
want = [a for a in args if a != '--apply']
fi = json.load(open('data/funcinfo.json'))
addr = {f['name']: a for a, f in fi.items()}
have = set(addr)
new, fixed = {}, set()


def put(t, b, why, force=False):
    if not (OPEN.search(t) or force) or b.startswith(('T.', '_GLOBAL_', '?')) or t not in addr:
        return
    a = addr[t]
    if a in new and new[a][0] != b:
        print('CONFLICT %s: %s / %s (%s)' % (a, new[a][0], b, why))
    elif b not in have or b.startswith('__tcf_'):      # every unit has its own __tcf_0
        new.setdefault(a, (b, why)); have.add(b)


def key(f):
    return [x if isinstance(x, int) else (x[0], x[1], x[2] if x[0] == 'ref' else '',
            x[3][1] if x[0] == 'ref' and x[3][0] in ('str', 'in') else '') for x in f.toks]


def score(b, t):
    c = compare(b, t)
    if c != 'differs':
        return 2.0
    if min(b.size, t.size) < 0.5 * max(b.size, t.size):
        return 0
    r = difflib.SequenceMatcher(None, key(b), key(t), autojunk=False).ratio()
    return r if r >= mn else 0


for u in json.load(open('data/units.json')):
    if want and u not in want or not os.path.exists('build/base/%s.o' % u):
        continue
    B, T = objfuncs.load('build/base/%s.o' % u), objfuncs.load('build/target/%s.o' % u)
    for n, f in T.items():
        if n in B and compare(B[n], f) == 'names':
            for x, y in zip(B[n].toks, f.toks):
                if isinstance(x, tuple) and x != y:
                    if x[0] == 'br': put(y[2], x[2], 'called by ' + n)
                    elif x[3][0] == 'sym' and y[3][0] == 'sym': put(y[3][1], x[3][1], 'used by ' + n)
    # The moc strings cannot tell "T" from "const T &": correct those names where the code agrees.
    for n, f in T.items():
        g = B.get(n)
        if not n.endswith('11qt_metacallEN11QMetaObject4CallEiPPv') or not g or len(g.toks) != len(f.toks) or compare(g, f) != 'differs':
            continue
        d = [(x, y) for x, y in zip(g.toks, f.toks) if x != y]
        if all(isinstance(x, tuple) and isinstance(y, tuple) and x[0] == y[0] == 'br' for x, y in d):
            for x, y in d:
                ev = fi.get(addr.get(y[2]), {}).get('evidence', [])
                put(y[2], x[2], 'called by ' + n, set(ev) <= {'signal', 'moc-slot'} or y[2] in fixed)
                fixed.add(y[2])
    ub = [f for n, f in B.items() if n not in T and (n not in have or n.startswith('__tcf_'))]
    ut = [f for n, f in T.items() if n not in B and OPEN.search(n)]
    if not ub or not ut:
        continue
    m, n = len(ub), len(ut)
    S = [[score(x, y) for y in ut] for x in ub]
    D = [[0.0] * (n + 1) for _ in range(m + 1)]
    for i in range(m - 1, -1, -1):
        for j in range(n - 1, -1, -1):
            D[i][j] = max(D[i + 1][j], D[i][j + 1], D[i + 1][j + 1] + S[i][j] if S[i][j] else 0)
    i = j = 0
    while i < m and j < n:
        if S[i][j] and D[i][j] == D[i + 1][j + 1] + S[i][j]:
            put(ut[j].name, ub[i].name, '%s %.2f' % (u, S[i][j])); i += 1; j += 1
        elif D[i][j] == D[i + 1][j]:
            i += 1
        else:
            j += 1
dm = subprocess.run(['c++filt'], input='\n'.join(b for b, w in new.values()), capture_output=True, text=True).stdout.split('\n')
for (a, (b, w)), d in sorted(zip(new.items(), dm)):
    print('%s %s   [%s]' % (a, d, w))
print(len(new), 'new names')
if apply and new:
    p = 'data/manual_names.json'
    M = json.load(open(p)) if os.path.exists(p) else {}
    M.update({a: b for a, (b, w) in new.items()})
    json.dump(dict(sorted(M.items())), open(p, 'w'), indent=1)
