#!/usr/bin/env python3
"""Self-test of relcmp.py: flip one bit in our linked library at a time and see whether it notices.
Usage: libmutate.py ORIG OURS [N]   (works on build/mut.so, which stays there)"""
import os, random, struct, subprocess, sys
H = os.path.dirname(os.path.abspath(__file__)); O, U = sys.argv[1:3]; N = int((sys.argv + ['30'])[3] if len(sys.argv) > 3 else 30)
T = 'build/mut.so'; d = open(U, 'rb').read(); random.seed(5)
rd = lambda *a: subprocess.run(['readelf', '-W', *a, U], capture_output=True, text=True).stdout.splitlines()
F = [(int(q[1], 16), int(q[2], 0), q[7]) for q in (l.split() for l in rd('-s')) if len(q) > 7 and q[3] == 'FUNC' and q[6].isdigit() and int(q[2], 0) >= 16 and q[7].startswith('_Z')]
s = next(l.split(']')[1].split() for l in rd('-S') if ' .text ' in l); off = int(s[3], 16) - int(s[2], 16)
def run(x):
    open(T, 'wb').write(x)
    return subprocess.run([sys.executable, H + '/relcmp.py', O, T], capture_output=True, text=True).stdout
base = run(d); miss = []
for v, z, n in random.choices(F, k=N):
    w, b = random.randrange(z // 4), random.randrange(32); x = bytearray(d); p = v + off + 4 * w
    old, = struct.unpack_from('<I', x, p); struct.pack_into('<I', x, p, old ^ 1 << b)
    if run(bytes(x)) == base: miss.append((n, hex(4 * w), '%08x' % old, b))
print('caught %d of %d' % (N - len(miss), N))
for m in miss: print('  missed', *m)
