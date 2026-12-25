#!/usr/bin/env python3
"""Compare a stripped original with our linked, unstripped build, function by function.

Every code word is compared. Calls are compared by symbol, literal-pool words by what they
point to (GOT symbol, string, data object, function). Function starts come from our symbol
table and are carried over to the original by aligning both instruction streams.
Usage: relcmp.py ORIG OURS [-v] [-d name-substring] [-m]   (-d: side-by-side, -m: function map)
       relcmp.py ORIG OURS -u UNIT.o...                      (order of the units in the original)"""
import bisect, collections, re, struct, subprocess, sys, tempfile

args = [a for a in sys.argv[1:] if not a.startswith('-')]
VERB, SHOW, MAP = '-v' in sys.argv, None, '-m' in sys.argv
if '-d' in sys.argv:
    SHOW = args.pop()


def s32(x):
    return x - (1 << 32) if x >> 31 else x


class Elf:
    def __init__(self, path):
        self.path = path
        d = self.d = open(path, 'rb').read()
        shoff, = struct.unpack_from('<I', d, 32)
        n, x = struct.unpack_from('<HH', d, 48)
        sh = [struct.unpack_from('<10I', d, shoff + 40 * i) for i in range(n)]
        self.type, = struct.unpack_from('<H', d, 16)
        self.S = {}
        for h in sh:
            e = d.index(b'\0', sh[x][4] + h[0])
            self.S[d[sh[x][4] + h[0]:e].decode()] = h
        self.alloc = sorted((h[3], h[3] + h[5], k) for k, h in self.S.items() if h[2] & 2 and h[5])
        self.dyn = self.syms('.dynsym')
        self.sym = self.syms('.symtab') if '.symtab' in self.S else []
        self.rel, self.relative = {}, set()
        for k, h in self.S.items():
            if h[1] in (4, 9) and h[2] & 2:
                step = 12 if h[1] == 4 else 8
                for o in range(h[4], h[4] + h[5], step):
                    a, i = struct.unpack_from('<II', d, o)
                    if i & 255 == 23:
                        self.relative.add(a)
                    elif i >> 8:
                        self.rel[a] = self.dyn[i >> 8][0]
        self.jump = []
        for k in ('.rel.plt', '.rela.plt'):
            if k in self.S:
                h = self.S[k]
                for o in range(h[4], h[4] + h[5], h[9]):
                    self.jump.append(self.dyn[struct.unpack_from('<I', d, o + 4)[0] >> 8][0])
        p = self.S['.plt']
        self.plt, self.pltend = p[3], p[3] + p[5]
        self.pltfirst = self.pltend - 12 * len(self.jump)
        dy = self.S['.dynamic']
        self.got = next(v for t, v in struct.iter_unpack('<II', d[dy[4]:dy[4] + dy[5]]) if t == 3)
        t = self.S['.text']
        self.ta, self.tn = t[3], t[5] // 4
        self.W = struct.unpack_from('<%dI' % self.tn, d, t[4])
        # a copied variable is known by its name, not by its place in .bss
        self.copy = {a: n for a, n in self.rel.items() if self.sec(a) in ('.bss', '.dynbss')}
        self.names = collections.defaultdict(list)
        for nm, v, sz, inf, sx in self.dyn:
            if sx and nm:
                self.names[v].append((nm, sz, inf & 15))
        self.L = self.literals()

    def syms(self, k):
        h = self.S[k]
        st = self.S['.dynstr' if k == '.dynsym' else '.strtab'][4]
        r = []
        for o in range(h[4], h[4] + h[5], 16):
            n, v, s, i, _, x = struct.unpack_from('<IIIBBH', self.d, o)
            r.append((self.d[st + n:self.d.index(b'\0', st + n)].decode(), v, s, i, x))
        return r

    def sec(self, a):
        i = bisect.bisect(self.alloc, (a, 1 << 40, '')) - 1
        return self.alloc[i][2] if i >= 0 and self.alloc[i][0] <= a < self.alloc[i][1] else None

    def read(self, a, n):
        k = self.sec(a)
        if k is None or self.S[k][1] == 8:
            return b''
        h = self.S[k]
        return self.d[h[4] + a - h[3]:h[4] + min(a - h[3] + n, h[5])]

    def word(self, a):
        return struct.unpack('<I', self.read(a, 4))[0]

    def literals(self):
        s = set()
        for i, w in enumerate(self.W):
            up = 1 if w >> 23 & 1 else -1
            if w & 0x0f7f0000 == 0x051f0000 and w >> 28 != 15:
                s.add(i + 2 + (w & 0xfff) // 4 * up)
            elif w & 0x0f3f0e00 == 0x0d1f0a00 and w >> 28 != 15:
                k = i + 2 + (w & 0xff) * up
                s |= {k, k + 1} if w & 0x100 else {k}
        return s

    def call(self, t):
        if self.plt <= t < self.pltend:
            return self.jump[(t - self.pltfirst) // 12]

    def point(self, a):
        """What address a is: ('sym', name), ('str', bytes), ('fn', a) or (section, a)."""
        k = self.sec(a)
        if k is None:
            return None
        if k == '.text':
            return ('fn', a)
        if k == '.plt':
            return ('sym', self.call(a))
        c = max((x for x in self.copy if x <= a), default=None)
        if c is not None and a < c + max([z for _, z, _ in self.names[c]] + [1]):
            return ('sym', self.copy[c], a - c)
        if k == '.rodata':
            b = self.read(a, 4096)
            z = b.find(b'\0')
            if z > 0 and all((32 <= c < (127 if self.type == 2 else 256)) or c in (9, 10, 13) for c in b[:z]):
                return ('str', re.sub(rb'/[^\0 ]*?(/usr/include/)', rb'\1', b[:z]))
            # a program keeps its vtables, full of addresses, in .rodata
            return ('data', a) if self.type == 2 else ('ro', b[:8])
        if k == '.got':
            if a in self.rel:
                return ('got', self.rel[a])
            p = self.point(self.word(a)) if self.word(a) else None
            return ('gotp',) + p if p else (k, 0)
        return ('data', a)

    def token(self, i):
        w = self.W[i]
        if i in self.L:
            if self.type == 2:
                p = self.point(w)
            else:
                pc = self.got - s32(w)
                if self.ta <= pc < self.ta + 4 * self.tn and 0 < pc - self.ta - 4 * i + 1e5 < 2e5 and w > 0x100:
                    return ('gotpc', w)
                p = self.point((self.got + w) & 0xffffffff)
            return ('lit', w, p)
        if self.type == 2 and self.ta <= w < self.ta + 4 * self.tn:
            return ('b', 0, w)              # an entry of a switch table
        if w >> 25 & 7 == 5 and w >> 28 != 15:
            o = w & 0xffffff
            t = self.ta + 4 * i + 8 + 4 * (o - (1 << 24) if o >> 23 else o)
            c = self.call(t)
            return ('call', w >> 24, c) if c else ('b', w >> 24, t)
        if self.type == 2 and w & 0x0fb00000 == 0x03000000:
            # movw/movt pairs load addresses in a program
            imm, reg = w >> 4 & 0xf000 | w & 0xfff, w & 0xf000
            other = 0x03400000 if w >> 22 & 1 == 0 else 0x03000000
            v, near = imm, range(i + 1, i + 24) if other == 0x03400000 else range(i - 1, i - 24, -1)
            for k in near:
                if 0 <= k < self.tn and self.W[k] & 0x0ff0f000 == other | reg:
                    x = self.W[k] >> 4 & 0xf000 | self.W[k] & 0xfff
                    v = x << 16 | imm if other == 0x03400000 else imm << 16 | x
                    break
            if self.sec(v):
                return ('lit', w & 0xfff0f000, self.point(v))
        return ('w', w)


def coarse(t):
    if t[0] == 'b':
        return 'b%x' % t[1]
    if t[0] == 'lit':
        p = t[2]
        if p and p[0] == 'data':
            return 'Ldata'
        if p is None:
            return 'L%x' % t[1]
        return 'L' + (repr(p) if p[0] in ('sym', 'str', 'got', 'ro') else p[0])
    return 'gotpc' if t[0] == 'gotpc' else repr(t)


def align(a, b):
    """Equal blocks of two token lists, as a map from indexes in b to indexes in a."""
    fs = []
    for x in (a, b):
        f = tempfile.NamedTemporaryFile('w', suffix='.tok')
        f.write('\n'.join(x) + '\n')
        f.flush()
        fs.append(f)
    out = subprocess.run(['diff', fs[0].name, fs[1].name], capture_output=True, text=True, errors='replace').stdout
    m, i, j = {}, 0, 0
    for g in re.finditer(r'^(\d+)(?:,(\d+))?([acd])(\d+)(?:,(\d+))?$', out, re.M):
        a1, a2, b1, b2 = int(g[1]), int(g[2] or g[1]), int(g[4]), int(g[5] or g[4])
        sa, sb = (a1, b1 - 1) if g[3] == 'a' else (a1 - 1, b1 if g[3] == 'd' else b1 - 1)
        while i < sa and j < sb:
            m[j] = i
            i += 1
            j += 1
        i, j = (a1 if g[3] == 'a' else a2), (b1 if g[3] == 'd' else b2)
    while i < len(a) and j < len(b):
        m[j] = i
        i += 1
        j += 1
    return m


A, B = Elf(args[0]), Elf(args[1])
TA, TB = [A.token(i) for i in range(A.tn)], [B.token(i) for i in range(B.tn)]
# our functions; aliases (C1/C2) share an address
F = {}
for nm, v, sz, inf, sx in B.sym:
    if inf & 15 == 2 and B.ta <= v < B.ta + 4 * B.tn and sz:
        if v not in F or (inf >> 4 and not F[v][2]):
            F[v] = (nm, sz, inf >> 4)
starts = sorted(F)
if '-u' in sys.argv:
    # runs of words that occur once in the original place each unit
    N = 10
    ca, cb = [coarse(t) for t in TA], [coarse(t) for t in TB]
    where = collections.defaultdict(list)
    for i in range(len(ca) - N):
        where[tuple(ca[i:i + N])].append(i)
    addr = {nm: v for nm, v, sz, inf, sx in B.sym if inf & 15 == 2}
    res = []
    for o in args[2:]:
        hit = []
        for l in subprocess.run(['nm', '-S', '--defined-only', o], capture_output=True, text=True).stdout.splitlines():
            q = l.split()
            if len(q) == 4 and q[2] == 'T' and q[3] in addr:
                j = (addr[q[3]] - B.ta) // 4
                for k in range(j, j + int(q[1], 16) // 4 - N):
                    w = where.get(tuple(cb[k:k + N]), ())
                    if len(w) == 1:
                        hit.append(A.ta + 4 * (w[0] - (k - j)))
        c = collections.Counter(hit)
        good = sorted(a for a, n in c.items() if n > 1)
        res.append((good[len(good) // 2] if good else 0, len(good), o.split('/')[-1][:-2]))
    for a, n, o in sorted(res):
        print('%8x %3d %s' % (a, n, o))
    sys.exit()
M = align([coarse(t) for t in TA], [coarse(t) for t in TB])
export = {}
for v, l in A.names.items():
    for nm, sz, ty in l:
        if ty == 2:
            export[nm] = (v, sz)
FM = {}             # our function address -> original address
for v in starts:
    nm, sz, _ = F[v]
    i = (v - B.ta) // 4
    alias = [n for n, s, t in B.names.get(v, []) if n in export] + ([nm] if nm in export else [])
    if alias:
        FM[v] = export[alias[0]][0]
        continue
    votes = collections.Counter(M[k] - (k - i) for k in range(i, i + sz // 4) if k in M)
    if i in M:
        votes[M[i]] += 2
    if votes:
        # the start nearest to where the first matching words put it
        FM[v] = A.ta + 4 * max(votes, key=lambda s: (votes[s], -s))
starts_a = sorted(set(FM.values()) | {v for v, s in export.values()})
back = collections.defaultdict(list)
for k, v in FM.items():
    back[v].append(k)


def enda(v, size):
    if any(t == 2 for _, _, t in A.names.get(v, [])):
        return v + max(s for _, s, t in A.names[v] if t == 2)
    k = bisect.bisect(starts_a, v)
    return min(starts_a[k] if k < len(starts_a) else v + size, A.ta + 4 * A.tn)


datamap, datarev, clash = {}, {}, []


def samepoint(p, q, note):
    if p is None or q is None:
        return p == q
    if p[0] != q[0]:
        return False
    if p[0] == 'fn':
        return FM.get(q[1]) == p[1]
    if p[0] == 'gotp':
        return samepoint(p[1:], q[1:], note)
    if p[0] == 'data':
        na, nb = A.names.get(p[1]), B.names.get(q[1])
        if na and nb:
            return bool({n[0] for n in na} & {n[0] for n in nb})
        if A.sec(p[1]) != B.sec(q[1]):
            return False
        old = datamap.setdefault(q[1], p[1])
        if old != p[1]:
            clash.append((note, hex(p[1]), hex(q[1]), hex(old)))
            return False
        old = datarev.setdefault(p[1], q[1])
        if old != q[1]:
            clash.append((note, hex(p[1]), hex(q[1]), "also ours " + hex(old)))
            return False
        return True
    return p[1:] == q[1:]


def same(i, j, va, vb, size, note):
    s, t = TA[i], TB[j]
    if s[0] != t[0]:
        return s[0] in ('lit', 'w') and t[0] in ('lit', 'w') and s[1] == t[1] and None in (s[2:] + t[2:])[:1]
    if s[0] == 'b':
        if s[1] != t[1]:
            return False
        if vb <= t[2] < vb + size:
            return s[2] - va == t[2] - vb
        k = bisect.bisect(starts, t[2]) - 1
        f = starts[k]
        return FM.get(f, -1) + t[2] - f == s[2]
    if s[0] == 'gotpc':
        return (A.got - s32(s[1])) - va == (B.got - s32(t[1])) - vb
    if s[0] == 'lit':
        if samepoint(s[2], t[2], note):
            return s[2] is not None or s[1] == t[1]
        return s[1] == t[1] and (s[1] < 0x10000 or s[1] >= 0xffff0000)
    return s == t


def show(t, E):
    if t[0] == 'w':
        import capstone
        md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
        r = list(md.disasm(struct.pack('<I', t[1]), 0))
        return '%s %s' % (r[0].mnemonic, r[0].op_str) if r else '.word %x' % t[1]
    if t[0] == 'call':
        return 'call%x %s' % (t[1], dem([t[2]])[0][:60])
    if t[0] == 'b':
        n = ''
        if E is B:
            k = bisect.bisect(starts, t[2]) - 1
            n = dem([F[starts[k]][0]])[0][:50] + '+%x' % (t[2] - starts[k])
        else:
            k = bisect.bisect(starts_a, t[2]) - 1
            l = back.get(starts_a[k])
            n = (dem([F[l[0]][0]])[0][:50] if l else '?') + '+%x' % (t[2] - starts_a[k])
        return 'b%x %x %s' % (t[1], t[2], n)
    return repr(t)[:90]


def dem(xs):
    return subprocess.run(['c++filt'], input='\n'.join(xs), capture_output=True, text=True).stdout.split('\n')


res = {}
covered = []
CRT = {'_start', 'call_gmon_start', '__do_global_dtors_aux', 'frame_dummy', '__libc_csu_init', '__libc_csu_fini'}
for v in starts:
    nm, sz, _ = F[v]
    if nm in CRT:
        continue
    if v not in FM:
        res[v] = 'not in the original'
        continue
    va = FM[v]
    n = sz // 4
    na = (enda(va, sz) - va) // 4
    i, j = (va - A.ta) // 4, (v - B.ta) // 4
    covered.append((va, va + 4 * na))
    if na > n and all(TA[i + k] in (('w', 0), ('w', 0xe1a00000), ('w', 0xe320f000)) for k in range(n, na)):
        na = n
    if na != n:
        res[v] = 'size %d, ours %d' % (4 * na, 4 * n)
        continue
    bad = [k for k in range(n) if not same(i + k, j + k, va, v, sz, nm)]
    if bad:
        res[v] = '%d words differ, first at +0x%x' % (len(bad), 4 * bad[0])
bad_names = [v for v in starts if v in FM and F[v][0] not in CRT and A.names.get(FM[v]) and B.names.get(v)
             and {n for n, s, t in A.names[FM[v]] if t == 2} != {n for n, s, t in B.names[v] if t == 2}]
total = [v for v in starts if F[v][0] not in CRT]
bytes_all, bytes_ok = sum(F[v][1] for v in total), sum(F[v][1] for v in total if v not in res)
print('functions %d, equal %d, different %d; %d of %d bytes equal' %
      (len(total), len(total) - len(res), len(res), bytes_ok, bytes_all))
if res:
    names = dem([F[v][0] for v in sorted(res)])
    for v, n in zip(sorted(res), names):
        print('  %8x %8x %6d  %s: %s' % (v, FM.get(v, 0), F[v][1], n[:120], res[v]))
for v in bad_names:
    print('  exported names differ at', hex(FM[v]), A.names[FM[v]], B.names[v])
# code of the original that no function of ours covers
covered.sort()
pos, gaps = covered[0][0], []
crt = pos - A.ta
for a, b in covered:
    if a > pos and any(A.W[(k - A.ta) // 4] not in (0, 0xe1a00000) for k in range(pos, a, 4)):
        gaps.append((pos, a))
    pos = max(pos, b)
tail = A.ta + 4 * A.tn - pos
print('.text original %d, ours %d; start-up code %d bytes, original code after our last function %d' %
      (4 * A.tn, 4 * B.tn, crt, tail))
for a, b in gaps:
    print('  original code without a function of ours: %x-%x (%d bytes)' % (a, b, b - a))
if MAP:
    for v, n in zip(starts, dem([F[v][0] for v in starts])):
        print('%8x %8x %5d %s' % (v, FM.get(v, 0), F[v][1], n))


PRELINKED = '.gnu.prelink_undo' in A.S


# data: vtables, meta objects, constants
def dtoken(E, a):
    if a in E.rel:
        # prelink overwrites the addends
        return ('sym', E.rel[a], 0 if PRELINKED else E.word(a))
    w = E.word(a)
    p = E.point(w) if a in E.relative or E.type == 2 and w > 0x8000 else None
    return p if p else ('w', w)


def dsame(p, q):
    return p[0] == q[0] and (p[1:] == q[1:] if p[0] in ('w', 'sym') else samepoint(p, q, 'data'))


for k in ['.init_array', '.data.rel.ro', '.data.rel.ro.local', '.data'] + ['.rodata'] * (A.type == 2):
    if k not in A.S and k not in B.S:
        continue
    if k not in A.S or k not in B.S:
        print(k, 'only in one of them')
        continue
    ha, hb = A.S[k], B.S[k]
    # the first constructor entry is frame_dummy of the start-up code
    st = 4 if k == '.init_array' else 0
    ha, hb = list(ha), list(hb)
    ha[3], ha[5], hb[3], hb[5] = ha[3] + st, ha[5] - st, hb[3] + st, hb[5] - st
    da = [dtoken(A, ha[3] + o) for o in range(0, ha[5] & ~3, 4)]
    db = [dtoken(B, hb[3] + o) for o in range(0, hb[5] & ~3, 4)]
    c = lambda t: repr(t) if t[0] in ('w', 'sym', 'str', 'ro') else t[0]
    m = align([c(t) for t in da], [c(t) for t in db])
    bad = [j for j in range(len(db)) if j not in m or not dsame(da[m[j]], db[j])]
    if k == '.rodata':      # strings and numbers of a program are compared below
        bad = [j for j in bad if db[j][0] != 'w' or j in m]
    print('%s: words %d, ours %d; %d of ours without an equal' % (k, len(da), len(db), len(bad)))
    objs = sorted((v, n, s) for n, v, s, i, x in B.sym if i & 15 == 1 and hb[3] <= v < hb[3] + hb[5])
    for j in bad[:None if VERB else 12]:
        a = hb[3] + 4 * j
        o = [x for x in objs if x[0] <= a < x[0] + max(x[2], 1)]
        w = '%s+%x' % (dem([o[0][1]])[0], a - o[0][0]) if o else hex(a)
        print('    ', w, '|', show(da[m[j]], A) if j in m else '-', '|', show(db[j], B))
    # code has to point at the word that the alignment pairs up
    for q, o in datamap.items():
        if hb[3] <= q < hb[3] + hb[5] and m.get((q - hb[3]) // 4) != (o - ha[3]) // 4:
            clash.append((k, hex(o), hex(q), "not paired in the data"))
    un = sorted(set(range(len(da))) - set(m.values()))
    if un and k != '.rodata':
        print('     original words without a partner:', [show(da[i], A) for i in un[:12]])
ra, rb = A.S['.rodata'], B.S['.rodata']
xa, xb = A.read(ra[3], ra[5]), B.read(rb[3], rb[5])
print('.rodata: %d bytes, ours %d, %s' % (len(xa), len(xb), 'identical' if xa == xb else 'not identical'))
if xa != xb:
    f = lambda b: collections.Counter(re.sub(rb'/[^\0 ]*?(/usr/include/)', rb'\1', t) for t in b.split(b'\0')
                                      if len(t) > 3 and all(31 < c < 127 or c in (9, 10) for c in t))
    ca, cb = f(xa), f(xb)
    for sign, c in (('-', ca - cb), ('+', cb - ca)):
        for t in sorted(c):
            print('    ', sign, repr(t)[1:200])
for k in ('.bss',):
    print(k, *(('%d' % E.S[k][5]) if k in E.S else 'none' for E in (A, B)))
if clash:
    print('data objects do not pair up one to one:', clash[:10])

if SHOW:
    import difflib
    for v, n in zip(starts, dem([F[v][0] for v in starts])):
        if SHOW in n or SHOW == F[v][0]:
            va = FM.get(v)
            print('=====', n, hex(v), hex(va or 0))
            if va is None:
                continue
            i, j, n_ = (va - A.ta) // 4, (v - B.ta) // 4, F[v][1] // 4
            na = (enda(va, 4 * n_) - va) // 4
            rel = lambda t, b, s, o: ('b', t[1], '+%x' % (t[2] - b)) if t[0] == 'b' and b <= t[2] < b + s else t
            sa = [show(rel(TA[i + k], va, 4 * na, A), A) if rel(TA[i + k], va, 4 * na, A)[0] != 'b' or
                  not isinstance(rel(TA[i + k], va, 4 * na, A)[2], str) else 'b%x' % TA[i + k][1] for k in range(na)]
            sb = [show(TB[j + k], B) if TB[j + k][0] != 'b' or not v <= TB[j + k][2] < v + 4 * n_
                  else 'b%x' % TB[j + k][1] for k in range(n_)]
            if '-e' in sys.argv:       # only the words that count as different
                for k in range(min(na, n_)):
                    if not same(i + k, j + k, va, v, 4 * n_, n):
                        print('   %5x  %-70s | %s' % (4 * k, show(TA[i + k], A), show(TB[j + k], B)))
                continue
            # addresses differ everywhere: compare what is pointed to
            def plain(x):
                x = re.sub(r"^\('lit', \d+, (.*)$", r'=\1', x)
                x = re.sub(r"^\('gotpc'.*", '=GOT', x)
                x = re.sub(r"'data', \d+", "'data'", x)
                return re.sub(r'^(b\w+) [0-9a-f]+ (.*)', r'\1 \2', x)
            sa, sb = [plain(x) for x in sa], [plain(x) for x in sb]
            for op, a1, a2, b1, b2 in difflib.SequenceMatcher(None, sa, sb, False).get_opcodes():
                if op == 'equal':
                    for k in range(a1, a2):
                        if a2 - a1 < 14 or k < a1 + 5 or k >= a2 - 8:
                            print('   %5x %5x  %s' % (4 * k, 4 * (b1 + k - a1), sa[k]))
                        elif k == a1 + 5:
                            print('        ...')
                    continue
                for k in range(a1, a2):
                    print(' - %5x        %s' % (4 * k, sa[k]))
                for k in range(b1, b2):
                    print(' +       %5x  %s' % (4 * k, sb[k]))
