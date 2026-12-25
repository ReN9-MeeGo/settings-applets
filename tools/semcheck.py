#!/usr/bin/env python3
"""Behaviour check of non-matching functions: target (original) vs base (ours).

Usage: semcheck.py [-v] [-n N] [unit ...]     (run in the repo root; default: all units)
Units from data/units.json, functions that quickreport.py counts as
matching are skipped (no build/report.json here).
       semcheck.py -f <unit> <demangled-name>   (all facts of one function, both sides)

For each function present on both sides it extracts register-agnostic facts:
  calls   multiset of callees (PLT, local, tail calls, indirect calls by load offset)
  order   callee sequence in address order (first occurrences)
  args    constant r0-r3 values at each call (immediates, strings, symbols, pool consts)
  fields  set of (read/write, width, offset) of loads/stores off non-stack registers
  cmps    multiset of compare immediates; count of conditional branches; atomics
and ranks the functions whose facts differ. Scheduling, register choice and block
order do not change these facts; a missing guard, call, field or constant does.
"""
import collections, json, os, re, struct, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import objfuncs

TC = os.path.expanduser('~/QtSDK/Madde/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-'
                        'x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-')


class Obj:
    """Minimal ELF32 LE relocatable reader: symbol -> section bytes."""
    def __init__(self, path):
        d = self.d = open(path, 'rb').read()
        shoff, = struct.unpack_from('<I', d, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x2e)
        self.sh = [struct.unpack_from('<IIIIIIIIII', d, shoff + i * shentsize) for i in range(shnum)]
        strs = self.sh[shstrndx]
        self.secname = [self.cstr(strs[4] + s[0]) for s in self.sh]
        self.syms = {}
        for i, s in enumerate(self.sh):
            if s[1] != 2:  # SHT_SYMTAB
                continue
            stroff = self.sh[s[6]][4]
            for k in range(s[5] // 16):
                nm, val, size, info, oth, shn = struct.unpack_from('<IIIBBH', d, s[4] + k * 16)
                name = self.cstr(stroff + nm)
                if name and 0 < shn < len(self.sh):
                    self.syms.setdefault(name, (shn, val))

    def cstr(self, off):
        e = self.d.index(b'\0', off)
        return self.d[off:e].decode('latin1')

    def is_cstr(self, off):
        e = self.d.find(b'\0', off, off + 256)
        return e - off >= 2 and all(32 <= c < 127 for c in self.d[off:e])

    def resolve(self, name, addend=0):
        """Behaviour-relevant spelling of a data reference."""
        if name in self.secname:
            shn, val = self.secname.index(name), 0
        elif name in self.syms:
            shn, val = self.syms[name]
        else:
            return name                       # external symbol: its name is the fact
        sec = self.secname[shn]
        off = self.sh[shn][4] + val + addend
        if not (name.startswith('.') or name.startswith('DAT_') or name == sec):
            # gcc may address a literal through a nearby named object in .rodata
            if addend and sec.startswith('.rodata') and self.is_cstr(off):
                return 'str:' + repr(self.cstr(off))[:60]
            return name                       # named object (vtable, staticMetaObject ...)
        if sec.startswith('.rodata') and self.is_cstr(off):
            return 'str:' + repr(self.cstr(off))[:60]
        if sec.startswith('.rodata.str'):
            return 'str:' + repr(self.cstr(off))[:60]
        if sec.startswith('.rodata.cst8'):
            return 'f:%g' % struct.unpack_from('<d', self.d, off)
        if sec.startswith('.rodata.cst4'):
            return 'f:%g' % struct.unpack_from('<f', self.d, off)
        # Target units hold a strings blob in .rodata.str*; other data is anonymous.
        if self.sh[shn][1] == 1 and self.sh[shn][2] & 0x20:  # SHF_STRINGS
            return 'str:' + repr(self.cstr(off))[:60]
        return '<data>'


INS = re.compile(r'^\s*([0-9a-f]+):\t([0-9a-f]{8}) \t(\S+)\s*(.*)$')
REL = re.compile(r'^\t+([0-9a-f]+): (R_ARM_\w+)\t(.*)$')
HDR = re.compile(r'^([0-9a-f]+) <(.*)>:$')
COND = 'eq|ne|cs|cc|hs|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le'


def disasm(path):
    """All executable sections (inline functions sit in COMDAT .text.<name> sections).
    Each section is moved to its own 16 MB window so addresses stay unique."""
    raw = subprocess.run([TC + 'objdump', '-drz', path], capture_output=True, text=True).stdout
    dem = subprocess.run(['c++filt'], input=raw, capture_output=True, text=True).stdout
    funcs, cur, relocs, words = [], None, {}, {}
    base, nsec = 0, 0
    for line, mline in zip(dem.splitlines(), raw.splitlines()):
        if line.startswith('Disassembly of section '):
            nsec += 1; base = nsec << 24
            continue
        m = HDR.match(line)
        if m:
            cur = (m.group(2), base + int(m.group(1), 16), [], HDR.match(mline).group(2))
            funcs.append(cur)
            continue
        m = INS.match(line)
        if m and cur:
            a = base + int(m.group(1), 16)
            words[a] = int(m.group(2), 16)
            ops = re.sub(r'\s*;.*$', '', m.group(4)).strip()
            ops = re.sub(r'^([0-9a-f]+) <', lambda t: '%x <' % (base + int(t.group(1), 16)), ops)
            pool = re.search(r';\s*([0-9a-f]+) <', m.group(4))
            cur[2].append([a, m.group(3), ops, pool and base + int(pool.group(1), 16)])
            continue
        m = REL.match(line)
        if m:
            relocs[base + int(m.group(1), 16)] = (m.group(2), m.group(3).strip())
    return funcs, relocs, words


def split_ops(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '[{': depth += 1
        if ch in ']}': depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur.strip()); cur = ''
        else:
            cur += ch
    if cur.strip(): out.append(cur.strip())
    return out


def imm(s):
    s = s.lstrip('#')
    try:
        return int(s, 0)
    except ValueError:
        return None


def base_op(mn):
    """('ldr', cond?) from e.g. 'ldrne', 'movseq', 'bxne'."""
    for b in ('vldr', 'vstr', 'vmov', 'vcmpe', 'vcmp', 'ldrex', 'strex', 'ldrsh', 'ldrsb', 'ldrh',
              'ldrb', 'ldrd', 'strh', 'strb', 'strd', 'ldr', 'str', 'movw', 'movt', 'mov', 'mvn',
              'cmp', 'cmn', 'tst', 'teq', 'add', 'sub', 'blx', 'bl', 'bx', 'b'):
        if mn.startswith(b):
            rest = mn[len(b):].split('.')[0]
            if rest.startswith('s') and b not in ('b',) and rest[1:] in ('',) + tuple(COND.split('|')):
                rest = rest[1:]
            if rest == '' or re.fullmatch(COND, rest):
                return b, bool(rest)
    return mn, False


STACK = ('sp', 'fp')
KEEP = ('imm', 'str', 'sym', 'adr', 'k', 'f', 'got')


def facts(obj, fn, relocs, words):
    name, start, ins = fn[:3]
    end = ins[-1][0] + 4 if ins else start
    F = dict(calls=collections.Counter(), seq=[], args=collections.defaultdict(collections.Counter),
             fields=set(), stores=set(), cmps=collections.Counter(), cbr=0, atomics=0, consts=collections.Counter())
    reg = {}

    def pool(addr):
        if addr in relocs:
            t, s = relocs[addr]
            m = re.match(r'(.*?)(?:\+0x([0-9a-f]+))?$', s)
            sym, add = m.group(1), int(m.group(2) or '0', 16) + words.get(addr, 0)
            if t == 'R_ARM_GOTPC':
                return ('got_base', None)
            if t == 'R_ARM_GOT32':
                return ('got', obj.resolve(sym, 0))
            return ('sym', obj.resolve(sym, add))
        v = words.get(addr)
        if v is None:
            return None
        return ('k', v)

    def call(callee):
        F['calls'][callee] += 1
        F['seq'].append(callee)
        args = []
        for r in argregs(callee):
            t = reg.get(r)
            if t and t[0] in KEEP + ('ld',):
                if r == 'r0' and t[0] == 'ld':
                    continue
                args.append('%s=%s' % (r, fmt(t)))
        F['args'][callee][tuple(args)] += 1
        for r in ('r0', 'r1', 'r2', 'r3', 'ip', 'lr'):
            reg.pop(r, None)

    for a, mn, ops, pooladdr in ins:
        if (a in relocs and mn == '.word') or (a in words and pooladdr is None and mn == '.word'):
            continue
        b, cond = base_op(mn)
        o = split_ops(ops)
        rel = relocs.get(a)
        dst = o[0] if o else None

        def setr(t):
            if dst is None: return
            if t is None: reg.pop(dst, None)
            elif cond: reg[dst] = (t[0], t[1], 'c')
            else: reg[dst] = t

        if b in ('bl', 'b', 'blx', 'bx'):
            if rel and rel[0] in ('R_ARM_PLT32', 'R_ARM_CALL', 'R_ARM_JUMP24'):
                if b == 'b' and cond:
                    F['cbr'] += 1
                call(rel[1]); continue
            m = re.match(r'([0-9a-f]+) <(.*)>', ops)
            if m:
                tgt, label = int(m.group(1), 16), m.group(2)
                if start <= tgt < end:
                    if cond: F['cbr'] += 1
                    continue
                if '+0x' not in label:
                    if b == 'b' and cond: F['cbr'] += 1
                    call(label)
                    continue
                continue
            if b in ('blx', 'bx') and dst and dst != 'lr':
                t = reg.get(dst)
                call('indirect[%s]' % (fmt(t) if t else '?'))
            continue
        if b in ('movw', 'movt') and rel:       # absolute address: movw has the name and the addend
            if b == 'movw':
                m = re.match(r'(.*?)(?:\+0x([0-9a-f]+))?$', rel[1])
                setr(('sym', obj.resolve(m.group(1), int(m.group(2) or '0', 16) + (imm(o[1]) or 0))))
            continue
        if b in ('mov', 'mvn', 'movw') and len(o) == 2:
            v = imm(o[1])
            if v is not None:
                if b == 'mvn': v = ~v & 0xffffffff
                F['consts'][v] += 0
                setr(('imm', v))
            elif o[1] in reg and len(o[1]) <= 3:
                setr(reg[o[1]])
            else:
                setr(None)
            continue
        if b == 'movt' and len(o) == 2:
            t = reg.get(dst)
            v = imm(o[1])
            setr(('imm', ((v or 0) << 16) | (t[1] & 0xffff if t and t[0] == 'imm' else 0)))
            continue
        if b in ('ldr', 'vldr') and pooladdr is not None and len(o) == 2 and '[pc' in o[1]:
            t = pool(pooladdr)
            if t and t[0] == 'k' and b == 'vldr':
                v = words.get(pooladdr, 0)
                if o[0].startswith('d'):
                    v = struct.unpack('<d', struct.pack('<II', v, words.get(pooladdr + 4, 0)))[0]
                else:
                    v = struct.unpack('<f', struct.pack('<I', v))[0]
                t = ('f', '%g' % v)
            if t and t[0] in ('k', 'f'):
                F['consts'][t[1]] += 1
            setr(t)
            continue
        if b in ('ldr', 'ldrb', 'ldrh', 'ldrsh', 'ldrsb', 'ldrd', 'vldr', 'str', 'strb', 'strh',
                 'strd', 'vstr') and len(o) >= 2:
            m = re.match(r'\[(\w+)(?:, (#-?\w+|\w+))?\]', o[1])
            if not m:
                if b.startswith('ld'): setr(None)
                continue
            base, off = m.group(1), m.group(2)
            if o[1].endswith('!') or len(o) > 2:  # writeback changes the base
                reg.pop(base, None)
            if off and not off.startswith('#'):  # register offset
                bt, ot = reg.get(base), reg.get(off)
                g = bt if bt and bt[0] == 'got' else (ot if ot and ot[0] == 'got' else None)
                if b.startswith('ld'):
                    setr(('adr', g[1]) if g else None)
                continue
            off = imm(off) if off else 0
            if base not in STACK and base != 'pc':
                w = {'b': 1, 'h': 2, 'd': 8}.get(b[-1], 4) if b[0] != 'v' else 'v'
                F['fields'].add(('R' if 'ld' in b else 'W', w, off))
            if b in ('str', 'strb', 'strh') and o[0] in reg and reg[o[0]][0] == 'imm':
                # constant stores: QDebug's message type (qWarning/qCritical) is one
                v = reg[o[0]][1]
                F['stores'].add(('s', v) if base in STACK else ('f', off, v))
            if b.startswith('ld') or b == 'vldr':
                setr(('ld', off) if base not in STACK else None)
            continue
        if b == 'add' and len(o) == 3:
            x, y = reg.get(o[1]) if o[1] != 'pc' else ('pc', None), reg.get(o[2])
            v = imm(o[2])
            if v is not None:
                if x and x[0] in ('adr', 'sym'):
                    setr((x[0], '%s+%d' % (x[1], v)))
                else:
                    setr(None)
                continue
            for t in (x, y):
                if t and t[0] in ('sym', 'adr', 'str'):
                    setr(t); break
            else:
                setr(('got_base', None) if any(t and t[0] in ('got_base', 'pc') for t in (x, y)) else None)
            continue
        if b in ('cmp', 'cmn', 'tst') and len(o) == 2:
            v = imm(o[1])
            F['cmps']['%s #%s' % (b, v) if v is not None else '%s reg' % b] += 1
            continue
        if b.startswith('vcmp'):
            F['cmps']['vcmp %s' % (o[1] if len(o) > 1 and o[1].startswith('#') else 'reg')] += 1
            continue
        if b == 'ldrex':
            F['atomics'] += 1; setr(None); continue
        if b in ('ldm', 'pop') or mn.startswith(('ldm', 'pop')):
            for r in re.findall(r'\b(r\d+|ip|lr|sl|fp)\b', ops):
                reg.pop(r, None)
            continue
        if dst in ('r0', 'r1', 'r2', 'r3', 'ip', 'lr') or (dst and dst[0] == 'r'):
            setr(None)
    return F


def argregs(callee):
    """Registers that carry arguments, from the demangled signature (AAPCS, softfp)."""
    m = re.match(r'(.*?)\((.*)\)( const)?$', callee)
    if not m or callee.startswith('indirect['):
        return ('r0', 'r1', 'r2', 'r3')
    name, params = m.group(1), m.group(2)
    ps, depth, cur = [], 0, ''
    for ch in params:
        depth += ch in '<(' ; depth -= ch in '>)'
        if ch == ',' and depth == 0: ps.append(cur.strip()); cur = ''
        else: cur += ch
    if cur.strip() and cur.strip() != 'void': ps.append(cur.strip())
    n = 1 if '::' in name and not name.startswith('operator') else 0
    for p in ps:
        if p in ('double', 'long long', 'unsigned long long'):
            n += n & 1; n += 2
        else:
            n += 1
    return ('r0', 'r1', 'r2', 'r3')[:min(n, 4)]


def fmt(t):
    if t is None: return '?'
    k, v = t[0], t[1]
    s = {'imm': lambda: '#%d' % (v if v < 0x80000000 else v - 0x100000000),
         'k': lambda: 'k:0x%x' % v, 'ld': lambda: 'ld+%d' % v}.get(k, lambda: '%s:%s' % (k, v))()
    return s + ('?' if len(t) > 2 else '')


def load(path):
    obj = Obj(path)
    funcs, relocs, words = disasm(path)
    count = collections.Counter(f[0] for f in funcs)
    res, seen = {}, collections.Counter()
    for f in funcs:
        n = f[0]
        if count[n] > 1:
            key = '%s#%s' % (n, f[3][-6:])
        else:
            key = n if not seen[n] else '%s#%d' % (n, seen[n])
        seen[n] += 1
        res[key] = (f, obj, relocs, words, f[3])
    return res


def compare(A, B):
    """Return (score, [reasons])."""
    score, why = 0, []
    ca, cb = A['calls'], B['calls']
    miss, extra = set(ca) - set(cb), set(cb) - set(ca)
    for c in sorted(miss):
        score += 10; why.append('missing call %s x%d' % (c[:70], ca[c]))
    for c in sorted(extra):
        score += 10; why.append('extra call %s x%d' % (c[:70], cb[c]))
    for c in sorted(set(ca) & set(cb)):
        if ca[c] != cb[c]:
            score += 2; why.append('call count %s %d->%d' % (c[:60], ca[c], cb[c]))
        ga = {g for g in A['args'][c] if g}; gb = {g for g in B['args'][c] if g}
        if ga != gb:
            # A field-load difference alone is weaker than a constant difference.
            strong = any(not x.split('=', 1)[1].startswith('ld+') for g in ga ^ gb for x in g)
            score += 6 if strong else 2
            why.append('args %s: T%s O%s' % (c[:50], sorted(ga - gb)[:3], sorted(gb - ga)[:3]))
    if not miss and not extra:
        fa = list(dict.fromkeys(A['seq'])); fb = list(dict.fromkeys(B['seq']))
        if fa != fb:
            score += 1; why.append('call order differs')
    fa, fb = A['fields'], B['fields']
    if fa != fb:
        d = ['T' + ('%s%s@%d' % x) for x in sorted(fa - fb, key=str)] + ['O' + ('%s%s@%d' % x) for x in sorted(fb - fa, key=str)]
        score += 3 * len(d); why.append('fields ' + ' '.join(d[:8]))
    if A['cmps'] != B['cmps']:
        d = (A['cmps'] - B['cmps']), (B['cmps'] - A['cmps'])
        score += 3 * (sum(d[0].values()) + sum(d[1].values()))
        why.append('cmps T%s O%s' % (dict(d[0]), dict(d[1])))
    if A['cbr'] != B['cbr']:
        score += abs(A['cbr'] - B['cbr']); why.append('cond branches %d->%d' % (A['cbr'], B['cbr']))
    if A['stores'] != B['stores']:
        d = ['T%s' % (x,) for x in sorted(A['stores'] - B['stores'], key=str)] + \
            ['O%s' % (x,) for x in sorted(B['stores'] - A['stores'], key=str)]
        score += 3 * len(d); why.append('const stores ' + ' '.join(d[:8]))
    if A['atomics'] != B['atomics']:
        score += 2 * abs(A['atomics'] - B['atomics'])
        why.append('atomics %d->%d' % (A['atomics'], B['atomics']))
    ka = {k for k in A['consts'] if A['consts'][k]}; kb = {k for k in B['consts'] if B['consts'][k]}
    if ka != kb:
        score += 3; why.append('pool consts T%s O%s' % (sorted(ka - kb, key=str)[:4], sorted(kb - ka, key=str)[:4]))
    return score, why


def matching(u):
    """Mangled names of the functions quickreport.py counts as matching in unit u."""
    T, B = (objfuncs.load('build/%s/%s.o' % (d, u)) for d in ('target', 'base'))
    return {n for n in T if n in B and objfuncs.compare(B[n], T[n]) != 'differs'}


def units():
    """Units with an object on both sides, in data/units.json (address) order."""
    return [u for u in json.load(open('data/units.json'))
            if os.path.exists('build/target/%s.o' % u) and os.path.exists('build/base/%s.o' % u)]


def main():
    argv = sys.argv[1:]
    if argv[:1] == ['-c']:
        # -c unit name callee [N]: the N instructions before each call to callee
        u, n, c = argv[1:4]
        N = int(argv[4]) if len(argv) > 4 else 6
        for side in ('target', 'base'):
            D = load('build/%s/%s.o' % (side, u))
            k = n if n in D else next((k for k in D if n in k), None)
            f, obj, relocs, words = D[k][:4]
            print('==', side, k)
            ins = f[2]
            for i, (a, mn, ops, pa) in enumerate(ins):
                r = relocs.get(a)
                if (r and c in r[1] and mn.startswith('b')) or (not r and mn.startswith('b') and c in ops):
                    for a2, mn2, ops2, pa2 in ins[max(0, i - N):i + 1]:
                        extra = ''
                        if pa2 is not None and mn2 != '.word':
                            t = relocs.get(pa2)
                            extra = '  ; ' + (obj.resolve(t[1].split('+')[0], words.get(pa2, 0)) if t else hex(words.get(pa2, 0)))
                        print('  %4x %-7s %s%s' % (a2 - f[1], mn2, ops2[:60], extra[:70]))
                    print('  --')
        return
    if argv[:1] == ['-f']:
        u, n = argv[1], argv[2]
        for side in ('target', 'base'):
            D = load('build/%s/%s.o' % (side, u))
            k = n if n in D else next((k for k in D if n in k), None)
            if not k: print(side, 'not found'); continue
            F = facts(D[k][1], D[k][0], D[k][2], D[k][3])
            print('==', side, k)
            for key in ('seq', 'args', 'fields', 'stores', 'cmps', 'cbr', 'atomics', 'consts'):
                v = F[key]
                if key == 'args': v = {c: dict(g) for c, g in v.items() if any(g)}
                if key == "fields": v = sorted(v, key=str)
                if key == 'consts': v = {k: c for k, c in v.items() if c}
                print('  %s: %s' % (key, v))
        return
    verbose = '-v' in argv
    top = int(argv[argv.index('-n') + 1]) if '-n' in argv else 10 ** 6
    argv = [a for i, a in enumerate(argv) if a not in ('-v', '-n') and (i == 0 or argv[i - 1] != '-n')]
    rows, missing = [], []
    for u in argv or units():
        if u not in units(): sys.exit('no objects on both sides: ' + u)
        T, B = load('build/target/%s.o' % u), load('build/base/%s.o' % u)
        ok = matching(u)
        for k, t in T.items():
            p = None
            if t[4] in ok:      # quickreport: matching code
                continue
            if k not in B:
                missing.append((u, k)); continue
            FA = facts(t[1], t[0], t[2], t[3])
            FB = facts(B[k][1], B[k][0], B[k][2], B[k][3])
            s, why = compare(FA, FB)
            if s:
                rows.append((s, u, k, p, why))
    # C1/C2 (and D0/D1/D2) copies of one function: show the first only when identical.
    seen = {}
    rows = [r for r in rows if not ('#' in r[2] and seen.get((r[1], r[2].split('#')[0])) == r[4])
            and not seen.__setitem__((r[1], r[2]), r[4])]
    rows.sort(key=lambda r: -r[0])
    for s, u, k, p, why in rows[:top]:
        print('%4d %-28s %-60s %5s  %s' % (s, u[:28], k[:60], '%.0f' % p if p is not None else '-',
                                         ('\n' + ' ' * 8).join(why) if verbose else '; '.join(why)[:160]))
    if missing:
        print('-- %d target functions with no counterpart in base' % len(missing))
        if verbose:
            for u, k in missing: print('   ', u, k[:90])


if __name__ == '__main__':
    main()
