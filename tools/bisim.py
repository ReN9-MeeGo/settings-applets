#!/usr/bin/env python3
"""bisim.py UNIT NAME [-iNAME ...] [-sOFF=WORDS ...] [-v]: prove that a function of the original and ours
behave the same, by symbolic execution of both side by side.

Both sides run from one event to the next (call, return, condition that is not known yet). At a call
the target, the arguments, the memory writes so far and the contents of the stack objects passed must be
equal. Exception edges (LSDA) are followed like branches. Where paths join, only what holds on all of
them is kept, until nothing changes. So a clean run covers every path, landing pads too.
  -r, -rr, -rfN  the function returns a value in r0 (and r1), or N floats in s0..; else a difference there is only a note
  -iNAME       step into calls of NAME (mangled) on both sides, for functions one side has inline
  -sOFF=WORDS  size of the stack object of the original at OFF (default 1 word); its contents are
               then compared at every call that gets its address
  -qBASE,N     N QVariants of 4 words, the last one at BASE
  -mN          self-test: change word N of our function first, the result should be DIFFERENT
  -bNAME       NAME (part of the demangled name) returns a bool, so r0 is 0 or 1 after it
  -xNAME=N     NAME (part of the demangled name) uses N argument words, a hidden return pointer included;
               for a virtual call NAME is a part of the term that is printed after 'virtual'
               (-xvirtual=N is for all virtual calls)
Needs capstone. Not modelled: exceptions from anything but calls, other threads."""
import collections, os, re, struct, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
argv, sys.argv = sys.argv[1:], sys.argv[:1]
import objfuncs, lsda
import capstone
from capstone.arm import *

OPT = [a for a in argv if a[0] == '-']
UNIT, WANT = [a for a in argv if a[0] != '-'][:2]
INL = {a[2:] for a in OPT if a.startswith('-i')}
SIZE = {int(a[2:].split('=')[0], 0): int(a.split('=')[1]) for a in OPT if a.startswith('-s')}
for a in OPT:
    if a.startswith('-q'):
        b, n = map(int, a[2:].split(','))
        SIZE.update({b - 16 * i: 4 for i in range(n)})
NARG = [(a[2:].rsplit('=', 1)[0], int(a.rsplit('=', 1)[1])) for a in OPT if a.startswith('-x')]
BOOL = [a[2:] for a in OPT if a.startswith('-b')]
TRACE = '-v' in OPT
RETS = ('r0', 'r1') if '-rr' in OPT else ('r0',) if '-r' in OPT else ('s0', 's1', 's2', 's3')[:int(OPT[OPT.index(next(a for a in OPT if a[:3] == '-rf'))][3:] or 1)] if any(a[:3] == '-rf' for a in OPT) else ()
NORET = {'__cxa_end_cleanup', '_Unwind_Resume', '_ZSt9terminatev', 'abort', '__cxa_throw', '__cxa_rethrow',
         '__cxa_call_unexpected', '__cxa_pure_virtual', '_Z9qBadAllocv'}
M32 = 0xffffffff

# ---- terms: numbers of interned tuples ------------------------------------------------
TAB, IDX = [], {}
def mk(*a):
    i = IDX.get(a)
    if i is None:
        i = IDX[a] = len(TAB); TAB.append(a)
    return i
cnt = [0]
def fresh(tag):
    cnt[0] += 1
    return mk('var', tag, cnt[0])
GOT = mk('sym', '_GLOBAL_OFFSET_TABLE_')
def C(v): return mk('c', v & M32)
def S(o): return mk('S', o)
def isc(t): return TAB[t][0] == 'c'
def cv(t): return TAB[t][1]
def sv(t): return cv(t) - (1 << 32) if cv(t) >> 31 else cv(t)
def base(t):
    a = TAB[t]
    if a[0] == '+': return a[1], a[2]
    if a[0] == 'S': return 'S', a[1]
    if a[0] == 'c': return 'c', sv(t)
    if a[0] == '@': return '@', a[1]
    if a[0] == 'o@': return 'o@' + a[1], a[2]
    return t, 0
def plus(t, c):
    c = (c + (1 << 31) & M32) - (1 << 31)
    a = TAB[t]
    if a[0] == 'c': return C(a[1] + c)
    if a[0] == 'S': return S(a[1] + c)
    if a[0] == '@': return mk('@', a[1] + c)
    if a[0] == 'o@': k = a[1], a[2] + c; return mk('@', INV[k]) if k in INV else mk('o@', *k)
    if a[0] == '+': t, c = a[1], (a[2] + c + (1 << 31) & M32) - (1 << 31)
    return mk('+', t, c) if c else t
def isbool(t):
    a = TAB[t]
    return a[0] == 'var' and a[1] in ('bool', 'phi-bool') or a[:2] == ('op', 'eor') and isbool(a[2]) and a[3] == C(1)
def op(n, a, b):
    if n == 'and' and isc(b) and cv(b) & 1 and isbool(a): return a
    if n in ('uxtb', 'uxth') and isbool(a): return a
    if isc(a) and isc(b):
        x, y = cv(a), cv(b)
        r = {'add': x + y, 'sub': x - y, 'and': x & y, 'orr': x | y, 'eor': x ^ y, 'bic': x & ~y, 'mul': x * y,
             'lsl': x << y if y < 32 else 0, 'lsr': x >> y if y < 32 else 0, 'asr': sv(a) >> min(y, 31)}
        if n in r: return C(r[n])
    if n == 'add':
        if isc(b): return plus(a, sv(b))
        if isc(a): return plus(b, sv(a))
        # PIC: the GOT address is pc + a literal; data is GOT + offset, a GOT entry holds a symbol's address
        for p, q in ((TAB[a], TAB[b]), (TAB[b], TAB[a])):
            if p[0] == 'pc' and q[0] == 'gotpc': return plus(GOT, p[1] + q[1])
            if p == TAB[GOT] and q[0] == 'gotoff': return q[1]
            if p == TAB[GOT] and q[0] == 'gotsl': return mk('slot', q[1])
    if n == 'sub':
        if isc(b): return plus(a, -sv(b))
        if a == b: return C(0)
        (p, x), (q, y) = base(a), base(b)
        if p == q: return C(x - y)
    if n in ('lsl', 'lsr', 'asr', 'orr', 'eor', 'bic') and isc(b) and cv(b) == 0: return a
    if n in ('add', 'and', 'orr', 'eor', 'mul') and isc(a): a, b = b, a
    return mk('op', n, a, b)
def dead(t): return TAB[t][0] == 'var' and (TAB[t][1].startswith('dead') or TAB[t][1].startswith('undef'))
def show(t, d=6):
    if not isinstance(t, int): return str(t)
    a = TAB[t]
    if a[0] == 'c': return '%d' % sv(t)
    if a[0] == 'S': return 'sp%+d' % a[1]
    if a[0] == '@': return '&%x' % a[1]
    if a[0] == 'o@': return '&%s+%x' % a[1:]
    if a[0] == 'var': return '%s#%d' % a[1:]
    if a[0] == '+': return '(%s%+d)' % (show(a[1], d - 1), a[2])
    if a[0] in ('sym', 'data', 'str'): return repr(a[1:])
    if not d: return '..'
    return a[0] + '(' + ','.join(show(x, d - 1) if i in KIDS.get(a[0], ()) else str(x) for i, x in enumerate(a) if i) + ')'
# which elements of a tuple are terms
KIDS = {'+': (1,), 'op': (2, 3), 'ld': (2, 3), 'st': (2, 3, 4), 'ext': (3,), 'ins': (3, 4), 'eq': (1, 2), 'lt': (1, 2), 'ltu': (1, 2), 'gotoff': (1,), 'gotsl': (1,), 'slot': (1,), 'feq': (1, 2), 'flt': (1, 2), 'fge': (1, 2), 'fun': (1, 2)}

# ---- code -----------------------------------------------------------------------------
cs = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM); cs.detail = True
F = {'T': objfuncs.load('build/target/%s.o' % UNIT), 'O': objfuncs.load('build/base/%s.o' % UNIT)}
names = [n for n in F['T'] if n in F['O']]
TNAMES = {t[3][1] for f in F['T'].values() for t in f.toks if isinstance(t, tuple) and t[0] == 'ref' and t[3][0] == 'sym'}
dem = lambda L: dict(zip(L, subprocess.run(['c++filt'], input='\n'.join(L), capture_output=True, text=True).stdout.split('\n')))
DN = dem(list({c for s in 'TO' for f in F[s].values() for c in f.calls} | set(names)))
NAME = next(n for n in names if WANT == n) if WANT in names else next(n for n in names if WANT in DN[n] or WANT in n)
EHT = lsda.target(0, 1 << 32)
EH = {'T': {f['name']: EHT[int(a, 16)] for a, f in lsda.fi.items() if int(a, 16) in EHT}, 'O': lsda.ours('build/base/%s.o' % UNIT)}
DEC = {}
def ins(s, fn, i):
    k = s, fn, i
    if k not in DEC:
        w = F[s][fn].toks[i]
        DEC[k] = next(cs.disasm(struct.pack('<I', w if isinstance(w, int) else w[2] if w[0] == 'ref' else w[1] << 24), 4 * i), None)
    return DEC[k]
STATIC = r'QString::from(Ascii|Latin1|Utf8)(_helper)?\('
def nargs(n):
    d = DN.get(n, n)
    for p, k in NARG:
        if p in d: return k, 'x'
    m = re.search(r'\(((?:[^()]|\([^()]*\))*)\)( const)?$', d)
    if not m: return 1, False
    w = 0 if re.search(STATIC, d) else 1 if '::' in re.sub(r'<.*?>|\(.*', '', d) or '::' in d[:m.start()] else 0
    dep, cur, P = 0, '', []
    for c in m.group(1) + ',':
        dep += (c in '<(') - (c in '>)')
        if c == ',' and not dep:
            if cur.strip(): P.append(cur.strip())
            cur = ''
        else: cur += c
    for p in P:
        if p in ('float', 'double'): continue        # in s0.. (hard float), compared apart
        if p in ('long long', 'unsigned long long'): w += w & 1; w += 2
        else: w += 1
    return w, True

def fargs(n):
    """float registers used by the arguments"""
    m = re.search(r'\(((?:[^()]|\([^()]*\))*)\)( const)?$', DN.get(n, n)); P = m.group(1).split(', ') if m else []
    return 0 if '...' in P else P.count('float') + 2 * P.count('double')

def mutate(i):
    L = F['O'][NAME].toks; w = L[i]; x = ins('O', NAME, i)
    if isinstance(w, tuple): L[i] = w[:2] + ('mutant',) if w[0] == 'br' else w[:3] + (('str', 'mutant'),); what = 'reference'
    elif w >> 28 != 14: L[i] = w ^ 1 << 28; what = 'condition'
    elif w >> 25 & 7 in (0, 1): L[i] = w ^ 1; what = 'operand'       # immediate or second register
    elif w >> 25 & 7 == 4: L[i] = w ^ 1 << 4; what = 'register list'
    else: L[i] = w ^ 4; what = 'offset'                               # load, store or branch
    DEC.clear(); print('mutant', what, '%x' % (4 * i), x and x.mnemonic + ' ' + x.op_str)
for a in OPT:
    if a.startswith('-m'): mutate(int(a[2:], 0))

# ---- state: {(side, loc): term, 'F': {(atom): bool}} ----------------------------------
class Stop(Exception): pass
problems = collections.OrderedDict(); notes = collections.OrderedDict()
def problem(*a): problems.setdefault(a, 0); problems[a] += 1
def note(*a): notes.setdefault(a, 0); notes[a] += 1
SMAP = {}      # stack offset of an object: original -> ours
DMAP = {}      # variables: address in the original -> place in ours
INV = {}       # DMAP of the round before, turned around: ours then uses the names of the original

def dataterm(side, r):
    """term for a reference (objfuncs) to a symbol, a string or data: data of the unit is
    ('@', address in the original), or ('o@', section, offset in ours) until it is paired"""
    if r[0] == 'sym' and (side == 'T' or r[1] in TNAMES): return mk('sym', *r[1:])
    w = objfuncs.WHERE.get((side, r))
    if w is None: return mk(*r)
    if side == 'T': return mk('@', w)
    RAW[w[2]] = w[0]
    return plus(mk('o@', w[2], w[1]), 0)
RAW = {}
ORIG = objfuncs.Elf(lsda.BINARY)
def cbytes(b, o, text):
    e = b.find(b'\0', o); s = b[o:max(e, o)]
    return s if (s or text) and all(31 < c < 127 or c in (9, 10, 13, 27) for c in s) else b[o:o + 8]
def samedata(a, b):
    """constants are compared, variables are paired by their place"""
    sec = (ORIG.section_of(a[1]) or {'name': '?'})['name']; ro = sec.startswith('.rodata')
    if ro != b[1].startswith('.rodata'): return False
    if ro: x = '.str' in b[1]; return cbytes(ORIG.read(a[1], 3000), 0, x) == cbytes(RAW[b[1]], b[2], x)
    k = b[1:]
    if a[1] not in DMAP and k in DMAP.values(): return False
    return DMAP.setdefault(a[1], k) == k

def eq(t, o, memo=None):
    """same value, with the stack and data addresses of the two sides paired"""
    memo = {} if memo is None else memo
    if (t, o) in memo: return memo[t, o]
    a, b = TAB[t], TAB[o]
    if a[0] == '@' and b[0] == 'o@': r = memo[t, o] = samedata(a, b); return r
    r = len(a) == len(b) and a[0] == b[0]
    if r and a[0] == 'S':
        if a[1] <= 0 or b[1] <= 0:
            r = SMAP.setdefault(a[1], b[1]) == b[1]
            if r and list(SMAP.values()).count(b[1]) > 1: note('two objects share a slot in ours', b[1])
        else: r = a == b
    elif r and t != o:
        k = KIDS.get(a[0], ())
        r = all(eq(x, y, memo) if i in k else x == y for i, (x, y) in enumerate(zip(a, b)))
    elif r:
        for i in KIDS.get(a[0], ()): eq(a[i], b[i], memo)
    memo[t, o] = r
    return r

def trial(t, o):
    s, d = dict(SMAP), dict(DMAP)
    if eq(t, o): return True
    SMAP.clear(); SMAP.update(s); DMAP.clear(); DMAP.update(d); return False

def eqatom(x, y):
    if x == y: return C(1)
    (p, u), (q, v) = base(x), base(y)
    if p == q and u != v: return C(0)
    if isc(y) and TAB[x][0] == '+': x, y = TAB[x][1], C(sv(y) - TAB[x][2])
    return mk('eq', x, y)
def known(F, atom):
    a = TAB[atom]
    if a[0] == 'c': return bool(a[1])
    v = F.get(atom)
    if v is None and a[0] == 'eq': v = F.get(mk('eq', a[2], a[1]))
    return v

class Side:
    def __init__(s, n, st, pc, dec=None): s.n, s.st, s.pc, s.dec, s.tag = n, st, pc, dec, None
    def get(s, l):
        k = s.n, l
        if k not in s.st: s.st[k] = fresh('undef-%s-%s' % (s.n, l))
        return s.st[k]
    def set(s, l, v): s.st[s.n, l] = v
    def load(s, a, z):
        if TAB[a][0] == 'slot' and z == 4: return TAB[a][1]
        b, o = base(a)
        if b == 'S':
            if z != 4:
                w = o & ~3
                if w >= 0 and (s.n, w) not in s.st: s.st[s.n, w] = mk('sym', 'arg', w)     # a bool or short argument
                v = s.get(w); x = TAB[v]
                while x[0] == 'ins':
                    if x[1] == z and x[2] == (o & 3): return x[4]
                    if x[2] < (o & 3) + z and o & 3 < x[2] + x[1]: break
                    v = x[3]; x = TAB[v]
                return mk('ext', z, o & 3, v)
            if (s.n, o) not in s.st:
                if o >= 0: s.st[s.n, o] = mk('sym', 'arg', o)
                else: note('read of a stack word nobody wrote', s.n, o); s.st[s.n, o] = mk('sym', 'unwritten', o)
            return s.get(o)
        m = s.get('M')
        while TAB[m][0] == 'st':
            _, z2, m2, a2, v = TAB[m]; b2, o2 = base(a2)
            if a2 == a and z2 == z: return v if z == 4 or isc(v) else op('uxtb' if z == 1 else 'uxth', v, C(0))
            if b2 == 'S' or b2 != b or (o < o2 + z2 and o2 < o + z): break
            m = m2
        return mk('ld', z, a, m)
    def store(s, a, z, v):
        b, o = base(a)
        if b == 'S':
            if z != 4: v = mk('ins', z, o & 3, s.get(o & ~3), v if not isc(v) else C(cv(v) & (1 << 8 * z) - 1))
            s.set(o & ~3, v); return
        if z != 4 and isc(v): v = C(cv(v) & (1 << 8 * z) - 1)
        # the upper bits are not stored
        while TAB[v][:2] in {1: (('op', 'uxtb'), ('op', 'uxth')), 2: (('op', 'uxth'),)}.get(z, ()): v = TAB[v][2]
        def put(m):
            if TAB[m][0] == 'st':
                _, z2, m2, a2, v2 = TAB[m]; b2, o2 = base(a2)
                if a2 == a and z2 == z: return mk('st', z, m2, a, v)
                if b2 == b and o + z <= o2: return mk('st', z2, put(m2), a2, v2)   # independent: sort
            return mk('st', z, m, a, v)
        s.set('M', put(s.get('M')))
    # -- operands
    def reg(s, x, r):
        if r == ARM_REG_PC: return mk('pc', x.address + 8)
        return s.get(x.reg_name(r))
    def opv(s, x, o):
        if o.type == ARM_OP_IMM: return C(o.imm)
        v = s.reg(x, o.reg); t, n = o.shift.type, o.shift.value
        if t == ARM_SFT_INVALID or (not n and t < ARM_SFT_ASR_REG): return v
        k = {ARM_SFT_ASR: 'asr', ARM_SFT_LSL: 'lsl', ARM_SFT_LSR: 'lsr', ARM_SFT_ROR: 'ror'}
        k2 = {ARM_SFT_ASR_REG: 'asr', ARM_SFT_LSL_REG: 'lsl', ARM_SFT_LSR_REG: 'lsr', ARM_SFT_ROR_REG: 'ror'}
        return op(k[t], v, C(n)) if t in k else op(k2[t], v, s.reg(x, n))
    def known(s, atom): return known(s.st['F'], atom)
    def decided(s, atom, pol):
        if s.dec is None or s.tag is not None: return s.known(atom)      # a tag: it belongs to a switch
        v, s.dec = s.dec, None      # the walk has already chosen this one
        return v == pol
    def cond(s, cc):
        """(atom, polarity) of a condition code"""
        k, a, b, r = s.st[s.n, 'FL']
        if TAB[a][:2] == ('op', 'pair') and cc in (ARM_CC_EQ, ARM_CC_NE, ARM_CC_MI, ARM_CC_PL): raise Stop('flags of sbcs')
        if k == 'vcmp':       # float compare, false for NaN: x < y is flt, x >= y is fge; GT and LS swap the operands
            if cc in (ARM_CC_EQ, ARM_CC_NE): return mk('feq', a, b), cc == ARM_CC_EQ
            if cc in (ARM_CC_VS, ARM_CC_VC): return mk('fun', a, b), cc == ARM_CC_VS
            n, x, y, pol = {ARM_CC_MI: ('flt', a, b, True), ARM_CC_PL: ('flt', a, b, False), ARM_CC_LO: ('flt', a, b, True), ARM_CC_HS: ('flt', a, b, False),
                            ARM_CC_GT: ('flt', b, a, True), ARM_CC_LE: ('flt', b, a, False), ARM_CC_GE: ('fge', a, b, True), ARM_CC_LT: ('fge', a, b, False),
                            ARM_CC_LS: ('fge', b, a, True), ARM_CC_HI: ('fge', b, a, False)}[cc]
            return mk(n, x, y), pol
        Z = C(0)
        def eqa(x, y):
            return eqatom(x, y)
        def eqb(x, y):
            if y == Z and TAB[x][:2] == ('op', 'eor') and isbool(x): return neg(eqb(TAB[x][2], y))
            return eqa(x, y), True
        def lt(x, y, sg=True):
            n = 'lt' if sg else 'ltu'
            if isc(x) and isc(y): return C(int(sv(x) < sv(y) if sg else cv(x) < cv(y))), True
            if x == y: return C(0), True
            if isc(x) and cv(x) != (0x7fffffff if sg else M32): return mk(n, y, C(cv(x) + 1)), False
            return mk(n, x, y), True
        neg = lambda q: (q[0], not q[1])
        if cc in (ARM_CC_EQ, ARM_CC_NE): q = eqb(a, b) if k == 'cmp' else eqb(r, Z); return q if cc == ARM_CC_EQ else neg(q)
        if cc in (ARM_CC_MI, ARM_CC_PL) or (k != 'cmp' and cc in (ARM_CC_LT, ARM_CC_GE)):
            q = lt(r, Z); return q if cc in (ARM_CC_MI, ARM_CC_LT) else neg(q)
        if k != 'cmp' and cc in (ARM_CC_GT, ARM_CC_LE):
            q = lt(Z, r); return q if cc == ARM_CC_GT else neg(q)
        if k != 'cmp': raise Stop('condition %d after %s' % (cc, k))
        q = {ARM_CC_LT: lambda: lt(a, b), ARM_CC_GE: lambda: neg(lt(a, b)), ARM_CC_GT: lambda: lt(b, a), ARM_CC_LE: lambda: neg(lt(b, a)),
             ARM_CC_LO: lambda: lt(a, b, 0), ARM_CC_HS: lambda: neg(lt(a, b, 0)), ARM_CC_HI: lambda: lt(b, a, 0), ARM_CC_LS: lambda: neg(lt(b, a, 0))}
        return q[cc]()
    def run(s):
        """advance to the next event"""
        while True:
            fn, i, ctx = s.pc
            if i < 0: return ('ret',)
            tok = F[s.n][fn].toks[i]; SEEN[s.n].add((fn, i))
            if isinstance(tok, tuple) and tok[0] == 'br':
                cc = tok[1] >> 4; link = tok[1] & 1
                if cc != 14:
                    a, pol = s.cond(cc + 1); k = s.decided(a, pol)
                    if k is None: return 'if', a, pol
                    if k != pol: s.pc = fn, i + 1, ctx; continue
                if tok[2] in INL and tok[2] in F[s.n]:
                    if not link: raise Stop('tail call into an inlined function')
                    d = len(ctx)
                    for r in SAVED: s.set('save%d-%s' % (d, r), s.get(r))
                    s.set('lr', mk('ret', d)); s.pc = tok[2], 0, ctx + ((fn, i + 1),); continue
                if tok[2] == '__cxa_end_cleanup' and ctx:
                    # a cleanup of an inlined function ends: go on in the landing pad of the caller
                    L = landing(s.n, s.pc)
                    if L[-3:-2] == ('lp',):
                        fn2, i2, ctx2 = L[-2]
                        for r in SAVED: s.set(r, s.get('save%d-%s' % (len(ctx2), r)))
                        for r in ('r1', 'r2', 'r3', 'ip', 'lr'): s.set(r, fresh('dead-' + s.n))
                        s.pc = L[-2]; continue
                return 'call', tok[2], None, bool(link)
            x = ins(s.n, fn, i)
            if x is None: raise Stop('%s: not an instruction at %s+%x' % (s.n, fn, 4 * i))
            if x.cc not in (ARM_CC_AL, ARM_CC_INVALID):
                a, pol = s.cond(x.cc); k = s.decided(a, pol)
                if k is None: return 'if', a, pol
                if k != pol: s.pc = fn, i + 1, ctx; continue
            e = s.step(x, tok, fn, i, ctx)
            if e: return e
    def step(s, x, tok, fn, i, ctx):
        x._fn, x._i = fn, i
        m = re.sub(r'(eq|ne|hs|lo|mi|pl|hi|ls|ge|lt|gt|le)(?=\.|$)', '', x.mnemonic) if x.cc not in (ARM_CC_AL, ARM_CC_INVALID) else x.mnemonic
        o = x.operands; nx = fn, i + 1, ctx
        mem = next((q for q in o if q.type == ARM_OP_MEM), None)
        if o and o[0].type == ARM_OP_REG and o[0].reg == ARM_REG_PC and m in ('add', 'ldr'): return s.switch(x, m, fn, i, ctx)
        if m in ('b', 'bl') and o[0].type == ARM_OP_IMM: s.pc = fn, o[0].imm // 4, ctx; return
        if m == 'blx': return 'call', None, s.reg(x, o[0].reg), True
        if m == 'bx': return s.ret(s.reg(x, o[0].reg), ctx)
        if m in ('movw', 'movt') and isinstance(tok, tuple):
            r = tok[3]; v = dataterm(s.n, r)
            if m == 'movt' and s.reg(x, o[0].reg) != v: raise Stop('movt does not pair at %x' % (4 * i))
            s.set(x.reg_name(o[0].reg), v)
        elif m == 'movt': s.set(x.reg_name(o[0].reg), C(cv(s.reg(x, o[0].reg)) & 0xffff | o[1].imm << 16))
        elif m in ('mov', 'movw', 'movs', 'mvn'):
            v = s.opv(x, o[1])
            if m == 'mvn': v = C(~cv(v)) if isc(v) else plus(op('sub', C(0), v), -1)
            if m == 'movs': s.set('FL', ('mov', v, C(0), v))
            s.set(x.reg_name(o[0].reg), v)
        elif m in ('lsl', 'lsr', 'asr', 'lsls', 'lsrs', 'asrs', 'ror') or m.rstrip('s') in ('add', 'sub', 'rsb', 'and', 'orr', 'eor', 'bic', 'mul'):
            if m in ('lsls', 'lsrs', 'asrs'): fl, n = True, m[:-1]
            else: fl, n = x.update_flags, m if m in ('lsl', 'lsr', 'asr', 'ror') else m[:3]
            if len(o) == 2: a, b = s.reg(x, o[0].reg), s.opv(x, o[1])
            else: a, b = s.opv(x, o[1]), s.opv(x, o[2])
            if n in ('lsl', 'lsr', 'asr') and len(o) == 2 and o[1].shift.type: a, b = s.opv(x, o[1]), C(0)
            if n == 'rsb': n, a, b = 'sub', b, a
            v = op(n, a, b)
            if fl: s.set('FL', ('cmp' if n == 'sub' else 'res', a, b, v))
            s.set(x.reg_name(o[0].reg), v)
        elif m in ('sbcs', 'sbc', 'adc', 'adcs', 'rsc', 'rscs'):
            k, p, q, _ = s.st[s.n, 'FL']; a, b = s.opv(x, o[-2]), s.opv(x, o[-1])
            if m[:3] == 'rsc': a, b = b, a
            s.set(x.reg_name(o[0].reg), mk('op', m[:3], mk('op', 'pair', p, a), mk('op', 'pair', q, b)))
            if m[-1] == 's' :
                if m[:3] == 'adc' or k != 'cmp': raise Stop('flags of ' + m)
                s.set('FL', ('cmp', mk('op', 'pair', p, a), mk('op', 'pair', q, b), fresh('undef-flags')))
        elif m in ('mla', 'mls'):
            v = op('mul', s.reg(x, o[1].reg), s.reg(x, o[2].reg)); s.set(x.reg_name(o[0].reg), op('add' if m == 'mla' else 'sub', s.reg(x, o[3].reg), v))
        elif m in ('smull', 'umull'):
            a, b = s.reg(x, o[2].reg), s.reg(x, o[3].reg)
            if a > b: a, b = b, a
            s.set(x.reg_name(o[0].reg), op('mul', a, b)); s.set(x.reg_name(o[1].reg), mk('op', m + '.hi', a, b))
        elif m == 'clz': s.set(x.reg_name(o[0].reg), mk('op', m, s.reg(x, o[1].reg), C(0)))
        elif m == 'bfc': s.set(x.reg_name(o[0].reg), op('bic', s.reg(x, o[0].reg), C((1 << o[2].imm) - 1 << o[1].imm)))
        elif m in ('ubfx', 'sbfx'): s.set(x.reg_name(o[0].reg), mk('op', '%s%d.%d' % (m, o[2].imm, o[3].imm), s.reg(x, o[1].reg), C(0)))
        elif m == 'bfi':
            k = (1 << o[3].imm) - 1; n = o[2].imm; d = x.reg_name(o[0].reg)
            s.set(d, op('orr', op('bic', s.get(d), C(k << n)), op('lsl', op('and', s.reg(x, o[1].reg), C(k)), C(n))))
        elif m in ('uxtb', 'uxth', 'sxtb', 'sxth'): s.set(x.reg_name(o[0].reg), op(m, s.opv(x, o[1]), C(0)))
        elif m in ('cmp', 'cmn', 'tst', 'teq'):
            a, b = s.opv(x, o[0]), s.opv(x, o[1])
            if m == 'cmn': b = op('sub', C(0), b)
            if m in ('cmp', 'cmn'): s.set('FL', ('cmp', a, b, op('sub', a, b)))
            elif m == 'tst': s.set('FL', ('res', a, b, op('and', a, b)))
            else: s.set('FL', ('res', a, b, op('eor', a, b)))
        elif m in ('ldr', 'ldrb', 'ldrh', 'ldrsb', 'ldrsh', 'ldrd', 'ldrex', 'str', 'strb', 'strh', 'strd', 'strex'):
            z = {'b': 1, 'h': 2}.get(m[-1], 4); q = mem.mem; st = m[:3] == 'str'
            if q.base == ARM_REG_PC:
                w = F[s.n][fn].toks[i + 2 + q.disp // 4]
                if q.index: raise Stop('%s: %s %s' % (s.n, x.mnemonic, x.op_str))
                if not isinstance(w, int):
                    t, r = w[1], w[3]; w = dataterm(s.n, r)
                    if t == 25 and r[0] == 'sym': w = mk('gotpc', r[2] - 4 * (i + 2 + q.disp // 4))
                    elif t == 24: w = mk('gotoff', w)
                    elif t == 26: w = mk('gotsl', w)
                else: w = C(w)
                s.set(x.reg_name(o[0].reg), w); s.pc = nx; return
            b = s.reg(x, q.base); a = plus(b, q.disp)
            if q.index:
                v = s.reg(x, q.index)
                sh = mem.shift
                if sh.type: v = op({ARM_SFT_ASR: 'asr', ARM_SFT_LSL: 'lsl', ARM_SFT_LSR: 'lsr'}[sh.type], v, C(sh.value))
                a = op('sub' if q.scale == -1 or mem.subtracted else 'add', b, v)
            post = len([p for p in o if p.type != ARM_OP_MEM]) > (2 if m in ('ldrd', 'strd', 'strex') else 1)
            regs = [x.reg_name(p.reg) for p in o if p.type == ARM_OP_REG][: 2 if m in ('ldrd', 'strd', 'strex') else 1]
            if post or x.writeback:
                p = o[-1]
                if x.post_index if hasattr(x, 'post_index') else post:
                    w = plus(b, p.imm * (-1 if p.subtracted else 1)) if p.type == ARM_OP_IMM else plus(b, q.disp)
                    a = b
                else: w = a
            if m == 'strex': s.store(a, 4, s.get(regs[1])); s.set(regs[0], C(0))
            elif st:
                V = [s.get(r) for r in regs]
                for k, v in enumerate(V): s.store(plus(a, 4 * k), z, v)
            else:
                V = [s.load(plus(a, 4 * k), z) for k in range(len(regs))]
                if x.writeback: s.set(x.reg_name(q.base), w)
                for r, v in zip(regs, V):
                    if r == 'pc': return s.ret(v, ctx)
                    if m in ('ldrsb', 'ldrsh'): v = mk('op', m, v, C(0))
                    s.set(r, v)
            if x.writeback and st: s.set(x.reg_name(q.base), w)
        elif m in ('push', 'pop', 'ldm', 'stm', 'ldmia', 'stmia', 'stmib', 'ldmib', 'stmdb', 'ldmdb'):
            if m in ('push', 'pop'): b, L = 'sp', [x.reg_name(p.reg) for p in o]; wb = True
            else: b, L = x.reg_name(o[0].reg), [x.reg_name(p.reg) for p in o[1:]]; wb = x.writeback
            n = 4 * len(L); B = s.get(b); st = m in ('push', 'stm', 'stmia', 'stmib', 'stmdb'); down = m in ('push', 'stmdb', 'ldmdb')
            a = plus(B, -n if down else 0)
            if m[-2:] == 'ib': a = plus(a, 4)
            if st:
                V = [s.get(r) for r in L]
                for k, v in enumerate(V): s.store(plus(a, 4 * k), 4, v)
                if wb: s.set(b, plus(B, -n if down else n))
            else:
                V = [s.load(plus(a, 4 * k), 4) for k in range(len(L))]
                if wb: s.set(b, plus(B, -n if down else n))
                for r, v in zip(L, V):
                    if r != 'pc': s.set(r, v)
                if 'pc' in L: return s.ret(V[-1], ctx)
        elif m[0] == 'v': s.vfp(m.split('.')[0], x, mem)
        elif m in ('nop', 'dmb'): pass
        else: raise Stop('%s: %s %s' % (s.n, x.mnemonic, x.op_str))
        s.pc = nx
    def switch(s, x, m, fn, i, ctx):
        """add pc, pc, rN, lsl #2 with a table of branches behind it: one fork for each case"""
        o = x.operands
        if m != 'add' or o[1].reg != ARM_REG_PC or o[2].type != ARM_OP_REG or o[2].shift.type != ARM_SFT_LSL or o[2].shift.value != 2:
            raise Stop('%s: %s %s' % (s.n, x.mnemonic, x.op_str))
        v = s.reg(x, o[2].reg)
        if isc(v): s.pc = fn, i + 2 + cv(v), ctx; return
        n = min([cv(TAB[q][2]) for q, w in s.st['F'].items() if w and TAB[q][0] == 'ltu' and TAB[q][1] == v and isc(TAB[q][2])] or [0])
        if not n: raise Stop('switch without a limit')
        k0, d, s.dec, s.tag = s.tag or 0, s.dec, None, None
        for k in range(k0, n):
            atom = eqatom(v, C(k)); w = s.known(atom)
            if d is not None and k == k0: w = d
            if w is None: return 'if', atom, True, k
            if w: s.pc = fn, i + 2 + k, ctx; return
        return ('never',)
    def vfp(s, m, x, mem):
        # d registers are kept as two words
        W = lambda n: ['s%d' % (2 * int(n[1:]) + k) for k in (0, 1)] if n[0] == 'd' else [n]
        R = [x.reg_name(p.reg) for p in x.operands if p.type == ARM_OP_REG]
        if m == 'vmov':
            if x.operands[-1].type == ARM_OP_FP and R:
                for w in W(R[0]): s.set(w, mk('op', 'fconst', C(int(x.operands[-1].fp * 4096)), C(len(W(R[0])))))
                return
            if x.operands[-1].type != ARM_OP_REG or 'f64' in x.mnemonic and len(R) != 2: raise Stop('%s: %s %s' % (s.n, x.mnemonic, x.op_str))
            L = [w for n in R for w in (W(n) if n[0] in 'ds' and n[1:].isdigit() else [n])]; h = len(L) // 2
            V = [s.get(w) for w in L[h:]]
            for w, v in zip(L[:h], V): s.set(w, v)
            return
        if m not in ('vldr', 'vstr', 'vpush', 'vpop', 'vldmia', 'vstmia'):
            # arithmetic is not interpreted: the same operation on the same values is equal
            val = lambda r: s.get(r) if r[0] != 'd' else mk('op', 'pair', *[s.get(w) for w in W(r)])
            if m == 'vmrs':
                q = s.st[s.n, 'VF']; s.set('FL', ('vcmp', q[1], q[2], C(1))); return
            if m in ('vcmp', 'vcmpe'): s.set('VF', ('cmp', val(R[0]), val(R[1]) if len(R) > 1 else C(0), C(1))); return
            if m not in ('vadd', 'vsub', 'vmul', 'vdiv', 'vneg', 'vabs', 'vsqrt', 'vcvt', 'vcvtr', 'vmla', 'vmls', 'vnmul', 'vnmla', 'vnmls'):
                raise Stop('%s: %s %s' % (s.n, x.mnemonic, x.op_str))
            src = [val(r) for r in (R if m in ('vmla', 'vmls', 'vnmla', 'vnmls') else R[1:])]
            t = src[0]
            for v in src[1:] or [C(0)]: t = mk('op', x.mnemonic, t, v)
            L = W(R[0])
            for k, w in enumerate(L): s.set(w, t if len(L) == 1 else mk('op', 'half%d' % k, t, C(0)))
            return
        if m in ('vldr', 'vstr') and mem.mem.base == ARM_REG_PC:
            T = F[s.n][x._fn].toks[x._i + 2 + mem.mem.disp // 4:]
            if any(not isinstance(T[k], int) for k in range(len(W(R[0])))): raise Stop('%s: %s %s' % (s.n, x.mnemonic, x.op_str))
            for k, w in enumerate(W(R[0])): s.set(w, C(T[k]))
            return
        if m in ('vldr', 'vstr'):
            L = W(R[0]); a = plus(s.reg(x, mem.mem.base), mem.mem.disp); st = m == 'vstr'
            if mem.mem.base == ARM_REG_PC: raise Stop('%s: %s %s' % (s.n, x.mnemonic, x.op_str))
        else:
            b = 'sp' if m in ('vpush', 'vpop') else R.pop(0)
            L = [w for n in R for w in W(n)]; st = m in ('vpush', 'vstmia'); a = s.get(b)
            if m == 'vpush': a = plus(a, -4 * len(L))
            if m == 'vpush' or x.writeback or m == 'vpop': s.set(b, a if m == 'vpush' else plus(a, 4 * len(L)))
        for k, w in enumerate(L):
            if st: s.store(plus(a, 4 * k), 4, s.get(w))
            else: s.set(w, s.load(plus(a, 4 * k), 4))
    def ret(s, v, ctx):
        a = TAB[v]
        if a[0] == 'ret':
            if a[1] != len(ctx) - 1: raise Stop('return to another depth')
            for r in SAVED:
                if s.get(r) != s.get('save%d-%s' % (a[1], r)): raise Stop('callee-saved register')
            s.pc = ctx[-1] + (ctx[:-1],); return
        if v != mk('sym', 'init', 'lr'): raise Stop('%s: jump to %s' % (s.n, show(v)))
        s.pc = s.pc[0], -1, ()      # the state is already that of the caller
        return ('ret',)

SAVED = ['r4', 'r5', 'r6', 'r7', 'r8', 'sb', 'sl', 'fp', 'sp']
FSAVED = ['s%d' % i for i in range(16, 32)]
SEEN = {'T': set(), 'O': set()}

def landing(s, pc):
    """landing pad for an exception at the call pc: ('lp', pc', handlers), 'unwind' or 'terminate'"""
    fn, i, ctx = pc; t = EH[s].get(fn)
    if t is None: return ('terminate',) if t is None and fn in EH[s] else ('unwind',) if not ctx else ('ctx',) + landing(s, (ctx[-1][0], ctx[-1][1] - 1, ctx[:-1]))
    for a, n, l, _, act in t:
        if a <= 4 * i < a + n:
            # a catch (...) is always taken, a cleanup beside it adds nothing
            if l: return 'lp', (fn, l // 4, ctx), tuple(h for h in act if h != 'cleanup' or '*' not in act)
            return ('unwind',) if not ctx else ('ctx',) + landing(s, (ctx[-1][0], ctx[-1][1] - 1, ctx[:-1]))
    return ('terminate',)

def subst(st, x, y):
    """x == y is known: use one of the two terms everywhere (an older term never contains a newer one)"""
    if x < y: x, y = y, x
    memo = {x: y}
    def f(t):
        if t < x: return t
        if t not in memo:
            a = TAB[t]; k = KIDS.get(a[0], ())
            b = tuple(f(q) if i in k else q for i, q in enumerate(a))
            memo[t] = t if a == b else plus(b[1], b[2]) if a[0] == '+' else op(*b[1:]) if a[0] == 'op' else eqatom(*b[1:]) if a[0] == 'eq' else mk(*b)
        return memo[t]
    for k, v in list(st.items()):
        if k == 'F': st[k] = {f(q): w for q, w in v.items()}
        elif k[1] in ('FL', 'VF'): st[k] = (v[0],) + tuple(map(f, v[1:]))
        else: st[k] = f(v)

# ---- joining states --------------------------------------------------------------------
def join(A, B):
    """what holds in both; (state, changed against A)"""
    memo = {}; pairs = {}
    def au(x, y):
        if x == y and x in clean: return x
        if (x, y) in memo: return memo[x, y]
        a, b = TAB[x], TAB[y]; r = None
        if a[0] == b[0] != 'var' and len(a) == len(b):
            k = KIDS.get(a[0], ())
            if all(i in k or p == q for i, (p, q) in enumerate(zip(a, b))):
                r = mk(*[au(p, q) if i in k else p for i, (p, q) in enumerate(zip(a, b))])
        if r is None:
            r = x if x == y else fresh('dead' if dead(x) or dead(y) else 'phi-bool' if isbool(x) and isbool(y) else 'phi'); pairs[x, y] = r
        memo[x, y] = r
        return r
    clean = ()
    R = {}; changed = False
    for k in A:
        if k == 'F': continue
        if k not in B: changed = True; continue
        if k[1] in ('FL', 'VF'):
            if A[k][0] != B[k][0]: changed = True; continue
            R[k] = (A[k][0],) + tuple(au(p, q) for p, q in zip(A[k][1:], B[k][1:]))
        else: R[k] = au(A[k], B[k])
    pair = dict(memo); f = {}
    byb = collections.defaultdict(list)
    for p, r in memo.items(): byb[base(p[0])[0]].append((p, r))
    byop = collections.defaultdict(list)
    for q, v in B['F'].items(): byop[TAB[q][0], v].append(q)
    def au2(x, y):
        if (x, y) in pair: return pair[x, y]
        a, b = TAB[x], TAB[y]; k = KIDS.get(a[0], ())
        if a[0] == 'var' or a[0] != b[0] or len(a) != len(b) or not all(i in k or p == q for i, (p, q) in enumerate(zip(a, b))): return None
        L = [au2(p, q) if i in k else p for i, (p, q) in enumerate(zip(a, b))]
        return None if None in L else mk(*L)
    for q, v in A['F'].items():
        found = False
        for w in byop[TAB[q][0], v]:
            r = au2(q, w)
            if r is None and TAB[q][0] == 'eq':
                p, c, d = TAB[q]; r1, r2 = au2(c, TAB[w][2]), au2(d, TAB[w][1])
                if r1 is not None and r2 is not None: r = mk('eq', r1, r2)
            if r is not None: f[r] = v; found = True
        if not found:
            # x == c is stored for x + k == c + k, look for the sum
            a = TAB[q]; hit = False
            if a[0] == 'eq' and isc(a[2]):
                b, o = base(a[1])
                for (x, y), r in byb.get(b, ()):
                    c = C(sv(a[2]) - o + base(x)[1])
                    if known(B['F'], eqatom(y, c)) == v: hit = True; f[eqatom(r, c)] = v
            if not hit: changed = True
    # conditions of the current flags, whatever form they were stored in
    for s in 'TO':
        if (s, 'FL') not in R: continue
        for cc in (ARM_CC_EQ, ARM_CC_LT, ARM_CC_GT, ARM_CC_LO, ARM_CC_HI):
            try: L = [Side(s, X, None).cond(cc) for X in (A, B, R)]
            except Stop: continue
            u, v = known(A['F'], L[0][0]), known(B['F'], L[1][0])
            if None not in (u, v) and (u == L[0][1]) == (v == L[1][1]): f[L[2][0]] = (u == L[0][1]) == L[2][1]
    R['F'] = f
    seen = set()
    for (x, y), r in pairs.items():
        if TAB[x][0] != 'var' or x in seen: changed = True
        seen.add(x)
    return R, changed

# ---- the walk ---------------------------------------------------------------------------
def where(p): return '%x' % (4 * p[1]) if not p[2] else '%s+%x<%x' % (DN.get(p[0], p[0])[:30], 4 * p[1], 4 * p[2][0][1])
def walk():
    st = {'F': {}}
    for s in 'TO':
        for r in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7', 'r8', 'sb', 'sl', 'fp', 'ip', 'lr'): st[s, r] = mk('sym', 'init', r)
        st[s, 'sp'] = S(0)
        for r in FSAVED + ['s%d' % i for i in range(16)]: st[s, r] = mk('sym', 'init', r)
        st[s, 'M'] = mk('sym', 'init', 'M')
        st[s, 'FL'] = ('cmp', C(0), C(0), C(0))
    start = (NAME, 0, ()), (NAME, 0, ()), None
    states = {start: st}; todo = [start]; steps = 0; events = 0
    def go(key, st):
        # words below sp are dead
        for s in 'TO':
            b, o = base(st[s, 'sp'])
            for k in [k for k in st if k[0] == s and isinstance(k[1], int) and k[1] < o]: del st[k]
            n = len(key['TO'.index(s)][2])
            for k in [k for k in st if k[0] == s and isinstance(k[1], str) and k[1].startswith('save') and int(k[1][4:].split('-')[0]) >= n]: del st[k]
        if key not in states: states[key] = st; todo.append(key)
        else:
            J, ch = join(states[key], st)
            if ch:
                states[key] = J
                if key not in todo: todo.append(key)
    while todo:
        steps += 1
        if steps > 60000: problem('too many steps'); break
        key = todo.pop(0); st = dict(states[key]); st['F'] = dict(st['F'])
        a, b = (Side(q, st, p, key[2][1] if key[2] and key[2][0] == q else None) for q, p in zip('TO', key))
        if key[2] and len(key[2]) > 2: (a if key[2][0] == 'T' else b).tag = key[2][2]
        if TRACE: print('step', where(key[0]), where(key[1]), key[2], [(show(q, 4), v) for q, v in st['F'].items()], 'FL', [show(q,4) for q in st['T','FL'][1:]], [show(q,4) for q in st['O','FL'][1:]])
        try: e, f = a.run(), b.run()
        except Stop as x: problem('STOP', str(x), where(a.pc), where(b.pc)); continue
        here = where(a.pc), where(b.pc)
        def fork(e, sides):
            _, atom, pol = e[:3]
            for tv in (True, False):
                s2 = dict(st); s2['F'] = dict(st['F']); s2['F'][atom] = tv
                q = TAB[atom]
                if tv and q[0] == 'eq' and not isc(q[1]) and not isc(q[2]):
                    subst(s2, q[1], q[2]); s2['F'][atom] = True      # keep it: one side may load the value again
                go((a.pc, b.pc, (sides, tv == pol) + e[3:]), s2)
        if 'never' in (e[0], f[0]): continue       # every case of the switch is excluded
        if e[0] == 'if': fork(e, 'T'); continue
        if f[0] == 'if':
            # the original may have decided the same condition on its own copy of the data
            for q, v in st['F'].items():
                if TAB[q][0] == TAB[f[1]][0] and trial(q, f[1]):
                    s2 = dict(st); s2['F'] = dict(st['F']); s2['F'][f[1]] = v
                    go((a.pc, b.pc, ('O', v == f[2]) + f[3:]), s2); break
            else: fork(f, 'O')
            continue
        events += 1
        if e[0] != f[0]: problem('event', here, e[:2], f[:2]); continue
        if not eq(a.get('M'), b.get('M')): problem('memory', here, show(a.get('M'), 5), show(b.get('M'), 5)); continue
        if e[0] == 'ret':
            for r in SAVED + FSAVED:
                w = S(0) if r == 'sp' else mk('sym', 'init', r)
                if a.get(r) != w or b.get(r) != w: problem('register not restored', here, r)
            for r in ('r0', 'r1', 's0', 's1', 's2', 's3'):
                if r in RETS and not eq(a.get(r), b.get(r)): problem('return value', here, r, show(a.get(r)), show(b.get(r)))
                elif not eq(a.get(r), b.get(r)) and not (dead(a.get(r)) and dead(b.get(r))): note('return value differs (noise if void)', here, r, show(a.get(r)), show(b.get(r)))
            continue
        _, n, t, link = e
        if (n is None) != (f[1] is None) or n != f[1] or link != f[3]: problem('call', here, n and DN.get(n, n), f[1] and DN.get(f[1], f[1])); continue
        if t is not None and not eq(t, f[2]): problem('virtual call', here, show(t), show(f[2])); continue
        cname = DN.get(n, n) if n else 'virtual ' + show(t)
        k, sure = nargs(n) if n else next(((v, 'x') for p, v in NARG if p in cname), (4, False))
        # a returned object is a hidden first argument and the names do not tell: with an object in r0
        # one more register counts. -xNAME=N says how many there really are
        if sure != 'x' and TAB[a.get('r0')][0] == TAB[b.get('r0')][0] == 'S': k += 1
        ospT, ospO = base(a.get('sp'))[1], base(b.get('sp'))[1]
        for j in range(max(k, 4)):
            x, y = (a.get('r%d' % j), b.get('r%d' % j)) if j < 4 else (a.get(ospT + 4 * j - 16), b.get(ospO + 4 * j - 16))
            if j >= k and TAB[x][0] == TAB[y][0] == 'S' and x != y: note('leftover argument', cname, j); continue
            if not eq(x, y) and not (st['F'].get(mk('eq', x, y)) or st['F'].get(mk('eq', y, x))):
                if dead(x) and dead(y): continue      # garbage left in the register
                if j < k: problem('argument', here, cname, j, show(x), show(y))
                else: note('leftover argument', cname, j)
            elif TAB[x][0] == 'S' and j < max(k, 4):
                p, q = TAB[x][1], TAB[y][1]
                for w in range(SIZE.get(p, 1)):
                    u, v = st.get(('T', p + 4 * w)), st.get(('O', q + 4 * w))
                    if u is None and v is None: continue
                    if u is None or v is None or not eq(u, v): problem('contents of a stack argument', cname, j, 'sp%+d' % p, w, u and show(u), v and show(v))
        nf = fargs(n) if n else 0
        for j in range(max(nf, 4)):
            x, y = a.get('s%d' % j), b.get('s%d' % j)
            if eq(x, y) or (dead(x) and dead(y)): continue
            if j < nf: problem('float argument', here, cname, j, show(x), show(y))
            else: note('leftover float argument', cname, j)
        # after the call: memory and stack objects may have changed
        def after(st):
            m = fresh('M'); st['T', 'M'] = st['O', 'M'] = m
            done = set()
            for p, q in SMAP.items():
                for w in range(SIZE.get(p, 1)):
                    u, v = ('T', p + 4 * w), ('O', q + 4 * w)
                    if u in done or p + 4 * w >= 0 or p < ospT: continue
                    done.add(u)
                    same = u in st and v in st and eq(st[u], st[v]) or (u not in st and v not in st)
                    x = fresh('obj%d' % (p + 4 * w))
                    st[u] = x; st[v] = x if same else fresh('objO')
            for s in 'TO':
                for r in ['r1', 'r2', 'r3', 'ip', 'lr'] + ['s%d' % i for i in range(16)]: st[s, r] = fresh('dead-' + s)
                st[s, 'FL'] = ('cmp', fresh('dead'), fresh('dead'), fresh('dead'))
            for i in range(4): st['T', 's%d' % i] = st['O', 's%d' % i] = fresh('fret')
            st['T', 'r0'] = st['O', 'r0'] = fresh('bool' if n and any(k in DN.get(n, n) for k in BOOL) else 'ret'); st['T', 'r1'] = st['O', 'r1'] = fresh('ret1')
        # exception edge
        L, R = landing('T', a.pc), landing('O', b.pc)
        while L[0] == 'ctx': L = L[1:]
        while R[0] == 'ctx': R = R[1:]
        if L[0] != R[0] or (L[0] == 'lp' and L[2] != R[2]):
            (note if NAME.startswith('_ZTh') or n and DN.get(n, n).split('(')[0].split('::')[-1] in NOTHROW else problem)('exception', here, cname, L, R)
        elif L[0] == 'lp':
            s2 = dict(st); s2['F'] = dict(st['F']); after(s2)
            for s, (fn, i, ctx), pc in (('T', L[1], a.pc), ('O', R[1], b.pc)):
                if len(ctx) < len(pc[2]):
                    for r in SAVED: s2[s, r] = st[s, 'save%d-%s' % (len(ctx), r)]
            go((L[1], R[1], None), s2)
        if n in NORET: continue
        if not link: continue     # tail call
        s2 = dict(st); s2['F'] = dict(st['F']); after(s2)
        adv = lambda p: (p[0], p[1] + 1, p[2])
        go((adv(a.pc), adv(b.pc), None), s2)
    return len(states), steps, events
NOTHROW = {'free', 'qFree', 'operator delete'}
while True:
    n0 = dict(SMAP), dict(DMAP); problems.clear(); notes.clear(); SEEN['T'].clear(); SEEN['O'].clear()
    r = walk()
    if (dict(SMAP), dict(DMAP)) == n0: break
    INV = {k: a for a, k in DMAP.items()}
print('##', DN[NAME], '%d states, %d steps, %d calls and returns' % r)
for s in 'TO':
    toks = F[s][NAME].toks; un = [i for i in range(len(toks)) if (NAME, i) not in SEEN[s]]
    print('  %s: %d of %d words executed; not: %s' % (s, len(toks) - len(un), len(toks), ' '.join('%x' % (4 * i) for i in un[:60])))
print('  stack objects:', ' '.join('%d%s' % (a, '' if a == b else '->%d' % b) for a, b in sorted(SMAP.items())))
for a, b in DMAP.items(): print('  data %x -> %s+%x' % (a, *b))
for k, v in problems.items(): print('  PROBLEM', *k, 'x%d' % v)
for k, v in notes.items(): print('  note', *k, 'x%d' % v)
print('  RESULT:', 'DIFFERENT OR UNKNOWN' if problems else 'equal')
