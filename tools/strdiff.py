#!/usr/bin/env python3
"""Strings of .rodata in the original and in our library that differ, e.g. connect() line
numbers, which quickreport.py ignores. Usage: strdiff.py ORIG OURS"""
import re, struct, sys


def strs(path):
    d = open(path, 'rb').read()
    off, = struct.unpack_from('<I', d, 32)
    n, x = struct.unpack_from('<HH', d, 48)
    s = [struct.unpack_from('<10I', d, off + 40 * i) for i in range(n)]
    out = set()
    for h in s:
        e = d.index(b'\0', s[x][4] + h[0])
        if d[s[x][4] + h[0]:e] == b'.rodata':
            b = d[h[4]:h[4] + h[5]]
            # the sysroot path of the Qt headers is ours only
            b = re.sub(rb'/[^\0]*?(/usr/include/)', rb'\1', b)
            out |= {t for t in re.findall(rb'[\x20-\x7e\x80-\xff]{4,}', b)}
    return out


a, b = strs(sys.argv[1]), strs(sys.argv[2])
for t, q in (('-', a - b), ('+', b - a)):
    for v in sorted(q):
        print(t, v)
print('%d strings in the original, %d missing in ours, %d extra' % (len(a), len(a - b), len(b - a)))
