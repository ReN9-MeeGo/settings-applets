#!/usr/bin/env python3
"""Compare the vtables in build/base/*.o slot by slot with the target's (data/classinfo.json
through the names in data/funcinfo.json). Reports slots whose function differs; --apply gives the
target functions still called X__vslotN our names (data/manual_names.json, then make rescan)."""
import glob, json, os, re, subprocess, sys
H = os.path.dirname(os.path.abspath(__file__)); R = os.getcwd()
TC = os.path.expanduser('~/QtSDK/Madde/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-')
CI = json.load(open('data/classinfo.json')); FI = json.load(open('data/funcinfo.json'))
BY = {'_ZTV' + (c['mangled'] if c['mangled'].startswith('N') else c['mangled']): c for c in CI.values() if c.get('slots')}
ok = bad = 0; seen = set(); new = {}
ADDR = {f['name']: a for a, f in FI.items()}
dem = lambda s: subprocess.run(['c++filt', s], capture_output=True, text=True).stdout.strip()
for o in sorted(glob.glob(R + '/build/base/*.o')):
    t = subprocess.run([TC + 'readelf', '-SrsW', o], capture_output=True, text=True).stdout
    secs = {m.group(1): m.group(2) for m in re.finditer(r'^\s*\[\s*(\d+)\] (\S+)', t, re.M)}
    vt = [(m.group(4), secs.get(m.group(3)), int(m.group(1), 16), int(m.group(2)))
          for m in re.finditer(r'^\s*\d+: ([0-9a-f]+)\s+(\d+) OBJECT\s+\w+\s+\w+\s+(\d+) (_ZTV\S+)', t, re.M)]
    rel = {}
    for m in re.finditer(r"Relocation section '\.rel(\S+)'.*?\n.*?\n((?:[0-9a-f]{8} .*\n)*)", t):
        rel[m.group(1)] = {int(x.split()[0], 16): x.split()[4] for x in m.group(2).split('\n') if len(x.split()) > 4}
    for name, sec, off, size in vt:
        if name not in BY or name in seen: continue
        seen.add(name)
        r = rel.get(sec, {})
        mine = [r[k] for k in sorted(r) if off <= k < off + size and not r[k].startswith('_ZTI')]
        tgt = [s for _, l in BY[name]['slots'] for s in l]
        for i, (a, b) in enumerate(zip(tgt, mine)):
            a = a or ''
            m = re.fullmatch(r'(?:FUN_)?([0-9a-f]{8})', a)
            if m: a = FI.get(m.group(1), {}).get('name', a)
            if a == b or a.startswith('_ZTh') and b.startswith('_ZTh'):
                ok += 1
            elif '--apply' in sys.argv and '__vslot' in a and a in ADDR and b.startswith('_Z'):
                new[ADDR[a]] = b
            elif not a and b == '__cxa_pure_virtual':
                ok += 1
            else:
                bad += 1; print('%-32s slot %3d target %s | ours %s' % (name[4:], i, dem(a), dem(b)))
        if len(tgt) != len(mine):
            bad += 1; print('%-32s %d slots, ours %d' % (name[4:], len(tgt), len(mine)))
print('%d vtables, %d slots equal, %d differ' % (len(seen), ok, bad))
if new:
    p = 'data/manual_names.json'; M = json.load(open(p)); M.update(new)
    json.dump(M, open(p, 'w'), indent=1, sort_keys=True)
    print('named', len(new))
