#!/usr/bin/env python3
"""Permute the functions of a finished source until our object has the function order of the original
(see symorder.py). Usage: permorder.py UNIT [SECONDS]   writes build/perm_UNIT.cpp when it finds one.
The best order so far is kept in build/best_UNIT.cpp, a start for the next run. Comments directly above
a function stay with it. Copy the result over the source by hand and look at it."""
import difflib, os, random, re, subprocess, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import project, symorder
u = sys.argv[1]; end = time.time() + float((sys.argv + ['80'])[2]); sf = project.source(u); s = open(sf).read(); d = os.path.dirname(sf)
E = r'|Q_EXPORT[^\n]*\n' if not re.search(r'^Q_EXPORT(?=(.*\n)*namespace )', s, re.M) else ''    # not moved into or out of a namespace
B = re.findall(r'(?:^//[^\n]*\n)*^(?:(?!class |struct |enum |namespace )[A-Za-z][^\n;]*\n(?:    .*\n)*\{\n(?:.*\n)*?\}\n' + E + ')', s, re.M); head = s[:s.index(B[0])]; tail = s[s.rindex(B[-1]) + len(B[-1]):]
print(len(B), 'functions'); random.seed(); cur, best, n = B, -1, 0; c = project.cxx().replace(' -g ', ' ')
while time.time() < end and best != 1:
    L = list(cur)
    if n: x = L.pop(random.randrange(len(L))); L.insert(random.randrange(len(L) + 1), x)
    f, o = '%s/_so_%s.cpp' % (d, u), os.path.abspath("build/_so_%s.o" % u); open(f, 'w').write(head + '\n'.join(L) + tail); n += 1
    if subprocess.run('cd %s && %s -o %s %s' % (d, c, o, os.path.basename(f)), shell=True, capture_output=True).returncode: continue
    k = difflib.SequenceMatcher(None, *symorder.diff(u, o), autojunk=False).ratio()
    if k > best: print('%d tries: %.3f' % (n, k), flush=True)
    if k > best: open('build/best_%s.cpp' % u, 'w').write(head + '\n'.join(L) + tail)
    if k >= best: cur, best = L, k
if best == 1: open('build/perm_%s.cpp' % u, 'w').write(head + '\n'.join(cur) + tail); print('found, build/perm_%s.cpp' % u)
