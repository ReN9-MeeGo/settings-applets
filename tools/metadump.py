#!/usr/bin/env python3
"""moc methods, bases and vtable slots of every class: metadump.py [ClassName...]"""
import json, os, struct, sys
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, H)
from gen_target import Elf
from project import BINARY
e = Elf(BINARY); CI = json.load(open("data/classinfo.json"))
W = lambda a: struct.unpack('<I', e.read(a, 4))[0]
S = lambda a: e.read(a, 600).split(b'\0')[0].decode()
for c, d in CI.items():
    if sys.argv[1:] and c not in sys.argv[1:]: continue
    print('=== %s : %s' % (c, ', '.join('%s+%d' % tuple(b) for b in d.get('bases', []))))
    m = d.get('moc')
    if m:
        s, t = int(m['stringdata'], 16), int(m['data'], 16); h = [W(t + 4 * k) for k in range(14)]
        for k in range(h[2]): print('  info', S(s + W(t + 4 * (h[3] + 2 * k))), '=', S(s + W(t + 4 * (h[3] + 2 * k + 1))))
        for k in range(h[4]):
            q = [W(t + 4 * (h[5] + 5 * k + j)) for j in range(5)]
            print('  %2d %s %s %s %s(%s)' % (k, ('private', 'protected', 'public')[q[4] & 3], ('method', 'signal', 'slot', 'ctor')[q[4] >> 2 & 3] + (' flags%x' % (q[4] >> 4) if q[4] >> 4 else ''), S(s + q[2]) or 'void', S(s + q[0]), S(s + q[1])))
        for k in range(h[6]):
            q = [W(t + 4 * (h[7] + 3 * k + j)) for j in range(3)]; print('  property', S(s + q[1]), S(s + q[0]), hex(q[2]))
        for k in range(h[8]):
            q = [W(t + 4 * (h[9] + 4 * k + j)) for j in range(4)]; print('  enum', S(s + q[0]), hex(q[1]), [(S(s + W(t + 4 * (q[3] + 2 * j))), W(t + 4 * (q[3] + 2 * j + 1))) for j in range(q[2])])
    for o, n in d.get('slots', []):
        if o == 0: print('  slots:', ' '.join('%d:%s' % (k, x) for k, x in enumerate(n) if x and ('vslot' in x or d['mangled'] in x) and 'metaObject' not in x and 'qt_meta' not in x))
