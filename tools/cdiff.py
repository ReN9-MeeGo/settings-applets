#!/usr/bin/env python3
"""Short instruction diff of the non-matching functions, target (-) against ours (+): branch
offsets, pool offsets and refcount loops are left out, literals are shown at their load.
Usage: cdiff.py [-n CONTEXT] [-m MAXLINES] <unit> [name-substring|^prefix]   (no name: all that differ)"""
import difflib, os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
TC = os.path.expanduser('~/QtSDK/Madde/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-')
a = sys.argv[1:]; ctx = 1; mx = 60
while a[0] in ('-n', '-m'):
    if a[0] == '-n': ctx = int(a[1])
    else: mx = int(a[1])
    a = a[2:]


def funcs(o):
    F = {}; cur = None
    t = subprocess.run([TC + 'objdump', '-drz', '--no-show-raw-insn', o], capture_output=True, text=True).stdout
    for l in t.split('\n'):
        m = re.match(r'^([0-9a-f]+) <(.*)>:$', l)
        if m: cur = F.setdefault(m.group(2), []); base = int(m.group(1), 16); continue
        if cur is None: continue
        m = re.match(r'^\s*([0-9a-f]+):\s+(R_ARM_\w+)\s+(\S+)', l)
        if m:
            if cur: cur[-1][2] = m.group(2) + ' ' + m.group(3)
            continue
        m = re.match(r'^\s*([0-9a-f]+):\t(.*)', l)
        if m: cur.append([int(m.group(1), 16) - base, m.group(2).split('\t;')[0].replace('\t', ' ').strip(), None])
    return F


def norm(L):
    pool = {o: (r or i) for o, i, r in L if i.startswith('.word') or r and not re.search('PLT32|CALL|JUMP24', r)}
    out = []; k = 0
    while k < len(L):
        o, i, r = L[k]; k += 1
        if o in pool: continue
        if i.startswith('ldrex') and k + 3 < len(L) and L[k + 3][1].startswith('bne'):
            out.append('REF%s %s' % ('++' if L[k][1].startswith('add') else '--', i.split('[')[1].rstrip(']'))); k += 4; continue
        if re.match(r'bl?\w* ', i) and not i.startswith('bx') and not i.startswith('bic'):
            i = i.split(' ')[0] + ' ' + (r.split()[1] if r else '.')
        m = re.match(r'(v?ldr\w*) (\w+), \[pc, #(-?\d+)\]', i)
        if m:
            v = pool.get(o + 8 + int(m.group(3)), '?')
            v = re.sub(r'(R_ARM_\w+) (\.LC|\.LANCHOR|\.L|\.rodata|\.data|\.bss|\.text|_ZL|\S*\+0x)\S*', r'\1 *', v)
            i = '%s %s, =%s' % (m.group(1), m.group(2), 'GOT' if 'GOTPC' in v else v.replace('R_ARM_', ''))
        out.append(i)
    return out


u = a[0]; w = a[1] if len(a) > 1 else None
T, B = funcs('build/target/%s.o' % u), funcs('build/base/%s.o' % u)
names = list(T)
dem = dict(zip(names, subprocess.run(['c++filt'], input='\n'.join(names), capture_output=True, text=True).stdout.split('\n')))
import objfuncs
Q = [objfuncs.load("build/%s/%s.o" % (d, u)) for d in ("base", "target")]
same_code = lambda u, n: objfuncs.clean(n) in Q[0] and objfuncs.clean(n) in Q[1] and objfuncs.compare(*(q[objfuncs.clean(n)] for q in Q)) != "differs"
for n in names:
    d = dem[n]
    if w and not (d.startswith(w[1:]) if w[0] == '^' else w in d): continue
    if n not in B: print('## %s: missing' % d); continue
    if not w and same_code(u, n): continue
    x, y = norm(T[n]), norm(B[n])
    L = [l for l in difflib.unified_diff(x, y, lineterm='', n=ctx)][2:]
    print('## %s  (%d, ours %d, %d changed)' % (d, len(x), len(y), sum(l[0] in '+-' for l in L)))
    print('\n'.join(l[:110] if not l.startswith('@@') else '@' + l.split()[1] for l in L[:mx]))
    if len(L) > mx: print('   ... %d more' % (len(L) - mx))
