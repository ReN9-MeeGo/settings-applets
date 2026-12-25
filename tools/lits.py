#!/usr/bin/env python3
"""Print the GOTOFF string literals a function references, as C string literals.
Usage: lits.py <func-addr-hex>..."""
import json, os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from gen_target import Elf
from project import BINARY
elf = Elf(BINARY)
fi = json.load(open('data/funcinfo.json'))
got = elf.by_name['.got']['addr']
ro = elf.by_name['.rodata']
for arg in sys.argv[1:]:
    a = int(arg, 16)
    f = fi['%08x' % a]
    print('%s %s' % (arg, f.get('demangled', f['name'])))
    for w in range(a, a + f['size'], 4):
        v = struct.unpack('<I', elf.read(w, 4))[0]
        t = (got + v) & 0xffffffff
        if ro['addr'] <= t < ro['addr'] + ro['size']:
            b = elf.read(t, 4096).split(b'\0')[0]
            if b and all(32 <= c < 127 or c in (9, 10) for c in b):
                s = b.decode().replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n"\n        "')
                print('  %x: "%s"' % (t, s))
