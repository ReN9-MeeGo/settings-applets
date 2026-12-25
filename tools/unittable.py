#!/usr/bin/env python3
"""Refresh the unit table in notes/target.md (between the UNITS markers) from units.json,
funcinfo.json and a quickreport run. Usage: unittable.py [-n]   (-n: print only)"""
import glob, json, os, re, subprocess, sys
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, H)
import project
U, F = json.load(open('data/units.json')), json.load(open('data/funcinfo.json'))
rep = subprocess.run([sys.executable, H + '/quickreport.py'], capture_output=True, text=True).stdout
pct = {m[0]: m[1:] for m in re.findall(r'^(\S+)\s+\d+ bytes\s+([\d.]+)%\s+(\d+)/', rep, re.M)}
addr = sorted(int(a, 16) for a in F); me = os.path.basename(os.getcwd()); also = {}
for o in glob.glob('../*/data/units.json'):
    t = o.split('/')[1]
    if t != me and project.V.get('SHARED') and 'SHARED' in open('../%s/config.mk' % t).read():
        for u in json.load(open(o)): also.setdefault(u, []).append(t)
out = ['| unit | start | bytes | functions | unnamed | equal | state |', '|---|---|---|---|---|---|---|']
tot = left = ltot = 0
for n, r in U.items():
    if n[:4] in ('moc_', 'gen_'): continue
    b = r['end'] - r['start']; f = [a for a in addr if r['start'] <= a < r['end']]; p = pct.get(n); tot += b
    src = project.source(n)
    st = 'source written' if src and p and p[0] == '100.0' else 'source, not all equal' if p and float(p[0]) > 50 else 'skeleton' if src else 'draft header' if project.source(n, '.h') else 'no draft'
    if 'source' not in st: left += b; ltot += 1
    if n in also: st += '; same code in ' + ', '.join(sorted(also[n]))
    out.append('| %s | %x | %d | %d | %s | %s | %s |' % (n, r['start'], b, len(f), sum(F['%08x' % a]['name'].startswith('FUN_') for a in f) or '', p[1] if p else '', st))
g = [n for n in U if n[:4] in ('moc_', 'gen_')]
out += ['', '%d units with %d bytes; left: %d units with %d bytes. Generated units: %d, all functions equal in %d.' % (len(U) - len(g), tot, ltot, left, len(g), sum(pct.get(n, ('0',))[0] == '100.0' for n in g))]
s = '\n'.join(out)
if '-n' in sys.argv: print(s); sys.exit()
p = 'notes/target.md'; o = open(p).read()
open(p, 'w').write(re.sub(r'(<!-- UNITS -->\n).*?(<!-- /UNITS -->)', lambda m: m.group(1) + s + '\n' + m.group(2), o, flags=re.S)); print(p, out[-1])
