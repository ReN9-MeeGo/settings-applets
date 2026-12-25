#!/usr/bin/env python3
"""Refresh the unit table in notes/target.md (between the UNITS markers) from units.json,
funcinfo.json, packages.json and a quickreport run. Usage: unittable.py [-n]   (-n: print only)"""
import json, os, re, subprocess, sys
H = os.path.dirname(os.path.abspath(__file__)); R = os.getcwd()
os.chdir(R)
U, F, P = (json.load(open('data/%s.json' % n)) for n in ('units', 'funcinfo', 'packages'))
rep = subprocess.run([sys.executable, os.path.dirname(os.path.abspath(__file__)) + '/quickreport.py'], capture_output=True, text=True).stdout
pct = dict(re.findall(r'^(\S+)\s+\d+ bytes\s+([\d.]+)%', rep, re.M))
addr = sorted(int(a, 16) for a in F)
fs = lambda r: [a for a in addr if r['start'] <= a < r['end']]
out = ['| unit | start | bytes | funcs | unnamed | package | header | matched | open ancestor or analogue |', '|---|---|---|---|---|---|---|---|---|']
size, left = {}, {}
for n, r in U.items():
    if n.startswith(('moc_', 'gen_')): continue
    pk, anc = P[n]
    f, b = fs(r), r['end'] - r['start']
    size[pk] = size.get(pk, 0) + b
    if pct.get(n) != '100.0': left[pk] = left.get(pk, 0) + b
    out.append('| %s | %x | %d | %d | %d | %s | %s | %s | %s |' % (n, r['start'], b, len(f),
        sum(F['%08x' % a]['name'].startswith('FUN_') for a in f), pk, n + '.h' if os.path.exists('src/%s.h' % n) else '-',
        pct[n] + '%' if n in pct else 'no source', anc or 'none known'))
for k, t in (('gen_', 'mgen model and style data'), ('moc_', 'moc')):
    G = {n: r for n, r in U.items() if n.startswith(k)}
    out.append('| %s* (%d units) | %x | %d | %d | %d | done | the class headers | %s | - |' % (k, len(G), min(r['start'] for r in G.values()),
        sum(r['end'] - r['start'] for r in G.values()), sum(len(fs(r)) for r in G.values()),
        sum(F['%08x' % a]['name'].startswith('FUN_') for r in G.values() for a in fs(r)),
        '100%' if all(pct.get(n) == '100.0' for n in G) else '%d of %d units at 100%%' % (sum(pct.get(n) == '100.0' for n in G), len(G))))
out += ['', 'Bytes per package: ' + ', '.join('%s %d' % x for x in sorted(size.items())) + '.', rep.strip().split('\n')[-1]]
t = '\n'.join(out)
if '-n' in sys.argv: sys.exit(print(t))
s = open('notes/target.md').read()
a, b = '<!-- UNITS -->\n', '\n<!-- /UNITS -->'
s = s[:s.index(a) + len(a)] + t + s[s.index(b):]
open('notes/target.md', 'w').write(s)
print('\n'.join(out[-3:]))
