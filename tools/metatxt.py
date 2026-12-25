#!/usr/bin/env python3
"""The original's moc method tables in the format tools/mocdiff.py reads: metatxt.py > build/meta-methods.txt
-p: properties and enums too"""
import json, os, struct, sys
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, H)
from gen_target import Elf
from project import BINARY
e = Elf(BINARY); CI = json.load(open('data/classinfo.json'))
W = lambda a: struct.unpack('<I', e.read(a, 4))[0]
S = lambda a: e.read(a, 600).split(b'\0')[0].decode()
for c, d in CI.items():
    m = d.get('moc')
    if not m: continue
    s, t = int(m['stringdata'], 16), int(m['data'], 16); n, p = W(t + 16), W(t + 20)
    print('class %s :' % S(s + W(t + 4)))
    for i in range(n):
        sig, par, ty, tag, fl = (W(t + 4 * (p + 5 * i + k)) for k in range(5))
        print('  %-9s %s %s %s  [params "%s"%s]' % (('private', 'protected', 'public')[fl & 3], {0: 'method', 4: 'signal', 8: 'slot'}[fl & 12],
              S(s + ty) or 'void', S(s + sig), S(s + par), ' tag "%s"' % S(s + tag) if S(s + tag) else ''))
    if '-p' in sys.argv:
        for k in range(W(t + 24)):
            q = [W(t + 4 * (W(t + 28) + 3 * k + j)) for j in range(3)]; nt = ''
            if q[2] & 0x400000: nt = ' ' + S(s + W(t + 4 * (p + 5 * W(t + 4 * (W(t + 28) + 3 * W(t + 24) + k))))).split('(')[0]    # notify signal
            print('  property %s %s %x%s' % (S(s + q[1]), S(s + q[0]), q[2], nt))
        for k in range(W(t + 32)):
            q = [W(t + 4 * (W(t + 36) + 4 * k + j)) for j in range(4)]
            print('  enum %s { %s }' % (S(s + q[0]), ', '.join('%s = %d' % (S(s + W(t + 4 * (q[3] + 2 * j))), W(t + 4 * (q[3] + 2 * j + 1))) for j in range(q[2]))))
