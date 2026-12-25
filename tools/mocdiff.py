#!/usr/bin/env python3
"""Compare method signatures, parameter names and tags of build/moc/*.cpp with the target's
moc tables, as text. Usage: mocdiff.py METADUMP_OUTPUT [build/moc]"""
import ast, glob, re, sys

target = {}
cls = None
for l in open(sys.argv[1]):
    m = re.match(r'class (\S+) :', l)
    if m:
        cls = target.setdefault(m.group(1), [])
        continue
    m = re.match(r'  (public|protected|private)\s+(signal|slot|method)\s+(.*?)\s*\[(.*)\]', l)
    if m and cls is not None:
        p = re.search(r'params "(.*?)"', m.group(4))
        t = re.search(r'tag "(.*?)"', m.group(4))
        ty, sig = re.match(r'(?:(.*?) )?(\S+\(.*\))$', m.group(3)).groups()
        cls.append((m.group(1), m.group(2), '' if ty in (None, 'void') else ty, sig,
                    p.group(1) if p else '', t.group(1) if t else ''))

ours = {}
D = sys.argv[2] if len(sys.argv) > 2 else 'build/moc'
for f in glob.glob(D + '/*.cpp') + glob.glob(D + '/*.moc'):
    s = open(f).read()
    for m in re.finditer(r'qt_meta_data_(\w+)\[\] = \{(.*?)\n\};\s*static const char \w+\[\] = \{\n(.*?)\n\};', s, re.S):
        d = b''.join(ast.literal_eval('b' + x) for x in re.findall(r'"(?:[^"\\]|\\.)*"', m.group(3))) + b'\0'
        st = lambda o: d[o:d.index(b'\0', o)].decode()
        v = [int(x, 0) for x in re.findall(r'0x[0-9a-f]+|\d+', re.sub(r'//.*', '', m.group(2)))]
        rows = ours.setdefault(m.group(1).replace('__', '::'), [])
        for i in range(v[4]):
            sig, par, ty, tag, fl = v[v[5] + 5 * i:v[5] + 5 * i + 5]
            rows.append((('private', 'protected', 'public')[fl & 3],
                         {0: 'method', 4: 'signal', 8: 'slot'}.get(fl & 12, '?'),
                         st(ty), st(sig), st(par), st(tag)))

bad = 0
for c in sorted(set(target) | set(ours)):
    if c not in target or c not in ours:
        print('%s: only in %s' % (c, 'the original' if c in target else 'ours'))
        bad += 1
    elif target[c] != ours[c]:
        bad += 1
        print(c)
        for r in target[c]:
            if r not in ours[c]: print('  -', *r, sep=' | ')
        for r in ours[c]:
            if r not in target[c]: print('  +', *r, sep=' | ')
        if sorted(target[c]) == sorted(ours[c]): print('  order differs')
print('%d classes, %d methods in the original, %d classes differ' % (len(target), sum(map(len, target.values())), bad))
