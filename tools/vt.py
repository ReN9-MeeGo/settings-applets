#!/usr/bin/env python3
"""Name of a virtual slot of a library class. usage: vt.py CLASS[@BASE] HEXOFF... (offset from vptr;
@BASE: use the secondary vtable number, e.g. MWidget@1). Without offsets: all slots."""
import glob, json, os, re, struct, subprocess, sys
from bisect import bisect_right
H = os.path.dirname(os.path.abspath(__file__)); R = os.getcwd()
CACHE = R + '/build/vtcache.json'
def load(path):
    d = open(path, 'rb').read()
    if d[:4] != b'\x7fELF' or d[4] != 1: return {}
    so, = struct.unpack_from('<I', d, 32); n, x = struct.unpack_from('<HH', d, 48)
    S = [struct.unpack_from('<10I', d, so + 40 * i) for i in range(n)]
    def nm(i): e = d.index(b'\0', S[x][4] + S[i][0]); return d[S[x][4] + S[i][0]:e].decode()
    N = {nm(i): S[i] for i in range(n)}
    ds, st = N['.dynsym'], N['.dynstr']
    syms = []
    for k in range(ds[5] // 16):
        a, v, sz, info, oth, shn = struct.unpack_from('<IIIBBH', d, ds[4] + 16 * k)
        e = d.index(b'\0', st[4] + a); syms.append((d[st[4] + a:e].decode(), v, sz, shn))
    rel = {}
    for sec in ('.rel.dyn', '.rel.plt'):
        if sec in N:
            s = N[sec]
            for k in range(s[5] // 8):
                o, i = struct.unpack_from('<II', d, s[4] + 8 * k); rel[o] = i
    byaddr = {}
    for a, v, sz, shn in syms:
        if shn and a.startswith('_Z') and (v not in byaddr or 'C2' in byaddr[v] or 'D2' in byaddr[v]): byaddr[v] = a
    def rd(a):
        for s in S:
            if s[1] != 8 and s[3] and s[3] <= a < s[3] + s[5]: return struct.unpack_from('<I', d, s[4] + a - s[3])[0]
        return 0
    out = {}
    for a, v, sz, shn in syms:
        if a.startswith('_ZTV') and shn and sz:
            L = []
            for o in range(v, v + sz, 4):
                i = rel.get(o)
                if i is not None and i >> 8: L.append(syms[i >> 8][0])
                else:
                    w = rd(o); L.append(byaddr.get(w, w))
            out[a] = L
    return out
if not os.path.exists(CACHE):
    V = {}
    for p in glob.glob(R + '/build/linklibs/*.so*') + glob.glob(os.path.expanduser('~/QtSDK/Madde/sysroots/harmattan_sysroot_10.2011.34-1_slim/usr/lib/libQt*.so.4')):
        try: r = load(p)
        except Exception as e: continue
        for k, v in r.items(): V.setdefault(k, v)
    json.dump(V, open(CACHE, 'w'))
V = json.load(open(CACHE))
c = sys.argv[1]; b = 0
if '@' in c: c, b = c.split('@'); b = int(b)
key = '_ZTV' + ''.join('%d%s' % (len(p), p) for p in c.split('::'))
if '::' in c: key = '_ZTVN' + key[4:] + 'E'
L = V[key]
# split into groups: [offset-to-top, typeinfo, slots...]
starts = [i + 2 for i in range(len(L) - 1) if isinstance(L[i + 1], str) and L[i + 1].startswith('_ZTI') or (isinstance(L[i], int) and (L[i] == 0 and i == 0 or L[i] > 0xffff0000))]
starts = sorted(set(starts)); s = starts[b]; e = (starts + [len(L) + 2])[b + 1] - 2
G = L[s:e]
dm = subprocess.run(['c++filt'], input='\n'.join(map(str, G)), capture_output=True, text=True).stdout.split('\n')
want = [int(a, 16) // 4 for a in sys.argv[2:]] or range(len(G))
for i in want: print('%s+%x %s' % (sys.argv[1], i * 4, dm[i] if i < len(G) else '?'))
