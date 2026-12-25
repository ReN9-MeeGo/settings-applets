#!/usr/bin/env python3
"""Compare the constants each function uses, in the linked files: string literals, static QString
objects (by their initialiser text) and static const char pointers (by their text). quickreport.py
ignores data symbols, so a wrong constant in a matching function only shows here.
Usage: constchk.py ORIG OURS [-v]"""
import bisect, collections, json, os, re, struct, subprocess, sys, tempfile
R = os.getcwd()
TC = os.path.expanduser('~/QtSDK/Madde/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-')
run = lambda *a: subprocess.run(a, capture_output=True, text=True).stdout
class Bin:
    def __init__(s, path):
        s.b = open(path, 'rb').read()
        s.seg = [(int(m[2], 16), int(m[1], 16), int(m[3], 16), int(m[4], 16)) for m in
                 re.findall(r'(LOAD)\s+0x(\w+) 0x(\w+) 0x\w+ 0x(\w+) 0x(\w+)', run('readelf', '-lW', path))]
        s.seg = [(v, o, fs, ms) for v, o, fs, ms in s.seg]
        t = [m for m in re.findall(r'\] (\S+)\s+\w+\s+(\w+) (\w+) (\w+)', run('readelf', '-SW', path))]
        s.text = next((int(a, 16), int(z, 16)) for n, a, o, z in t if n == '.text')
        s.plt = {}
        s.q = {}
    def off(s, a):
        for v, o, fs, ms in s.seg:
            if v <= a < v + fs: return a - v + o
    def word(s, a):
        o = s.off(a); return None if o is None or o + 4 > len(s.b) else struct.unpack_from('<I', s.b, o)[0]
    def cstr(s, a):
        o = s.off(a)
        if o is None: return None
        e = s.b.find(b'\0', o)
        t = s.b[o:e]
        return t.decode('latin1') if t and all(9 <= c < 127 for c in t) else None
def disas(path, B):
    L = []; f = tempfile.mktemp('.bin')
    run(TC + 'objcopy', '-O', 'binary', '-j', '.text', path, f)
    for l in run(TC + 'objdump', '-D', '-z', '-b', 'binary', '-m', 'arm', '--adjust-vma=0x%x' % B.text[0], '--no-show-raw-insn', f).split('\n'):
        m = re.match(r'\s*([0-9a-f]+):\t(\S+)\s*(.*)', l)
        if m: L.append((int(m[1], 16), m[2], re.sub(r'\s*;.*', '', m[3])))
    return sorted(L)
def simulate(B, ins, events, calls=None):
    r = {}
    for a, op, args in ins:
        x = [y.strip() for y in args.split(',')]
        m = re.match(r'(movw|movt|mov|add|ldr|sub|mvn)(\w\w)?$', op)
        d = x[0] if x else ''
        if op in ('bl', 'blx', 'b'):
            if op != 'b':
                if calls is not None: calls.append((r.get('r0'), r.get('r1'), args))
                for k in ('r0', 'r1', 'r2', 'r3', 'ip', 'lr'): r.pop(k, None)
            continue
        if not m:
            m3 = re.match(r'(\w+), \[fp, #(-\d+)\]$', args)
            if op == 'str' and m3: r['fp' + m3[2]] = r.get(m3[1])
            if op[:3] in ('str', 'cmp', 'tst', 'teq', 'pus'): continue
            if op.startswith('ldm') or op.startswith('pop'): continue
            r.pop(d, None); continue
        k = m[1]; imm = re.search(r'#(-?\d+)', args); v = None
        if k == 'movw' and imm: v = int(imm[1]); r[d] = v; continue
        if k == 'movt' and imm:
            if r.get(d) is not None: v = r[d] & 0xffff | int(imm[1]) << 16
        elif k == 'mov' and len(x) == 2 and not x[1].startswith('#'): r[d] = r.get(x[1]); continue
        elif k in ('add', 'sub') and imm and len(x) == 3 and r.get(x[1]) is not None:
            v = r[x[1]] + int(imm[1]) * (1 if k == 'add' else -1)
        elif k == 'ldr':
            m2 = re.match(r'\w+, \[(\w+)(?:, #(-?\d+))?\]', args)
            if m2 and m2[1] == 'pc': v = B.word(a + 8 + int(m2[2] or 0))
            elif m2 and m2[1] == 'fp': v = None; r[d] = r.get('fp%s' % m2[2]); continue
            elif m2 and r.get(m2[1]) is not None:
                w = r[m2[1]] + int(m2[2] or 0); events.append(w); r[d] = None; continue
        r[d] = v
        if v is not None and v > 0x8000: events.append(v)
def describe(B, a):
    if a in B.q: return 'Q' + repr(B.q[a])
    o = B.off(a)
    if o is None: return None
    if B.text[0] <= a < B.text[0] + B.text[1]: return None
    w = B.word(a)
    if a % 4 == 0 and w and B.off(w) is not None and not B.text[0] <= w < B.text[0] + B.text[1]:
        t = B.cstr(w)
        if t and len(t) > 2 and t[0] != '|': return repr(t)
    t = B.cstr(a)
    return repr(t) if t and len(t) > 4 and t[0] != '|' else None
def load(path, funcs):
    B = Bin(path); L = disas(path, B); A = [x[0] for x in L]; code = {}
    for n, (s, z) in funcs.items():
        code[n] = L[bisect.bisect_left(A, s):bisect.bisect_left(A, s + z)]
    for n in funcs:
        if '_GLOBAL_' in n:
            c = []; simulate(B, code[n], [], c)
            for r0, r1, t in c:
                if r0 and r1 and B.off(r1) is not None and B.cstr(r1) is not None: B.q.setdefault(r0, B.cstr(r1))
    return B, code
def main():
    orig, ours = sys.argv[1:3]
    FI = json.load(open('data/funcinfo.json'))
    T = {f['name']: (int(a, 16), f['size']) for a, f in FI.items()}
    O = {}
    for l in run(TC + 'nm', '-S', ours).split('\n'):
        p = l.split()
        if len(p) == 4 and p[2] in 'tTwW': O[p[3]] = (int(p[0], 16), int(p[1], 16))
    if '_GLOBAL_' in ''.join(O):      # local initialisers share no names across files, take all
        for l in run(TC + 'nm', '-S', ours).split('\n'):
            p = l.split()
            if len(p) == 4 and '_GLOBAL_' in p[3]: O[p[3] + '@' + p[0]] = (int(p[0], 16), int(p[1], 16))
    X, cx = load(orig, T); Y, cy = load(ours, O)
    print('static QStrings: %d / %d' % (len(X.q), len(Y.q)))
    bad = n = tot = 0
    for f in T:
        if f not in O or '_GLOBAL_' in f: continue
        e1, e2 = [], []
        simulate(X, cx[f], e1); simulate(Y, cy[f], e2)
        a = [d for d in (describe(X, v) for v in e1) if d]; b = [d for d in (describe(Y, v) for v in e2) if d]
        n += 1; tot += len(a)
        ca, cb = collections.Counter(a), collections.Counter(b)
        if ca != cb:
            bad += 1
            print(run('c++filt', f).strip()); print('   target only', sorted((ca - cb).elements())); print('   ours only  ', sorted((cb - ca).elements()))
        elif a != b and '-v' in sys.argv: print(run('c++filt', f).strip(), 'ORDER')
    print('%d functions, %d constants, %d functions differ' % (n, tot, bad))
main()
