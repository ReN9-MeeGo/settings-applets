#!/usr/bin/env python3
"""Function order in our objects against the original, all units: quickreport pairs by name and does not
see it. The order of the clones of a destructor and of __tcf_N depends on gcc's hash of declaration
numbers, so an include more or less changes it. With -t UNIT: try includes until the order is right.
Usage: symorder.py [unit...] | symorder.py -t UNIT [Header...]"""
import itertools, os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import project, objfuncs
NM = project.TC + 'nm' if hasattr(project, 'TC') else [x for x in project.cxx().split() if x.endswith('g++')][0][:-3] + 'nm'
def order(o):
    L = []
    for l in subprocess.run([NM, '-n', '--defined-only', '-S', o], capture_output=True, text=True).stdout.split('\n'):
        q = l.split()
        if len(q) == 4 and q[2] in 'tT': L.append((int(q[0], 16), q[3], int(q[1], 16)))
    return [(n, s) for a, n, s in sorted(L)]
def strong(L, S): return [(n if n[:6] != '_GLOBA' else '_G', s) for n, s in L if (n, s) in S or n[:6] in ('__tcf_', '_GLOBA')]
def diff(u, o):
    T, O = order('build/target/%s.o' % u), order(o); C = set(T) & set(O)
    f = lambda L: [(re.sub(r'(__tcf_)\d+', r'\1', n), s) for n, s in L if (n, s) in C or n.startswith('__tcf_')]
    return f(T), f(O)
if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] != ['-t']:
        bad = 0
        for u in a or [u for u in project.units() if os.path.exists('build/base/%s.o' % u)] if hasattr(project, 'units') else a or [f[:-2] for f in sorted(os.listdir('build/base')) if f.endswith('.o')]:
            t, o = diff(u, 'build/base/%s.o' % u)
            if t != o:
                bad += 1; k = next((i for i, (x, y) in enumerate(zip(t, o)) if x != y), min(len(t), len(o)))
                print('%-24s order differs at %d: %s, ours %s' % (u, k, t[k:k + 3], o[k:k + 3]))
        print('%d units with another order' % bad)
    else:
        u = a[1]; sf = project.source(u, '.cpp'); s = open(sf).read(); d = os.path.dirname(sf)
        H = a[2:] or ['QString', 'QObject', 'QDebug', 'QList', 'QStringList', 'QVariant', 'QGraphicsWidget', 'QGraphicsItem', 'QTimer', 'QEvent', 'QPainter', 'MApplication', 'MLabel', 'MLayout', 'MButton', 'MWidget', 'MLocale', 'MDebug', 'MTheme', 'MSceneManager', 'MApplicationWindow', 'MImageWidget', 'MGConfItem', 'MBanner', 'MLinearLayoutPolicy']
        inc = re.findall(r'^#include.*\n', s, re.M); i = s.index(inc[0]); rest = s
        for l in inc: rest = rest.replace(l, '', 1)
        def tryit(L):
            f = '%s/_so_%s.cpp' % (d, u); open(f, 'w').write(rest[:i] + ''.join(L) + rest[i:]); o = os.path.abspath("build/_so_%s.o" % u)
            r = subprocess.run('cd %s && %s -o %s %s' % (d, project.cxx().replace(' -g ', ' '), o, os.path.basename(f)), shell=True, capture_output=True, text=True)
            if r.returncode: return None
            t, o = diff(u, o); return t == o
        V = [('as is', inc)] + [('order ' + ' '.join(re.findall(r'[<"](.*?)[>"]', ''.join(p))), list(p)) for p in itertools.islice(itertools.permutations(inc), 1, 24)]
        V += [('+' + h + ' at the end', inc + ['#include <%s>\n' % h]) for h in H] + [('+' + h + ' in front', ['#include <%s>\n' % h] + inc) for h in H]
        for n, L in V:
            r = tryit(L)
            if r is not False: print('OK  ' if r else 'fail', n, flush=True)
