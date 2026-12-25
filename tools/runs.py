"""Runs of functions of one class and binding, to place the unit starts in data/unitfix.json by hand.
Usage: runs.py [start-hex [end-hex]]. The weak functions (W) of an object come after its strong ones, so a
unit starts at a strong function after a weak one (>>), or at a new class without weak functions before it."""
import json, re, sys
sys.path.insert(0, sys.path[0])
import project
from gen_target import Elf
F = json.load(open('data/funcinfo.json')); A = sorted(F, key=lambda a: int(a, 16))
bind = {}
for s in Elf(project.BINARY).dynsyms():
    if s['type'] == 2 and s['shndx']: bind[s['value']] = 'W' if s['bind'] == 2 else 'G'
lo = int(sys.argv[1], 16) if len(sys.argv) > 1 else project.UNITS_START
hi = int(sys.argv[2], 16) if len(sys.argv) > 2 else project.UNITS_END
run = None; last = 'W'
def flush():
    global last
    if not run: return
    k = run[5]
    print('%s %x %6d %3d %s %s' % ('>>' if k == 'G' and last == 'W' else '  ', run[0], run[3], run[2], k, run[1] + run[4]))
    if k != '?': last = k
for a in A:
    f = F[a]; x = int(a, 16)
    if not lo <= x < hi: continue
    d = f.get('demangled', f['name']); s = re.sub(r'^non-virtual thunk to ', '', d)
    b = re.sub(r'\(.*', '', s); c = b.rsplit('::', 1)[0] if '::' in b else '(' + b[:40] + ')'
    if '<' in b: c = '<' + re.sub(r'<.*', '', b)[:30] + '>'
    k = bind.get(x, '?')
    if f.get('static_init'): c = '** INIT'; k = 'G'
    mark = ' meta' if d.endswith('::metaObject() const') else ''
    if run and run[1] == c and run[5] == k and not f.get('static_init') and not mark: run[2] += 1; run[3] += f['size']; continue
    flush(); run = [x, c, 1, f['size'], mark, k]
flush()
