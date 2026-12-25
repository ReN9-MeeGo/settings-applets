#!/usr/bin/env python3
"""Functions of a relocatable object as comparable token lists.

A token is an instruction word, or a tuple for a word that refers to something:
  ('br', op, name)          branch to another function
  ('ref', kind, word, ref)  movw/movt/literal; ref is ('str', text), ('sym', name, off),
                            ('in', off) inside the same function, or ('data', section, name)
Both sides resolve section anchors and .LC labels, so strings are compared as text and named
data by name. compare() returns 'ok', 'names' (only FUN_/DAT_ names are still open) or
'differs'."""
import collections, re, struct, sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen_target import Elf

ABS32, PLT32, CALL, JUMP24, MOVW, MOVT = 2, 27, 28, 29, 43, 44
REL32 = 3


WHERE = {}      # ('T'|'O', ref) -> where the data is: address in the original, (bytes, offset, section) in ours


def clean(n):
    n = re.sub(r'^_GLOBAL__I_.*', '_GLOBAL__I_', n)
    n = re.sub(r'^_GLOBAL__D_.*', '_GLOBAL__D_', n)
    n = re.sub(r'^_ZL\d+(?=qt_meta_)', '', n)
    return n


class Func:
    def __init__(self, name, size):
        self.name, self.size, self.toks, self.calls, self.strs = name, size, [], [], []


def cstr(b, o):
    e = b.find(b'\0', o)
    return b[o:e] if e >= 0 else None


def load(path):
    E = Elf(path)
    S = E.sections
    syms = E.symtab()
    for s in syms:
        s['sec'] = S[s['shndx']]['name'] if 0 < s['shndx'] < len(S) else None
    text = lambda i: 0 < i < len(S) and S[i]['name'].startswith('.text') and S[i]['size']
    fsyms = [s for s in syms if s['type'] == 2 and text(s['shndx']) and s['size']]
    fsyms.sort(key=lambda s: (s['shndx'], s['value']))
    clones = {}
    for s in fsyms:
        if re.fullmatch(r'T\.\d+', s['name']):
            clones[s['name']] = 'T.clone%d' % len(clones)
    nm = lambda n: clean(clones.get(n, n))
    at = {(s['shndx'], s['value']): nm(s['name']) for s in fsyms}
    objs = collections.defaultdict(list)     # named data per section
    for s in syms:
        if s['name'] and s['name'][0] not in '.$' and s['shndx'] and s['shndx'] < 0xff00 and s['type'] != 2:
            objs[s['shndx']].append((s['value'], max(s['size'], 1), s['name']))
    rel = collections.defaultdict(dict)
    for r in S:
        if r['type'] == 9:
            for i in range(r['size'] // 8):
                o, inf = struct.unpack_from('<II', E.data, r['offset'] + 8 * i)
                rel[r['info']][o] = (syms[inf >> 8], inf & 255)
    raw = [E.data[s['offset']:s['offset'] + s['size']] if s['type'] != 8 else b'' for s in S]

    side = 'T' if '/target/' in path else 'O'

    def ref(sym, add, fs):
        r = ref1(sym, add, fs)
        i = sym['shndx']
        if r[0] in ('str', 'data', 'sym') and 0 < i < 0xff00 and not S[i]['name'].startswith('.text'):
            m = re.match(r'(?:\.LC|DAT)_([0-9a-f]+)', sym['name'])
            v = sym['value'] + add
            w = (raw[i], v, S[i]['name']) if side == 'O' else int(m.group(1), 16) + add if m else None
            if w is not None: WHERE.setdefault((side, r), w)
        return r

    def ref1(sym, add, fs):
        if not sym['shndx']:
            return ('sym', nm(sym['name']), add)
        i, v = sym['shndx'], sym['value'] + add
        if i >= 0xff00:
            return ('sym', nm(sym['name']), add)
        n = S[i]['name']
        if n.startswith('.text'):
            if i == fs['shndx'] and fs['value'] <= v < fs['value'] + fs['size'] and (v != fs['value'] or not sym['name']):
                return ('in', v - fs['value'])
            return ('sym', at.get((i, v), '?text'), 0)
        if sym['name'] and sym['name'][0] not in '.$' and not sym['name'].startswith('DAT_') and sym['bind']:
            return ('sym', nm(sym['name']), add)
        for lo, sz, x in objs[i]:
            if lo <= v < lo + sz and not x.startswith('DAT_'):
                return ('sym', clean(x), v - lo)
        if n.startswith('.rodata'):
            t = cstr(raw[i], v)
            if t is not None and (n.startswith('.rodata.str') or sym['name'].startswith('.LC_')):
                return ('str', t.decode('latin1'))
        return ('data', re.sub(r'^(\.\w+)\..*', r'\1', n), sym['name'] if sym['name'].startswith('DAT_') else '', bytes(raw[i][v:v + 8]))

    out = collections.OrderedDict()
    for fs in fsyms:
        i = fs['shndx']
        f = Func(nm(fs['name']), fs['size'])
        out[f.name] = f
        R = rel[i]
        for o in range(fs['value'], fs['value'] + fs['size'] // 4 * 4, 4):
            w, = struct.unpack_from('<I', raw[i], o)
            br = (w >> 25) & 7 == 5 and w >> 28 != 15
            if o in R:
                sym, t = R[o]
                if t in (PLT32, CALL, JUMP24):
                    if sym['name']:
                        n = nm(sym['name'])
                    else:
                        d = w & 0xffffff
                        d = (d - (1 << 24) if d >> 23 else d) * 4 + 8
                        n = at.get((sym['shndx'], sym['value'] + d), '?')
                    f.toks.append(('br', w >> 24, n)); f.calls.append(n)
                    continue
                if t in (MOVW, MOVT):
                    a = (w >> 4) & 0xf000 | w & 0xfff
                    a = a - 65536 if a & 0x8000 else a
                    r = ref(sym, a, fs)
                    f.toks.append(('ref', t, w & 0xfff0f000, r))
                else:
                    r = ref(sym, w - (1 << 32) if w >> 31 else w, fs)
                    f.toks.append(('ref', t, 0, r))
                if r[0] == 'str' and t != MOVT: f.strs.append(r[1])
                if r[0] == 'sym' and t != MOVT: f.calls.append(r[1])
                continue
            if br:
                d = w & 0xffffff
                d = (d - (1 << 24) if d >> 23 else d) * 4 + 8 + o
                # a bl to the own start is a recursive call; gen_target writes no relocation for it
                if not fs['value'] <= d < fs['value'] + fs['size'] or (d == fs['value'] and w >> 24 & 1):
                    n = at.get((i, d), '?')
                    f.toks.append(('br', w >> 24, n)); f.calls.append(n)
                    continue
            f.toks.append(w)
    return out


OPEN = re.compile(r"^(FUN_|DAT_|\?)|__vslot\d+$")


def compare(b, t):
    """b: ours, t: target."""
    B, T = b.toks, t.toks
    if len(T) == len(B) + 1 and T[-1] == 0:
        T = T[:-1]          # alignment behind a template instance
    if len(B) != len(T):
        return 'differs'
    res = 'ok'
    for x, y in zip(B, T):
        if x == y:
            continue
        if isinstance(x, int) or isinstance(y, int) or x[:2] != y[:2]:
            return 'differs'
        if x[0] == 'br':
            if not OPEN.search(y[2]):
                return 'differs'
            res = 'names'
            continue
        if x[2] != y[2]:
            return 'differs'
        p, q = x[3], y[3]
        if q[0] == 'data':
            if p[0] == 'str' or p[0] == 'in' or (p[0] == 'data' and p[1] == '.rodata' and p[3] != q[3]):
                return 'differs'
            continue        # unnamed data: only its kind of section is known
        if q[0] == 'str' and p[0] == 'data' and p[3].split(b'\0')[0] == q[1].encode('latin1')[:8]:
            continue
        if q[0] == 'str' and p[0] == 'sym':
            continue        # named char array on our side
        if q[0] == 'sym' and OPEN.search(q[1]) and p[0] == 'sym':
            res = 'names'
            continue
        return 'differs'
    return res


# ---- used by tv.py and ordfit.py -----------------------------------------------------
funcs = load


def norm(f):
    """tokens to compare by similarity; names that are still open on one side do not count"""
    o = lambda n: '?' if isinstance(n, str) and OPEN.search(n) else n
    return [x if isinstance(x, int) else tuple(o(y) if not isinstance(y, tuple) else tuple(map(o, y)) for y in x) for x in f.toks]


def same(a, b):
    return a == b
