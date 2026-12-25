#!/usr/bin/env python3
"""Reorder the string table of moc output. moc registers the strings of a method in the
argument evaluation order of its own printf call: the x86-64 SDK moc goes right to left
(tag, type, parameters, signature), Nokia's moc went left to right.
Usage: mocorder.py moc_x.cpp   (rewrites the file)"""
import re, sys
COLS = {'signature, parameters, type, tag, flags': 4, 'key, value': 2, 'name, type, flags': 2,
        'name, flags, count, data': 1}
s = open(sys.argv[1]).read()


def size(t):
    return len(re.sub(r'\\.', '.', t)) + 1


def fix(m):
    x, rows, lits = m.group(1), m.group(2), m.group(3)
    raw = ''.join(re.findall(r'"((?:[^"\\]|\\.)*)"', lits))
    old = raw.split('\\0')
    at, off = {}, 0
    for t in old:
        at[off] = t
        off += size(t)
    new, pos = [], {}

    def reg(o):
        t = at[int(o)]
        if t not in pos:
            pos[t] = sum(size(u) for u in new)
            new.append(t)
        return pos[t]

    out, n = [], 0
    for l in rows.split('\n'):
        if '// classname' in l:
            l = re.sub(r'\d+', lambda k: '%*d' % (len(k.group()), reg(k.group())), l, count=1)
        elif re.match(r'\s*//', l):
            c = re.search(r'//\s*[\w ]+: (.*)$', l)
            n = 1 if 'enum data' in l else COLS.get(c.group(1).strip() if c else '', 0)
        elif n and l.strip() and '// eod' not in l:
            f = l.split(',')
            for i in range(n):
                f[i] = re.sub(r'\d+', lambda k: '%*d' % (len(k.group()), reg(k.group())), f[i], count=1)
            l = ','.join(f)
        out.append(l)
    assert set(new) >= set(old) - {''}, x
    body = '\n'.join('    "%s\\0"' % t for t in new)
    return ('static const uint qt_meta_data_%s[] = {%s};\n\nstatic const char qt_meta_stringdata_%s[] = {\n%s\n};'
            % (x, '\n'.join(out), x, body))


r, k = re.subn(r'static const uint qt_meta_data_(\w+)\[\] = \{(.*?)\};\s*static const char qt_meta_stringdata_\w+\[\] = \{\n(.*?)\n\};',
               fix, s, flags=re.S)
assert k, 'no moc data in ' + sys.argv[1]
open(sys.argv[1], 'w').write(r)
