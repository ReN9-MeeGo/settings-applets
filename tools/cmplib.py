#!/usr/bin/env python3
"""Compare the linked library with the original: NEEDED, SONAME, defined
dynamic exports, and whether our undefined symbols resolve in the original's NEEDED.
Usage: cmplib.py <orig.so> <ours.so> <lib dir>..."""
import os, re, subprocess, sys

orig, ours, dirs = sys.argv[1], sys.argv[2], sys.argv[3:]
NM = os.environ.get('NM', 'nm')

def dyn(so):
    out = subprocess.run(['readelf', '-d', so], capture_output=True, text=True).stdout
    return (re.findall(r'\(NEEDED\).*\[(.*)\]', out), re.findall(r'\(SONAME\).*\[(.*)\]', out))

def syms(so, defined):
    args = [NM, '-D', '--defined-only' if defined else '--undefined-only', so]
    out = subprocess.run(args, capture_output=True, text=True).stdout
    r = set()
    for l in out.splitlines():
        p = l.split()
        if defined and len(p) >= 3:
            r.add((p[1], p[2].split('@')[0]))
        elif not defined and p:
            r.add(p[-1].split('@')[0])
    return r

no, so_ = dyn(orig); nn, sn = dyn(ours)
print('SONAME', so_, sn, 'same' if so_ == sn else 'DIFF')
rp = lambda so: re.findall(r'\((?:RPATH|RUNPATH|SYMBOLIC|TEXTREL|FLAGS)\).*', subprocess.run(['readelf', '-d', so], capture_output=True, text=True).stdout)
print('RPATH and flags', 'same' if rp(orig) == rp(ours) else 'DIFF %s %s' % (rp(orig), rp(ours)))
print('NEEDED same' if no == nn else 'NEEDED DIFF\n orig %s\n ours %s' % (no, nn))
do = syms(orig, True); dn = syms(ours, True)
on, nn_ = set(n for _, n in do), set(n for _, n in dn)
print('exports: orig %d ours %d' % (len(on), len(nn_)))
dem = lambda xs: subprocess.run(['c++filt'], input='\n'.join(xs), capture_output=True, text=True).stdout.splitlines()
miss = sorted(on - nn_); extra = sorted(nn_ - on)
print('missing exports (%d):' % len(miss)); [print('  -', x) for x in dem(miss)]
print('extra exports (%d):' % len(extra)); [print('  +', x) for x in dem(extra)]
tdiff = sorted(n for t, n in do if n in nn_ and (t, n) not in dn)
print('type differs (%d):' % len(tdiff)); [print('  ~', x) for x in dem(tdiff)]
# undefined of ours vs symbols defined by the original's NEEDED libs
prov = set()
for lib in no:
    p = next((os.path.join(d, lib) for d in dirs if os.path.exists(os.path.join(d, lib))), None)
    if p is None:
        print('lib not found', lib); continue
    prov |= set(n for _, n in syms(p, True))
SKIP = {'__gmon_start__', '_Jv_RegisterClasses', '_ITM_registerTMCloneTable', '_ITM_deregisterTMCloneTable'}
und = syms(ours, False) - SKIP
uo = syms(orig, False) - SKIP
unres = sorted(u for u in und if u not in prov and u not in uo)
print('undefined: ours %d, not in the original and not in its NEEDED (%d):' % (len(und), len(unres)))
[print('  ?', x) for x in dem(unres)]
print('undefined in ours only: %d, in orig only: %d' % (len(und - uo), len(uo - und)))
# byte comparison of the sections; prelinked originals differ in the addresses
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen_target import Elf
A, B = Elf(orig), Elf(ours)
for n in ('.text', '.rodata', '.data.rel.ro', '.data', '.bss', '.got'):
    if n in A.by_name and n in B.by_name:
        x, y = A.by_name[n]['size'], B.by_name[n]['size']
        same = n != '.bss' and A.sec_bytes(n) == B.sec_bytes(n)
        print('section %-13s %7d %7d  %s' % (n, x, y, 'identical' if same else 'same size' if x == y else 'DIFFERENT SIZE'))
