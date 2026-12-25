#!/usr/bin/env python3
"""Checks of built targets. Usage: status.py [-v] TARGET...  (or . in a target directory)
Runs quickreport, mocdiff, newsizes, sizeofcheck, vtcheck and layoutcheck; with a linked
library cmplib and strdiff too (run make lib first). -v shows the output of every check."""
import json, os, re, subprocess, sys
H = os.path.dirname(os.path.abspath(__file__)); verbose = '-v' in sys.argv


def run(t, tool, *a):
    r = subprocess.run([sys.executable, os.path.join(H, tool + '.py')] + list(a), cwd=t, capture_output=True, text=True)
    out = r.stdout + (r.stderr if r.returncode else '')
    if verbose: print('--', tool, *a); print(out.rstrip())
    return out


def last(s): return ([l for l in s.split('\n') if l.strip()] or ['no output'])[-1]


for t in [a for a in sys.argv[1:] if a != '-v']:
    q = run(t, 'quickreport')
    rows = re.findall(r'^(\S+) +(\d+) bytes +([\d.]+)% +(\d+)/ *(\d+) funcs', q, re.M)
    units = json.load(open(t + '/data/units.json'))
    k = {'moc': [0, 0, 0], 'gen': [0, 0, 0], 'src': [0, 0, 0]}
    for u, b, p, n, m in rows:
        x = k.get(u[:3] if u[:4] in ('moc_', 'gen_') else 'src'); x[0] += 1; x[1] += int(n); x[2] += int(m)
    tot = {g: sum((u[:3] if u[:4] in ('moc_', 'gen_') else 'src') == g for u in units) for g in k}
    print('%-18s' % os.path.basename(os.path.abspath(t)), ' '.join('%s %d/%d units %d/%d funcs;' % (g, k[g][0], tot[g], k[g][1], k[g][2]) for g in k if tot[g]), last(q))
    os.makedirs(t + '/build', exist_ok=True)
    open(t + '/build/meta.txt', 'w').write(run(t, 'metatxt'))
    for tool, a in (('mocdiff', ['build/meta.txt']), ('newsizes', []), ('sizeofcheck', []), ('vtcheck', []), ("layoutcheck", [])):
        print('   %-12s %s' % (tool, last(run(t, tool, *a))))
    c = dict(re.findall(r'^(\w+)\s*:=\s*(\S+)', open(t + '/config.mk').read(), re.M))
    if os.path.exists(t + '/build/' + c['LIB']):
        v = subprocess.run(['make', '-s', '--no-print-directory', '-f', '../target.mk', 'checklib'], cwd=t, capture_output=True, text=True)
        L = [l for l in v.stdout.split('\n') if l.strip()]
        if verbose: print(v.stdout)
        else: print('\n'.join('   checklib     ' + l for l in L if re.search(r'DIFF|\(\d+\):|strings|RPATH|section', l) and '(0):' not in l) )
    else: print('   checklib     not linked')
