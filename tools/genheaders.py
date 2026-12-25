#!/usr/bin/env python3
"""Write first-draft headers for the moc units from the recovered metadata.

For every moc unit of data/units.json: src/<dir>/<unit minus moc_>.h with each of its
Q_OBJECT classes: bases (RTTI), the destructor and virtual functions in vtable order
(new virtuals of unknown name are vslotN(), pure ones = 0), signals and slots with the
types of the target's (mangled) function names, properties as in the moc data.
Existing headers are left alone unless --force. Needs build/meta.txt (metadump.py).
Usage: genheaders.py [--force] [unit...]"""
import json, os, re, subprocess, sys
from project import BINARY

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.getcwd()
J = lambda n: json.load(open(os.path.join('data', n)))
CI, FI, UNITS = J('classinfo.json'), J('funcinfo.json'), J('units.json')
force = '--force' in sys.argv
only = [a for a in sys.argv[1:] if not a.startswith('--')]

# directory of a header: from the __FILE__ strings where known, else by role
KNOWN = {'xvviewfinder': 'viewfinder', 'glviewfinder': 'viewfinder'}
for s in subprocess.run(['strings', '-n4', BINARY],
                        capture_output=True, text=True).stdout.split('\n'):
    m = re.fullmatch(r'(\w+)/(\w+)\.cpp', s)
    if m:
        KNOWN[m.group(2)] = m.group(1)
VF = ('viewfinder', 'renderer', 'sink', 'streaming')


def hdir(stem):
    if stem in KNOWN:
        return KNOWN[stem]
    if any(v in stem for v in VF):
        return 'viewfinder'
    return None


def demangle(names):
    out = subprocess.run(['c++filt'], input='\n'.join(names), capture_output=True,
                         text=True).stdout.split('\n')
    return dict(zip(names, out))


# ---- moc metadata from build/meta.txt
META = {}
cur = None
for line in open(os.path.join(ROOT, 'build/meta.txt')):
    m = re.match(r'class (\S+) : (\S+)', line)
    if m:
        cur = META[m.group(1)] = dict(methods=[], props=[], cinfo=[])
        continue
    m = re.match(r'\s+(private|protected|public)\s+(method|signal|slot|constructor)\s+(.*?) (\w+)\((.*?)\)  \[params "(.*?)"', line)
    if m and cur is not None:
        cur['methods'].append(dict(access=m.group(1), kind=m.group(2), ret=m.group(3),
                                   name=m.group(4), args=m.group(5), params=m.group(6)))
        continue
    m = re.match(r'\s+Q_PROPERTY\((.*) (\w+)\) flags=(\S+) (.*?) typeid', line)
    if m and cur is not None:
        cur['props'].append((m.group(1), m.group(2), m.group(4).split()))
        continue
    m = re.match(r'\s+Q_CLASSINFO\((.*)\)', line)
    if m and cur is not None:
        cur['cinfo'].append(m.group(1))

# functions of a class by name, with demangled signature
BYCLS = {}
for a, f in FI.items():
    if f.get('class') and f.get('demangled'):
        BYCLS.setdefault(f['class'], []).append(f)

RET = {'event': 'bool', 'eventFilter': 'bool', 'sceneEvent': 'bool', 'sceneEventFilter': 'bool',
       'boundingRect': 'QRectF', 'shape': 'QPainterPath', 'sizeHint': 'QSizeF',
       'itemChange': 'QVariant', 'inputMethodQuery': 'QVariant', 'type': 'int',
       'createStyleContainer': 'MWidgetStyleContainer *', 'styleType': 'const char *',
       'validate': 'QValidator::State', 'duration': 'int', 'isRegistered': 'bool',
       'registeredName': 'QString', 'registerService': 'bool', 'font': 'QFont',
       'contains': 'bool', 'opaqueArea': 'QPainterPath', 'focusNextPrevChild': 'bool',
       'extension': 'QVariant', 'supportsExtension': 'bool', 'collidesWithItem': 'bool',
       'collidesWithPath': 'bool', 'isObscuredBy': 'bool', 'windowFrameEvent': 'bool',
       'windowFrameSectionAt': 'Qt::WindowFrameSection', 'launch': 'int'}
PROTECTED = re.compile(r'(Event|Filter|^paint|^draw|^setupModel|^updateData|^applyStyle|'
                       r'^createContent|^retranslateUi|^notifyItemChange|^itemChange|'
                       r'^timerEvent|^childEvent|^customEvent|^connectNotify|^disconnectNotify|'
                       r'^update(CurrentTime|Direction|State)$)')


def own_method(cls, mangled):
    """(name, args, const) of mangled X::name(args) [const], or None."""
    d = DM.get(mangled, '')
    m = re.fullmatch(r'%s::(~?\w+)\((.*)\)( const)?' % re.escape(cls), d)
    return (m.group(1), m.group(2), bool(m.group(3))) if m else None


allm = set()
for d in CI.values():
    for off, sl in d.get('slots', []):
        allm.update(s for s in sl if s and s.startswith('_Z'))
DM = demangle(sorted(allm))


def primary(cls):
    d = CI.get(cls, {})
    for off, sl in d.get('slots', []):
        if off == 0:
            return sl
    return []


def base_count(cls):
    """number of vtable slots inherited from the primary base"""
    d = CI[cls]
    if not d['bases']:
        return 0
    b = d['bases'][0][0]
    if b in CI:
        return len(primary(b))
    sl = primary(cls)
    for i, s in enumerate(sl):
        if s is None or '__vslot' in (s or ''):
            return i
    return len(sl)


VNAMES = json.load(open('data/vnames.json')) if os.path.exists('data/vnames.json') else {}


def nslots(cls):
    return len(primary(cls))


def introducer(cls, idx):
    cur = cls
    while True:
        b = CI[cur]['bases'][0][0] if CI[cur]['bases'] else None
        if b in CI and nslots(b) > idx:
            cur = b
        else:
            return cur


def vname(cls, i):
    """(introducing class, method name) of an unnamed vtable slot named by vslots.py"""
    intro = introducer(cls, i)
    return intro, VNAMES.get(intro, {}).get(str(i))


def meta_method(cls, name):
    for m in META.get(cls, {}).get('methods', []):
        if m['name'] == name:
            return m
    return None


def virtuals(cls):
    """[(access, decl, slot method or None)] for the destructor and the vtable entries X
    defines. Virtual slots (data/vnames.json, from vslots.py) come with their moc method."""
    out = []
    sl = primary(cls)
    nb = base_count(cls)
    for i, s in enumerate(sl):
        if s and s.endswith(('10metaObjectEv', '11qt_metacastEPKc', '11qt_metacallEN11QMetaObject4CallEiPPv')):
            continue
        if s and re.search(r'D0Ev$', s):
            continue
        if s and re.search(r'D1Ev$', s):
            if own_method(cls, s):
                out.append(('public', 'virtual ~%s();' % cls, None))
            continue
        new = i >= nb
        own_placeholder = s is not None and s.startswith(cls + '__vslot')
        if s is None or '__vslot' in s:
            if not (new or own_placeholder):
                continue
            intro, name = vname(cls, i)
            pure = ' = 0' if s is None else ''
            if name:
                m = meta_method(cls, name)
                if m:
                    out.append(('%s slots' % m['access'], method_decl(cls, m, virtual=True, pure=pure), m))
                    continue
                for c2 in [intro] + sorted(META):   # declared as a slot in some subclass
                    m = meta_method(c2, name)
                    if m:
                        out.append(('public', method_decl(c2, m, virtual=True, pure=pure), None))
                        break
                if m:
                    continue
            out.append(('public', 'virtual void vslot%d()%s;' % (i, pure), None))
            continue
        om = own_method(cls, s)
        if not om:
            if new:
                out.append(('public', '// vtable slot %d: %s' % (i, DM.get(s, s)), None))
            continue
        name, args, const = om
        m = meta_method(cls, name)
        if m and m['kind'] == 'slot':
            out.append(('%s slots' % m['access'], method_decl(cls, m, virtual=True), m))
            continue
        ret = RET.get(name, 'void')
        acc = 'protected' if PROTECTED.search(name) else 'public'
        out.append((acc, 'virtual %s%s%s(%s)%s;' % (ret, '' if ret.endswith('*') else ' ', name,
                                                   args, ' const' if const else ''), None))
    return out


def vtable_names(cls):
    return {own_method(cls, s)[0] for s in primary(cls) if s and own_method(cls, s)}


def method_decl(cls, m, virtual=False, pure=''):
    """declaration of a signal/slot with the target's parameter types"""
    want = '%s(%s)' % (m['name'], m['args'])
    cands = [f for f in BYCLS.get(cls, []) if f.get('signal') == want or f.get('moc_sig') == want]
    names = [p for p in m['params'].split(',')] if m['params'] else []
    if cands:
        args = re.fullmatch(r'.*?\((.*)\)( const)?', cands[0]['demangled']).group(1)
        const = cands[0]['demangled'].endswith(' const')
    else:
        args, const = m['args'], False
    types = split_args(args)
    if types == ['void']:
        types = []
    parts = []
    for k, t in enumerate(types):
        n = names[k] if k < len(names) and names[k] else ''
        parts.append(fmt_param(t, n))
    ret = m['ret'] if m['ret'] != 'void' else 'void'
    virt = 'virtual ' if virtual else ''
    return '%s%s %s(%s)%s%s;' % (virt, ret, m['name'], ', '.join(parts), ' const' if const else '', pure)


def split_args(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch == '<':
            depth += 1
        elif ch == '>':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur.strip())
            cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def fmt_param(t, n):
    m = re.fullmatch(r'(.*) const&', t)
    if m:
        return 'const %s &%s' % (m.group(1), n)
    m = re.fullmatch(r'(.*) const\*', t)
    if m:
        return 'const %s *%s' % (m.group(1), n)
    if t.endswith('*') or t.endswith('&'):
        return '%s %s%s' % (t[:-1], t[-1], n)
    return '%s%s%s' % (t, ' ' if n else '', n)


def prop_decl(cls, p):
    t, n, flags = p
    s = 'Q_PROPERTY(%s %s' % (t, n)
    if 'READ' in flags:
        s += ' READ %s' % n
    if 'WRITE' in flags:
        s += ' WRITE set%s%s' % (n[0].upper(), n[1:])
    return s + ')'


MOCRANGE = {}   # class -> (start, end) of its moc unit


def in_moc(cls):
    r = MOCRANGE.get(cls)
    if not r:
        return {}
    return {f['name']: int(a, 16) for a, f in FI.items() if r[0] <= int(a, 16) < r[1] and f.get('class') == cls}


def style_literal(addr):
    out = subprocess.run([sys.executable, os.path.join(HERE, 'lits.py'), '%x' % addr], capture_output=True,
                         text=True, cwd=ROOT).stdout
    m = re.search(r'"(\w+)"', out)
    return m.group(1) if m else 'MWidgetStyle'


def class_text(cls):
    d = CI[cls]
    bases = ', '.join('public %s' % b for b, off in d['bases'])
    qobj = 'staticMetaObject' in d
    lines = ['class %s%s' % (cls, (' : ' + bases) if bases else ''), '{'] + (['    Q_OBJECT'] if qobj else [])
    meta = META.get(cls, dict(methods=[], props=[], cinfo=[]))
    for ci in meta['cinfo']:
        lines.append('    Q_CLASSINFO(%s)' % ci)
    for p in meta['props']:
        lines.append('    ' + prop_decl(cls, p))
    lines.append('')
    acc = None
    if meta['props']:
        lines.append('public:')
        acc = 'public'
        mnames = {m['name'] for m in meta['methods']}
        for t, n, flags in meta['props']:
            byval = t in ('int', 'bool', 'qreal', 'float', 'double') or t.endswith('*')
            if 'READ' in flags:
                lines.append('    %s %s() const;' % (t, n))
            if 'WRITE' in flags and 'set%s%s' % (n[0].upper(), n[1:]) not in mnames:
                lines.append('    void set%s%s(%s);' % (n[0].upper(), n[1:], fmt_param(t if byval else t + ' const&', n)))
    im = in_moc(cls)
    st = [a for n, a in im.items() if n.endswith('9styleTypeEv')]
    if st:
        style = style_literal(st[0])
        if cls.endswith('View'):
            lines.append('    M_VIEW(MButtonModel, %s)' % style)
        else:
            lines.append('    M_STYLABLE_WIDGET(%s)' % style)
        lines.append('')
    # signals first; then the virtual functions (vtable order) merged with the slots and
    # invokables (moc order): a virtual slot sits where both orders put it
    sig = [m for m in meta['methods'] if m['kind'] == 'signal']
    if sig:
        lines += ['signals:'] + ['    ' + method_decl(cls, m) for m in sig] + ['']
    A = []
    for a_, decl, sm in virtuals(cls):
        if st and ('styleType()' in decl or 'createStyleContainer()' in decl):
            continue
        if decl.startswith('virtual ~') and any(n.endswith('D1Ev') for n in im):
            decl = decl[:-1] + ' {}'
        A.append((a_, decl, sm['name'] if sm else None))
    vslotnames = {n for x, y, n in A if n}
    B = []
    for m in meta['methods']:
        if m['kind'] == 'signal':
            continue
        acc_ = '%s slots' % m['access'] if m['kind'] == 'slot' else m['access']
        pre = 'Q_INVOKABLE ' if m['kind'] == 'method' else ''
        B.append((acc_, pre + method_decl(cls, m), m['name'] if m['name'] in vslotnames else None))
    seq = []
    while A or B:
        if A and (A[0][2] is None or not B):
            seq.append(A.pop(0))
        elif B and B[0][2] is None:
            seq.append(B.pop(0))
        else:
            if A[0][2] != B[0][2]:
                seq.append(('public', '// FIXME: virtual and slot order disagree here', None))
            seq.append(A.pop(0))
            B = [x for x in B if x[2] != seq[-1][2]]
    acc = None
    for a_, decl, n in seq:
        if a_ != acc:
            lines.append('%s:' % a_)
            acc = a_
        lines.append('    ' + decl)
    lines.append('};')
    return '\n'.join(lines)


# unit -> classes (by the address of the class's metaObject)
units = [(n, r['start'], r['end']) for n, r in UNITS.items() if n.startswith('moc_')]
members = {}
for cls, d in CI.items():
    if 'staticMetaObject' not in d:
        continue
    mo = [int(a, 16) for a, f in FI.items() if f['name'] == '_ZNK%s10metaObjectEv' % d['mangled']]
    if not mo:
        continue
    for n, s, e in units:
        if s <= mo[0] < e:
            members.setdefault(n, []).append((mo[0], cls))
            MOCRANGE[cls] = (s, e)
local_hdr = {}
for n, cl in members.items():
    for a, c in cl:
        local_hdr[c] = n[4:]

written = 0
for n, s, e in units:
    if only and n not in only:
        continue
    stem = n[4:]
    sub = hdir(stem) or ('common' if all(CI[c]['bases'] and CI[c]['bases'][0][0] == 'QObject'
                                         for a, c in members.get(n, [])) else 'ui')
    path = os.path.join(ROOT, 'src', sub, stem + '.h')
    others = [p for p in (os.path.join(ROOT, 'src', x, stem + '.h') for x in os.listdir(os.path.join(ROOT, 'src'))
              if os.path.isdir(os.path.join(ROOT, 'src', x))) if os.path.exists(p)]
    if others and not force:
        continue
    if others:
        path = others[0]
    cls = []
    pending = [c for a, c in sorted(members.get(n, []))]
    while pending:   # bases first
        c = next(c for c in pending if not any(b in pending for b, o in CI[c]['bases']))
        pending.remove(c)
        cls.append(c)
    incs = []
    for c in cls:
        for b, off in CI[c]['bases']:
            h = '"%s.h"' % local_hdr[b] if b in local_hdr else '"%s.h"' % b.lower() if b in CI else \
                '<%s.h>' % b.lower() if b.startswith(('QCam', 'Gallery')) else '<%s>' % b.split('<')[0]
            if b in local_hdr and local_hdr[b] == stem:
                continue
            if h not in incs:
                incs.append(h)
    guard = stem.upper() + '_H'
    texts = [class_text(c) + '\n' for c in cls]
    for t in texts:
        for st in re.findall(r'M_STYLABLE_WIDGET\((\w+)\)', t):
            if st in META and '"%s.h"' % st.lower() not in incs:
                incs.insert(0, '"%s.h"' % st.lower())
    body = ['#ifndef ' + guard, '#define ' + guard, '', '#include "camerauicommon.h"'] + \
        ['#include %s' % h for h in incs] + [''] + texts + ['#endif']
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path, 'w').write('\n'.join(body) + '\n')
    written += 1
# polymorphic classes without Q_OBJECT get a header of their own
SKIP = ('Style', 'MStyleCreator', 'QMeeGoSwitchEvent', '::')
for cls, d in sorted(CI.items()):
    if 'staticMetaObject' in d or any(k in cls for k in SKIP) or (only and cls not in only):
        continue
    stem = cls.lower()
    if any(os.path.exists(os.path.join(ROOT, 'src', x, stem + '.h')) for x in os.listdir(os.path.join(ROOT, 'src'))) and not force:
        continue
    sub = hdir(stem) or 'common'
    incs = []
    for b, off in d['bases']:
        incs.append('"%s.h"' % (local_hdr.get(b) or b.lower()) if b in CI else
                    '<%s.h>' % b.lower() if b.startswith(('QCam', 'Gallery')) else '<%s>' % b)
    guard = stem.upper() + '_H'
    body = ['#ifndef ' + guard, '#define ' + guard, '', '#include "camerauicommon.h"'] + \
        ['#include %s' % h for h in incs] + ['', class_text(cls), '', '#endif']
    path = os.path.join(ROOT, 'src', sub, stem + '.h')
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path, 'w').write('\n'.join(body) + '\n')
    written += 1
print('wrote %d headers' % written)
