#!/usr/bin/env python3
"""mocdata.py ORIGINAL OURS: compare the decoded moc tables of every class.

moc's string order depends on the compiler that built moc, so .rodata itself
cannot be equal. The original has no symbols for hidden classes: its tables
are found at the same offset as ours, or by class name."""
import re, struct, subprocess, sys

class Elf:
    def __init__(s, p):
        s.d = open(p, 'rb').read(); s.p = p; s.sec = {}
        out = subprocess.run(['readelf', '-SW', p], capture_output=True, text=True).stdout
        for m in re.finditer(r'\]\s+(\.\S+)\s+(\S+)\s+(\w+)\s+(\w+)\s+(\w+)', out):
            if m[2] != 'NOBITS':
                s.sec[m[1]] = tuple(int(x, 16) for x in m.groups()[2:])
    def off(s, a):
        for v, o, z in s.sec.values():
            if v and v <= a < v + z:
                return a - v + o
        raise ValueError(hex(a))
    def word(s, a): return struct.unpack_from('<I', s.d, s.off(a))[0]
    def cstr(s, a):
        o = s.off(a); return s.d[o:s.d.index(b'\0', o)].decode('latin1')

def decode(e, mo):
    st, da = e.word(mo + 4), e.word(mo + 8)
    w = lambda i: e.word(da + 4 * i)
    t = lambda i: e.cstr(st + i)
    r = [('head', w(0), t(w(1)), w(12) if w(0) >= 3 else 0)]
    def table(name, n, at, step, f):
        for k in range(n):
            r.append((name,) + f(at + k * step))
    meth = lambda i: (t(w(i)), t(w(i+1)), t(w(i+2)), t(w(i+3)), w(i+4))
    table('info', w(2), w(3), 2, lambda i: (t(w(i)), t(w(i+1))))
    table('method', w(4), w(5), 5, meth)
    table('property', w(6), w(7), 3, lambda i: (t(w(i)), t(w(i+1)), w(i+2)))
    table('enum', w(8), w(9), 4, lambda i: (t(w(i)), w(i+1)) + tuple(
        (t(w(w(i+3) + 2*k)), w(w(i+3) + 2*k + 1)) for k in range(w(i+2))))
    if w(0) >= 2:
        table('ctor', w(10), w(11), 5, meth)
    return r

def find(e, name, sec):
    # not at the same offset: search the section by class name
    v, o, z = e.sec[sec]
    for a in range(v, v + z - 15, 4):
        try:
            if decode(e, a)[0][2] == name: return a
        except (ValueError, struct.error, IndexError): pass

def main():
    a, b = Elf(sys.argv[1]), Elf(sys.argv[2])
    syms = lambda p, f: {l.split()[7]: int(l.split()[1], 16) for l in subprocess.run(
        ['readelf', f, p], capture_output=True, text=True).stdout.splitlines()
        if 'staticMetaObjectE' in l and l.split()[6] != 'UND'}
    ours, exp = syms(b.p, '-sW'), syms(a.p, '-sW')
    same = bad = skip = 0
    for n, v in sorted(ours.items()):
        y = None
        for sec in ('.data.rel.ro', '.rodata'):
            va, _, sz = b.sec.get(sec, (0, 0, 0))
            if va <= v < va + sz:
                y = decode(b, v)
                at = exp.get(n) or v - va + a.sec[sec][0]
                try: ok = decode(a, at)[0][2] == y[0][2]
                except (ValueError, struct.error, IndexError): ok = False
                if not ok: at = find(a, y[0][2], sec)
        if y is None:        # copied from a library
            skip += 1; continue
        x = decode(a, at) if at else []
        if x == y: same += 1
        else:
            bad += 1; print('differs:', n)
            for l in x:
                if l not in y: print('  -', l)
            for l in y:
                if l not in x: print('  +', l)
    print('moc tables: %d classes equal, %d different, %d imported' % (same, bad, skip))
main()
