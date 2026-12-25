#!/usr/bin/env python3
"""The original's moc method tables in the format tools/mocdiff.py reads: metatxt.py > build/meta-methods.txt"""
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
