#!/usr/bin/env python3
"""Search a function order in src/<unit>.cpp that makes more functions match and brings .text closer to
the order of the target (gcc 4.4 emits functions in about reverse source order, which decides
inlining and operand order). usage: ordfit.py [-m MINUTES] unit...   (rewrites the source on a gain)"""
import difflib, io, os, random, re, subprocess, sys, tempfile, time
from concurrent.futures import ThreadPoolExecutor
argv = sys.argv[1:]; mins = 10.0
if argv[0] == '-m': mins = float(argv[1]); argv = argv[2:]
sys.argv = ['x', 'no-such-unit']; o_ = sys.stdout; sys.stdout = io.StringIO(); sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import objfuncs as Q, project
sys.stdout = o_
TC = os.path.expanduser('~/QtSDK/Madde/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-')
def text(o):
    r = {}
    for l in subprocess.run([TC + 'nm', '-n', o], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) == 3 and p[1] in 'tT' and not p[2].startswith(('$', '_GLOBAL', 'T.', '.L', '_ZThn', 'FUN')): r.setdefault(p[2], int(p[0], 16))
    return sorted(r, key=r.get)
D = re.compile(r'^(?!static const|using|namespace|class|struct|enum|template|extern|typedef|Q_[A-Z]*_*[A-Z]*\(|M_|#|//|\s|\}|\{)[^\n;=]*\(')
def split(s):
    L = s.split('\n'); out = []; i = 0; first = None; pend = []
    while i < len(L):
        if D.match(L[i]):
            j = i
            while not L[j].startswith('}'):
                j += 1
                if L[j - 1].rstrip().endswith(';') and not L[j - 1].startswith(' '): break
            else:
                k = i
                while k and L[k - 1].startswith('//'): k -= 1
                if first is None: first = k
                out.append(('\n'.join(L[k:j + 1]), L[i])); i = j + 1; continue
        if first is not None and L[i].strip() and not L[i].startswith('//'): raise SystemExit('stray line %d: %s' % (i + 1, L[i]))
        i += 1
    t = L[k + len(out[-1][0].split('\n')):]
    return '\n'.join(L[:first]), out, '\n'.join(x for x in t if x.strip())
for u in argv:
    sf = project.source(u); pre, B, end = split(open(sf).read())
    D_ = os.path.dirname(sf); cmd = ('cd %s && %s -o %s/build/base/%s.o %s.cpp' % (D_, project.cxx(), os.getcwd(), u, u)).replace(' -g ', ' ')
    T = Q.funcs('build/target/%s.o' % u); TN = {n: Q.norm(x) for n, x in T.items()}; want = {n: i for i, n in enumerate(text('build/target/%s.o' % u))}
    os.makedirs('build/try', exist_ok=True); seen = {}; t0 = time.time()
    def score(p):
        p = tuple(p)
        if p in seen: return seen[p]
        t = tempfile.mktemp('', '_of_' + u, D_); b = os.path.basename(t); open(t + '.cpp', 'w').write(pre + '\n' + '\n\n'.join(B[k][0] for k in p) + '\n' + end + '\n' * bool(end))
        c = cmd.replace('build/base/%s.o' % u, 'build/try/%s.o' % b).replace(' %s.cpp' % u, ' %s.cpp' % b).replace('/%s.cpp' % u, '/%s.cpp' % b)
        r = subprocess.run(c, shell=True, capture_output=True, text=True); os.remove(t + '.cpp'); o = 'build/try/%s.o' % b
        if r.returncode: seen[p] = (10**9, 0, ()); return seen[p]
        F = Q.funcs(o); x = [want[n] for n in text(o) if n in want]; os.remove(o)
        bad = [n for n in T if n in F and not Q.same(TN[n], Q.norm(F[n]))]
        miss = sum(len(TN[n]) for n in bad) + 3 * sum(len(TN[n]) for n in T if n not in F and not n.startswith('T.'))
        inv = sum(x[i] > x[j] for i in range(len(x)) for j in range(i + 1, len(x)))
        seen[p] = (miss, inv, tuple(bad)); return seen[p]
    nm = subprocess.run(['c++filt'], input='\n'.join(sorted(want, key=want.get)), capture_output=True, text=True).stdout.split('\n')
    def rank(sig):
        n = re.sub(r'\(.*', '', sig).split(' ')[-1].strip('*&'); args = sig.split('(', 1)[1]
        c = [(abs(x.count(',') - args.count(',')), i) for i, x in enumerate(nm) if re.sub(r'\(.*', '', x) == n]
        return min(c)[1] if c else None
    ks = []; last = 0
    for b, s in B:
        k = rank(s); last = k if k is not None else last + .001; ks.append(last)
    now = list(range(len(B))); s0 = score(now); print(u, 'now', s0[:2], flush=True)
    rev = sorted(now, key=lambda i: -ks[i]); s1 = score(rev); print(u, 'reversed target order', s1[:2], flush=True)
    key = lambda s: s[0] + 2 * s[1]
    best, bs = (now, s0) if key(s0) <= key(s1) else (rev, s1); R = random.Random(1); wide = 4
    with ThreadPoolExecutor(3) as ex:
        while bs[0] and time.time() - t0 < 60 * mins:
            C = []
            for _ in range(6):
                q = list(best)
                for _ in range(R.choice((1, 1, 1, 2))):
                    i = R.randrange(len(q)); x = q.pop(i); q.insert(max(0, min(len(q), i + R.choice((-1, 1)) * R.randint(1, max(2, len(q) // 2)))), x)
                C.append(q)
            for q, s in zip(C, ex.map(score, C)):
                if key(s) <= key(bs):
                    if key(s) < key(bs): print(u, '%4ds' % (time.time() - t0), s[:2], flush=True)
                    best, bs = q, s
    if key(bs) < key(s0):
        open(sf, 'w').write(pre + '\n' + '\n\n'.join(B[k][0] for k in best) + '\n' + end + '\n' * bool(end))
    print(u, 'end', bs[:2], 'WRITTEN' if key(bs) < key(s0) else 'unchanged', ' '.join(subprocess.run(['c++filt'], input='\n'.join(bs[2]), capture_output=True, text=True).stdout.split('\n'))[:600], flush=True)
