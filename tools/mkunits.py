#!/usr/bin/env python3
"""Cut .text into TUs from data/funcinfo.json (run tools/funcscan.py first).

gcc emits a TU's functions in source order and the linker keeps TUs contiguous, so a
TU is a run of functions owned by one class family (class + its Private). Template /
inline instances (Q*, QtConcurrent, MWidgetNullCreator ...) and unowned functions do not
start a TU. A static initializer starts its TU. The moc units sit at the end of .text,
one per QObject class, starting at its metaObject().
data/unitmap.json maps a family to the family whose file it lives in.
Writes data/units.json and adds _GLOBAL__I_<unit>.cpp names to data/static_names.json."""
import collections
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from funcscan import is_foreign  # noqa

um = 'data/unitmap.json'
FILE = json.load(open(um)) if os.path.exists(um) else {}

fi = json.load(open('data/funcinfo.json'))
addrs = sorted(int(a, 16) for a in fi)
F = {int(a, 16): f for a, f in fi.items()}
text_end = (max(a + F[a]['size'] for a in addrs) + 15) & ~15
import project  # noqa
if getattr(project, 'UNITS_END', None):
    text_end = project.UNITS_END
    addrs = [a for a in addrs if a < text_end]


NS = project.V.get('NAMESPACE')     # units are named without the namespace of the target


def bare(c):
    return c[len(NS) + 2:] if NS and c.startswith(NS + '::') else c


STRONG = {'export', 'vtable', 'vtable-thunk', 'vtable-new', 'vtable-dtor', 'moc-slot', 'moc-signal',
          'moc-method', 'signal', 'Q_FUNC_INFO', 'manual'}


def owner(f):
    # only classes taken from the function's own name place a TU; callers/neighbours don't
    c = f.get('class')
    if not c or is_foreign(c) or not STRONG & set(f.get('evidence', [])):
        return None
    c = bare(c).split('::')[0]
    return FILE.get(c, c)


def fam(c):
    c = re.sub(r'Private$', '', c)
    return FILE.get(c, c)


first = getattr(project, 'UNITS_START', None) or \
    next(a for a in addrs[1:] if a % 16 == 0)      # crti/crtstuff come before it
inits = [a for a in addrs if F[a].get('static_init') and a >= first]
strong = [(a, owner(F[a])) for a in addrs if a >= first and owner(F[a])]

# moc tail: from the first metaObject() after which every owned function belongs to the
# class of the latest metaObject() before it
metas = [a for a, c in strong if F[a]['name'].endswith('10metaObjectEv')]
moc_start = getattr(project, 'MOC_START', None)
for m in ([] if moc_start else metas):
    cur, ok = None, True
    for a, c in strong:
        if a < m:
            continue
        if F[a]['name'].endswith('10metaObjectEv'):
            cur = fam(c)
        elif fam(c) != cur:
            ok = False
            break
    if ok:
        moc_start = m
        break

# runs of one class (X and XPrivate apart), then merge neighbouring runs of one family
# unless the TU would get two static initializers (each TU has at most one)
runs = []        # [start, class, last strong function]
for a, c in strong:
    if moc_start and a >= moc_start:
        break
    if not runs or runs[-1][1] != c:
        runs.append([a, c, a])
    runs[-1][2] = a
runs[0][0] = first
units = []      # [name, start, family, class of first run, last strong function]
seen = collections.Counter()
for a, c, last in runs:
    if units and units[-1][2] == fam(c) and \
            sum(1 for i in inits if units[-1][1] <= i <= last) <= 1:
        units[-1][4] = last
        continue
    f = fam(c)
    if units and units[-1][2] == f and c.endswith('Private') and not units[-1][3].endswith('Private'):
        nm = c.lower()
    else:
        seen[f] += 1
        nm = f.lower() if seen[f] == 1 else '%s_%d' % (f.lower(), seen[f])
    units.append([nm, a, f, c, last])
# a static initializer between two TUs' owned code starts the next TU when that one has none
for k in range(1, len(units)):
    u, v = units[k - 1], units[k]
    if any(v[1] <= i <= v[4] for i in inits):
        continue
    cand = [i for i in inits if u[4] < i < v[1]]
    if cand:
        v[1] = cand[-1]
units = [(u[0], u[1]) for u in units]
# data/unitfix.json {"unit": "start-hex", ...}: hand-placed source TU starts; they replace
# the derived source units entirely (moc units are still derived)
uf = 'data/unitfix.json'
if os.path.exists(uf) and json.load(open(uf)):
    units = sorted(((n, int(a, 16)) for n, a in json.load(open(uf)).items()), key=lambda u: u[1])
# data/mocmerge.json [class, ...]: Q_OBJECT classes declared in the header of the class
# before them, so their metaObject() does not start a moc unit
mm = 'data/mocmerge.json'
MERGE = set(json.load(open(mm))) if os.path.exists(mm) else set()
# data/mocnames.json {class: header stem}: moc units not named after their first class
mn = 'data/mocnames.json'
MOCNAME = json.load(open(mn)) if os.path.exists(mn) else {}
if moc_start:
    for a in addrs:
        if a >= moc_start and a < getattr(project, 'MOC_END', text_end) and F[a]['name'].endswith('10metaObjectEv'):
            cls = F[a].get('class') or F[a]['demangled'].split('::metaObject')[0]
            if cls not in MERGE:
                units.append(('moc_' + MOCNAME.get(cls, bare(cls).replace('::', '_').lower()), a))
# mgen units: one per model/style header between the sources and the moc files. Each starts
# right after the last function (creator or ...Data destructor) of the one before.
if getattr(project, 'GEN_START', None):
    start, last = project.GEN_START, None
    pat = re.compile(r'^(?:MStyleCreator<(\w+)>::|MStyleCreator_(\w+?)___vslot|(\w+(?:Style|Model))Data::~)')
    gen = [a for a in addrs if project.GEN_START <= a < moc_start]
    tail = {}
    for a in gen:
        k = pat.match(F[a].get('demangled', F[a]['name']))
        if k:
            tail[next(g for g in k.groups() if g)] = a
    for c, a in sorted(tail.items(), key=lambda t: t[1]):
        units.append(('gen_%sdata' % c.lower(), start))
        start = min([b for b in gen if b > a], default=moc_start)
    assert start == moc_start, hex(start)
units.sort(key=lambda u: u[1])
units[0] = (units[0][0], first)
out = collections.OrderedDict()
for k, (nm, a) in enumerate(units):
    out[nm] = dict(start=a, end=units[k + 1][1] if k + 1 < len(units) else text_end)
json.dump(out, open('data/units.json', 'w'), indent=1)

sn_path = 'data/static_names.json'
sn = json.load(open(sn_path)) if os.path.exists(sn_path) else {}
for nm, r in out.items():
    for a in addrs:
        if r['start'] <= a < r['end'] and F[a].get('static_init') and \
                (F[a]['name'].startswith('FUN_') or F[a]['name'].startswith('_GLOBAL__I_') and F[a]['name'].endswith('.cpp')):
            sn['%08x' % a] = '_GLOBAL__I_%s.cpp' % nm
json.dump(dict(sorted(sn.items())), open(sn_path, 'w'), indent=1)

for nm, r in out.items():
    n = [a for a in addrs if r['start'] <= a < r['end']]
    cls = collections.Counter(F[a].get('class') for a in n if F[a].get('class'))
    print('%-34s %08x %7d %4d  %s' % (nm, r['start'], r['end'] - r['start'], len(n),
                                      ', '.join('%s:%d' % kv for kv in cls.most_common(6))))
dups = [u for u, _ in units if re.search(r'_\d+$', u) and not u.startswith('moc_')]
if dups:
    print('families split into several runs (map them in data/unitmap.json):', dups)
for nm, r in out.items():
    k = [i for i in inits if r['start'] <= i < r['end']]
    if len(k) > 1:
        print('%s has %d static initializers' % (nm, len(k)))
