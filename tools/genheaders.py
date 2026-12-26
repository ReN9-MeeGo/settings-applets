#!/usr/bin/env python3
"""First-draft headers from what the binary says: bases (RTTI), signals and slots (moc), virtual
functions (vtables), all other member functions (exported names), sizes (operator new).
Return types and default arguments are not in the names: functions that are neither moc methods nor
overrides get "void" and are marked "// ?". Members are missing: only their total size is known.
Usage: genheaders.py [--force] [unit...]   writes <unit>.h next to the sources (shared units: in the
first shared directory of config.mk if another target has the unit too); existing files are kept."""
import collections, glob, json, os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import project
from newsizes import scan
J = lambda n: json.load(open('data/%s.json' % n))
CI, FI, U = J('classinfo'), J('funcinfo'), J('units')
RAW = set(CI) | {f.get('class') for f in FI.values()}
NS = project.V.get('NAMESPACE')      # classes of this namespace lose the prefix and get a namespace block
if NS:
    st = lambda t: t.replace(NS + '::', '') if t else t
    for f in FI.values():
        for k in ('class', 'demangled'):
            if f.get(k): f[k] = st(f[k])
    CI = {st(c): d for c, d in CI.items()}
    for d in CI.values(): d['bases'] = [[st(b), o] for b, o in d['bases']]
# classes of the targets this one links with: name -> header, from the -I directories of XINC
DEP = {}
if NS:
    for d in re.findall(r'-I(\S+)', project.V.get('XINC', '')):
        d = d.replace('$(CURDIR)', '.').replace('$(I)', os.path.expanduser('~/QtSDK/Madde/sysroots/harmattan_sysroot_10.2011.34-1_slim/usr/include'))
        for h in glob.glob(d + '/*.h'):
            for c in re.findall(r'^class (?:\w+_EXPORT )?(\w+)\b[^;]*?\{', open(h, errors='replace').read(), re.M | re.S): DEP.setdefault(c, os.path.basename(h)[:-2])
# library types: name -> (include, namespaces the source must have opened, seen in the moc strings)
LIB = {'NetworkCell': ('CellularQt/NetworkCell', ['Cellular']), 'SupplementaryServices': ('CellularQt/SupplementaryServices', ['Cellular']),
       'RadioAccess': ('CellularQt/RadioAccess', ['Cellular']), 'CallTimers': ('CellularQt/CallTimers', ['Cellular']),
       'SIMStatus': ('CellularQt/SIM', ['Cellular', 'Cellular::SIM']), 'SIMError': ('CellularQt/SIM', ['Cellular', 'Cellular::SIM']),
       'SIMSecurity': ('CellularQt/SIM', ['Cellular', 'Cellular::SIM']), 'SIMLock': ('simlock.h', ['simlock']),
       'QmTime': ('qmtime.h', []), 'QmDisplayState': ('qmdisplaystate.h', [])}
OWN = {'View': 'viewid', 'CellularAction': 'cellularaction', 'CellularIfConstants': 'cellularaction', 'StorageKeys': 'storagekeys'}    # enum scopes without functions
force = '--force' in sys.argv; only = [a for a in sys.argv[1:] if a[0] != '-']
SYS = [os.path.expanduser('~/QtSDK/Madde/sysroots/harmattan_sysroot_10.2011.34-1_slim/usr/include/' + d) for d in
       ('duicontrolpanel', 'meegotouch', 'qt4/QtCore', 'qt4/QtGui', 'qt4/QtDBus', 'qt4/QtXml', 'qt4/QtNetwork', 'qmsystem2', 'qt4/QtContacts')]
MOC = {}; cur = None
for l in subprocess.run([sys.executable, os.path.dirname(os.path.abspath(__file__)) + '/metatxt.py', '-p'], capture_output=True, text=True).stdout.split('\n'):
    m = re.match(r'class (\S+) :', l)
    if m: cur = MOC.setdefault(re.sub('^%s::' % NS, '', m.group(1)) if NS else m.group(1), []); continue
    m = re.match(r'\s+(private|protected|public)\s+(method|signal|slot|constructor)\s+(.*?) ?(\w+)\((.*?)\)  \[params "(.*?)"', l)
    if m: cur.append(m.groups())
    elif l.strip(): cur.append(('//', l.strip()))


HID = 'visibility=hidden' in open('config.mk').read()
EXPORT = project.V.get('EXPORT', 'Q_DECL_EXPORT')
VT = {f['name'][4:] for f in FI.values()} if 0 else set(re.findall(r' _ZTV\d+(\w+)', subprocess.run(['readelf', '--dyn-syms', '-W', project.BINARY], capture_output=True, text=True).stdout))
def export(c): return EXPORT + ' ' if HID and c in VT else ''


def styleof(cls):
    m = next((m for f in sorted(glob.glob('decomp/*.txt')) for m in [re.search(r'// ===== \w+ %s::styleType\(\) const\n(?:(?!// =====).*\n)*?.*"(\w+Style)"' % cls, open(f).read())] if m), None)
    return m.group(1) if m else 'MWidgetStyle'


def members(cls):
    """members with a destructor, from an inline ~cls in the moc unit"""
    a = next((a for a, f in BY[cls] if f['name'].endswith(('D1Ev', 'D0Ev')) and 'Thn' not in f['name'] and (unit_of(a) or '').startswith('moc_')), None)
    if a is None: return []
    t = subprocess.run([sys.executable, os.path.dirname(os.path.abspath(__file__)) + '/disaddr.py', hex(a), hex(a + FI['%08x' % a]['size'])], capture_output=True, text=True).stdout
    out = {}; off = None
    for l in t.split('\n'):
        m = re.search(r'  add r0, r\d+, #(0x[0-9a-f]+|\d+)', l)
        if m: off = int(m.group(1), 0); continue
        m = re.search(r'; (.*)', l)
        if m and off is not None:
            k = re.match(r'(\w+(?:<.*>)?)::~', m.group(1)); ty = 'QPointer<QObject>' if 'removeGuard' in m.group(1) else k.group(1) if k else None
            if ty and off not in out: out[off] = ty
        if re.search(r'  bl ', l): off = None
    return ['%s member_%x;    // 0x%x%s' % (t, o, o, ', real type unknown' if 'QPointer' in t else '') for o, t in sorted(out.items())]


def split(s):
    out, d, c = [], 0, ''
    for ch in s:
        d += (ch in '<(') - (ch in '>)')
        if ch == ',' and not d: out.append(c.strip()); c = ''
        else: c += ch
    return out + ([c.strip()] if c.strip() else [])


def param(t, n):
    if t.count(' const') == 1 and '<' not in t: t = re.sub(r'^(.*?) const([&*])', r'const \1\2', t)
    m = re.match(r'(.*?) ?([&*]+)$', t); t = re.sub(r'\bconst const\b', 'const', t)
    return m.group(1) + ' ' + m.group(2) + n if m else (t + ' ' + n).strip()


def find(cls):
    s = find0(cls)
    return s and re.sub(r'//[^\n]*|/\*.*?\*/', '', s, flags=re.S)


def find0(cls):
    """text of the public header that declares cls"""
    for d in SYS:
        for h in (d + '/' + cls.lower() + '.h', d + '/' + cls.lower().replace('qgraphics', 'qgraphics') + '.h', d + '/' + cls):
            if os.path.exists(h):
                s = open(h, errors='replace').read(); m = re.search(r'#include "(.*?)"', s)
                if len(s) < 300 and m and os.path.exists(os.path.join(os.path.dirname(h), m.group(1))): s = open(os.path.join(os.path.dirname(h), m.group(1)), errors='replace').read()
                if re.search(r'class (?:\w+_EXPORT )?%s\b[^;]*?\{' % cls, s): return s
    for d in SYS[2:4]:
        for h in glob.glob(d + '/*.h'):
            s = open(h, errors='replace').read()
            if re.search(r'^class (?:\w+_EXPORT )?%s\b[^;]*?\{' % cls, s, re.M): return s
    return None


UNIT = {}
def unit_of(a): return next((u for u, r in U.items() if r['start'] <= a < r['end']), None)
BY = collections.defaultdict(list)
for a, f in FI.items():
    m = re.match(r'(?:non-virtual thunk|virtual thunk|guard|vtable|typeinfo)', f.get('demangled') or '')
    if f.get('class') and not m and not f['name'].startswith('FUN_'): BY[f['class']].append((int(a, 16), f))
for c in CI:
    if '<' in c or '::' in c or c == 'MCellCreator' or 'staticMetaObject' not in CI[c] and find(c): continue
    L = collections.Counter(unit_of(a) for a, f in BY[c])
    v = next((u for u in L if u and u.startswith('moc_')), None)
    UNIT[c] = v[4:] if v else next((u for u, n in L.most_common() if u), None)
for c in BY:        # classes without a vtable
    if c not in UNIT and c != "MCellCreator" and '<' not in c and '::' not in c and not re.match(r'Q[A-Z]|M[A-Z][a-z]+(Model|Style|View)?$|DcpAppletIf|std', c):
        L = collections.Counter(unit_of(a) for a, f in BY[c]); UNIT[c] = L.most_common(1)[0][0]
SIZE = collections.defaultdict(set)
for u in U:
    for k, v in scan('build/target/%s.o' % u).items(): SIZE[re.sub('^%s::' % NS, '', k) if NS else k] |= {n for n, f in v if n}


CACHE = {}
def inherited(bases, name, nargs):
    """return type of the virtual function a base class declares"""
    todo, seen = [re.sub('<.*', '', b) for b, o in bases], set()
    while todo:
        b = todo.pop(0)
        if b in seen: continue
        seen.add(b)
        if b in CI and b in UNIT: todo += [x for x, o in CI[b]['bases']]; continue
        s = CACHE[b] if b in CACHE else CACHE.setdefault(b, find(b))
        if not s: continue
        m = re.search(r'class (?:\w+_EXPORT )?%s\b([^;{]*)\{(.*?)\n\};' % re.escape(b), s, re.S)
        if not m: continue
        for x in re.finditer(r'^\s*(?:virtual )?([\w:<>,*& ]+?[ *&]+)(?:Q_DECL_DEPRECATED )?%s\s*\(' % re.escape(name), m.group(2), re.M):
            r = x.group(1).replace('virtual', '').replace('Q_DECL_DEPRECATED', '').strip()
            if r not in ('return', ''): return r
        todo += re.findall(r'public (?:virtual )?(\w+)', m.group(1))
    return None


def decl(cls, f, names=()):
    """(name, 'name(params) const') of a function"""
    m = re.fullmatch(r'%s::(~?\w+|operator.*?)\((.*)\)( const)?' % re.escape(cls), f.get('demangled', ''))
    if not m: return None, None
    P = [p for p in split(m.group(2)) if p != 'void']
    return m.group(1), '%s(%s)%s' % (m.group(1), ', '.join(param(p, names[i] if i < len(names) else '') for i, p in enumerate(P)), m.group(3) or '')


def body(cls):
    d = CI.get(cls, {'bases': []}); own = {f['name']: f for a, f in BY[cls]}
    nb = 0; sl = next((s for o, s in d.get('slots', []) if o == 0), [])
    moc = [m for m in MOC.get(cls, []) if m[0] != '//']; out = []; done = set(); mocenum = []
    size = SIZE.get(cls)
    out.append('class %s%s%s%s' % (export(cls), cls, ' : ' + ', '.join('public ' + b for b, o in d['bases']) if d['bases'] else '', '    // sizeof ' + '/'.join('0x%x' % s for s in sorted(size)) if size else ''))
    out.append('{')
    if 'staticMetaObject' in d: out.append('    Q_OBJECT')
    if any(b == 'DcpAppletIf' for b, o in d['bases']): out.append('    Q_INTERFACES(DcpAppletIf)')
    names = {f.get('demangled', '').split('(')[0] for a, f in BY[cls]}; macro = set()
    if any('19MWidgetController' in x or cls + '::model()' in x for x in names) or any(re.search(r'%s::(model\(\) const|setModel\()' % cls, f.get('demangled') or '') for a, f in BY[cls]): out.append('    M_CONTROLLER(%s)' % cls); macro |= {'model', 'setModel'}
    if cls + '::createStyleContainer' in names and cls.endswith('View'): out.append('    M_VIEW(%s, %s)' % (re.sub('View$', 'Model', cls), styleof(cls))); macro |= {'createStyleContainer', 'styleType', 'model', 'setModel', 'style'}
    for m in MOC.get(cls, []):
        if m[0] != '//': continue
        x = re.match(r'property (.*) (\w+) ([0-9a-f]{5,8})( \w+)?$', m[1])
        if x:
            f = int(x.group(3), 16); n = x.group(2)
            g = n if cls + '::' + n in names or cls + '::is' + n[0].upper() + n[1:] not in names else 'is' + n[0].upper() + n[1:]
            out.append('    Q_PROPERTY(%s %s READ %s%s%s%s)' % (x.group(1), n, g, ' WRITE set' + n[0].upper() + n[1:] if f & 2 else '', ' NOTIFY' + x.group(4) if x.group(4) else '', ' USER true' if f & 0x100000 else ''))
        elif m[1].startswith('enum '):
            e = m[1].split()[1]; mocenum.append((e, m[1])); out.append('    Q_ENUMS(%s)' % e)
    enums = sorted({e for x in FI.values() for e in re.findall(r'\b%s::(\w+)(?=[,)&* ])' % re.escape(cls), re.sub(r'^[^(]*\(', '', x.get('demangled') or ''))
                    if e != cls and '%s::%s(' % (cls, e) not in x['demangled'] and e not in CI} | set(re.findall(r'\b%s::(\w+)' % re.escape(cls), ' '.join(m[4] for c in MOC for m in MOC[c] if m[0] != '//'))))
    out.append('')
    if mocenum: out += ['public:'] + ['    %s;' % t for e, t in mocenum] + ['']; enums = [e for e in enums if e not in dict(mocenum)]
    if enums: out += ['public:'] + ['    enum %s { %s_0 };    // values unknown' % (e, e) for e in enums if e not in ('Entry', 'Model')] + ['']
    virt = {s for s in sl if s}
    # constructors, destructor, virtual functions in vtable order
    pub = []; pub2 = []; seen = set(); late = False      # late: virtual functions declared after a virtual slot of this class
    for a, f in sorted(BY[cls]):
        if re.search(r'C1E', f['name']):
            n, t = decl(cls, f)
            if t and t not in seen: seen.add(t); pub.append(('explicit ' if ', ' not in t and '()' not in t else '') + t + ';')
        done |= {f['name']} if re.search(r'[CD][012]E', f['name']) else set()
    if any(re.search(r'D[012]Ev$', f['name']) for a, f in BY[cls]):
        inl = any(re.search(r'D[012]Ev$', f['name']) and (unit_of(a) or '').startswith('moc_') for a, f in BY[cls]) or not any(f.get('exported') and re.search('D[012]Ev$', f['name']) for a, f in BY[cls]) and d['bases'] and len(U) > 0 and False
        pub.append(('virtual ' if sl else '') + '~%s()%s' % (cls, ' {}' if inl else ';'))
    slotnames = collections.Counter(m[3] for m in moc)
    for s in sl:
        if not s or s not in own or re.search(r'10metaObjectEv|11qt_metac|D[01]Ev', s): continue
        n, t = decl(cls, own[s])
        if n and slotnames.get(n) and not inherited(d['bases'], n, 0): late = True
        if not n or slotnames.get(n) or n in macro: continue
        r = inherited(d['bases'], n, 0); done.add(s)
        inl = any(f['name'] == s and (unit_of(a) or '').startswith('moc_') for a, f in BY[cls])
        val = '' if not r or r == 'void' else 'return %s;' % ('QVector<MAction *>()' if n == 'viewMenuItems' else '0' if r.endswith('*') else r + '()')
        (pub2 if late else pub).append('virtual %s%s%s%s' % ((r or 'void') + ('' if (r or '')[-1:] in '*&' and r else ' '), t, ' { %s }' % val if inl else ';', '    // body is a guess' if inl else '' if r else '    // ?'))
    if pub: out += ['public:'] + ['    ' + p for p in pub] + ['']
    acc = None
    for m in moc:
        ac, kind, ret, name, args, pn = m
        f = next((f for a, f in BY[cls] if (f.get('moc_sig') or f.get('signal')) == '%s(%s)' % (name, args)), None)
        if not f:
            c = [f for a, f in BY[cls] if f.get('demangled', '') and re.match(r'%s::%s\(' % (re.escape(cls), name), f.get('demangled', ''))]
            c = [x for x in c if len([p for p in split(re.search(r'\((.*)\)', x['demangled']).group(1)) if p != 'void']) == len(split(args))] or c
            f = c[0] if len(c) == 1 else None
        ps = [p for p in split(re.search(r'\((.*)\)( const)?$', f['demangled']).group(1)) if p != 'void'] if f else []
        t = None
        if f:       # the spelling of the types is the one of the moc string, const & comes from the symbol
            aa = split(args); nn = pn.split(',') + [''] * 9
            real = [len([p for p in split(re.search(r'\((.*)\)', x['demangled']).group(1)) if p != 'void']) for a, x in BY[cls] if re.match(r'%s::%s\(' % (re.escape(cls), name), x.get('demangled') or '')]
            nd = next((sum(o[3] == name and len(split(o[4])) not in real and split(o[4]) == aa[:len(split(o[4]))] and len(split(o[4])) < len(aa) for o in moc) for _ in [0]))
            if len(ps) != len(aa) and any(o[3] == name and len(split(o[4])) > len(aa) and split(o[4])[:len(aa)] == aa for o in moc): done.add(f['name']); continue
            L = [param('const %s &' % x if q.endswith(' const&') and not x.endswith('&') else x, nn[i]) for i, (x, q) in enumerate(zip(aa, ps))]
            L = [x + (' = %s' % ('0' if aa[i].endswith('*') else aa[i] + '()') if i >= len(L) - nd else '') for i, x in enumerate(L)]
            t = '%s(%s)%s' % (name, ', '.join(L), ' const' if f['demangled'].endswith(' const') else '')
        elif any(o[3] == name and len(split(o[4])) > len(split(args)) and split(o[4])[:len(split(args))] == split(args) for o in moc): continue
        if not t: t = '%s(%s)' % (name, ', '.join(param(p, (pn.split(',') + [''] * 9)[i]) for i, p in enumerate(split(args))))
        if f: done.add(f['name'])
        h = 'signals:' if kind == 'signal' else ac + (' slots:' if kind == 'slot' else ':')
        if h != acc: out += ([''] if acc else []) + [h]; acc = h
        v = 'virtual ' if f and f['name'] in virt or not f and any(s and re.search(r'\d%s(E|$)' % name, s) for s in virt) else ''
        out.append('    %s%s%s%s;' % ('Q_INVOKABLE ' if kind == 'method' else '', v, (ret or 'void') + ('' if ret.endswith('*') else ' '), t))
    if moc: out.append('')
    rest = []
    for a, f in sorted(BY[cls], reverse=True):
        if f['name'] in done or re.search(r'10metaObjectEv|11qt_metac|14ZThn|_ZTh', f['name']) or not f.get('demangled'): continue
        n, t = decl(cls, f)
        prop = next((x.group(1) for m in MOC.get(cls, []) for x in [re.match(r'property (.*) %s ' % re.escape(n or '?'), m[1])] if x and m[0] == '//'), None)
        if n and re.match('(is|has)[A-Z]', n) and t.endswith(' const'): prop = 'bool'
        if n and n not in macro: rest.append('    %s %s;%s' % (prop or 'void', t, '' if prop or n.startswith('set') else '    // ?'))
    if pub2: out += ['public:'] + ['    ' + p for p in pub2] + ['']
    if rest: out += ['public:'] + rest + ['']
    out += ['private:'] + ['    ' + x for x in members(cls)] + ['    // members: see notes', '};']
    return out


def scopes():
    """headers for the scopes that only hold enums"""
    X = collections.defaultdict(set)
    for f in FI.values():
        for s, e in re.findall(r'(?<!:)\b(%s)::(\w+)' % '|'.join(OWN), f.get('demangled') or ''): X[s].add(e)
    for h in sorted({OWN[s] for s in X}):
        if project.source(h, '.h'): continue
        d = 'src'; g = h.upper() + '_H'
        o = ['#ifndef ' + g, '#define ' + g, '', '// Draft from tools/genheaders.py with changes by hand. Values are unknown, class or namespace too.', '']
        for s in sorted(X):
            if OWN[s] == h: o += ['class ' + s, '{', 'public:'] + ['    enum %s { %s_0 };' % (e, e) for e in sorted(X[s])] + ['};', '']
        open('%s/%s.h' % (d, h), 'w').write('\n'.join(o + ['#endif']) + '\n'); print('src/%s.h' % h)


def macros(unit, classes):
    """style and model headers: only the attribute macros, the rest comes from mgen and mmoc"""
    kind = 'style' if unit.endswith('style') else 'model'; K = kind.upper()
    c = next(c for c in classes if c.lower() == unit); base = CI[c]['bases'][0][0]
    at = []     # the property list of moc has the order of the source
    for m in MOC[c]:
        m = re.match(r'property (.*) (\w+) (\w+)( \w+)?$', m[1]) if m[0] == '//' else None
        if not m: continue
        t, n, fl = m.groups()[:3]; C = n[0].upper() + n[1:]; p = t.endswith('*'); t = re.sub(r'^const ', '', t) if kind == 'style' else t
        if not int(fl, 16) & 0x100:     # the setter is not set + Name: find the odd name among the exports
            S = [x.group(1) for a, f in BY[c] for x in [re.match(r'%s::set(\w+)\(' % c, f.get('demangled') or '')] if x]
            C = next((x for x in sorted(S) if x.lower().startswith(n.lower())), C)
        at.append('    M_STYLE_%sATTRIBUTE(%s, %s, %s)' % ('PTR_' if p else '', t, n, C) if kind == 'style' else
                  '    M_MODEL_%sPROPERTY(%s, %s, %s, true, %s)    // default is a guess' % ('PTR_' if p else '', t, n, C, '0' if p else t + '()'))
    g = unit.upper() + '_H'
    ty = sorted({w for l in at for w in re.findall(r'\b[QM][A-Z][a-z]\w+', l)})
    o = ['#ifndef ' + g, '#define ' + g, '', '// Draft from tools/genheaders.py with changes by hand.', '', '#include <%s>' % (base if any(os.path.exists(x + '/' + base) for x in SYS) else base.lower() + '.h')] + ['#include <%s>' % x for x in ty] + ['']
    o += ['class %s%s : public %s' % (export(c), c, base), '{', '    Q_OBJECT', '    M_%s(%s)' % (K, c), ''] + at + ['};', '']
    if kind == 'style': o += ['class %s%sContainer : public %sContainer' % (export(c + 'Container'), c, base), '{', '    M_STYLE_CONTAINER(%s)' % c, '};', '']
    return '\n'.join(o + ['#endif']) + '\n'


def write(unit, classes):
    d = next((x for x in project.SRCDIRS[2:] if any(unit in json.load(open(o)) or 'moc_' + unit in json.load(open(o))
              for o in glob.glob('../*/data/units.json') if o.split('/')[1] != os.path.basename(os.getcwd()) and os.path.basename(x) in open(o[:-15] + 'config.mk').read())), 'src')
    p = '%s/%s.h' % (d, unit)
    old = project.source(unit, '.h')
    if old and not (force and 'DRAFT made ' 'by' in open(old).read()): return None    # never touch a finished header
    if not old and unit not in only and project.sdkheader(unit): return None       # a unit named on the command line gets a draft anyway
    if re.search('(style|model)$', unit) and 'gen_%sdata' % unit in U:
        open(p, 'w').write(macros(unit, classes)); return p
    # a class whose metaObject() is in a source unit was declared in the .cpp (#include "<unit>.moc")
    LOCAL = {c for c in classes for a, f in BY[c] if f['name'].endswith('10metaObjectEv') and not (unit_of(a) or '').startswith('moc_')}
    if LOCAL: print('  declared in the source file:', ' '.join(sorted(LOCAL))); classes = [c for c in classes if c not in LOCAL]
    if not classes: return None
    # two classes of one moc unit: the order of their metaObject()
    order = []; todo = sorted(classes, key=lambda c: (min([a for a, f in BY[c] if f['name'].endswith('10metaObjectEv')] or [0]), min([a for a, f in BY[c]] or [0])))
    while todo:
        c = next(c for c in todo if not any(b in todo for b, o in CI.get(c, {'bases': []})['bases'])); todo.remove(c); order.append(c)
    text = sum([body(c) + [''] for c in order], []); T = '\n'.join(text)
    inc, fwd, loc, use = set(), set(), set(), set()
    bases = {b for c in order for b, o in CI.get(c, {'bases': []})['bases']}
    code = re.sub(r'//.*', '', T)
    for w in sorted(set(re.findall(r'\b(?:Q|M|Dcp|Tp|Cellular|MeeGo)?[A-Z]\w+\b', code))):
        if w in order or re.match(r'Q_|[A-Z_0-9]+$', w) and w != 'SIM': continue
        val = w in bases or re.search(r'M_VIEW.*\b%s\b' % w, code) or re.search(r'(?<!::)\b%s\b(?! [*&]|::\w+\()' % w, code) and not re.search(r'const %s &' % w, code) or re.search(r'\b%s::' % w, code) or re.search(r'<[^<>]*\b%s\b[^<>*]*>' % w, code)
        if w in UNIT and w in CI or w in UNIT:
            if val and UNIT[w] != unit: loc.add(UNIT[w])
            elif UNIT[w] != unit: fwd.add(w)
        elif w in DEP:
            if val: loc.add(DEP[w])
            else: fwd.add(w)
        elif any(os.path.exists(x + '/' + w) for x in SYS):
            (inc if val or w.startswith('Q') and w in ('QString', 'QVariant', 'QModelIndex', 'QStringList', 'QDateTime', 'QDate', 'QTime', 'QObject') else fwd).add(w)
        elif w in OWN: loc.add(OWN[w])
        elif w in LIB: inc.add(LIB[w][0]); use |= set(LIB[w][1])
        elif w == 'Tp': inc.add('TelepathyQt4/PendingOperation')
        elif re.search(r'\b%s [*&]' % w, code) and not re.search(r'::%s\b' % w, code): fwd.add(w)
    g = re.sub(r'\W', '_', unit).upper() + '_H'
    o = ['#ifndef ' + g, '#define ' + g, '', '// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.', '']
    o += ['#include <%s>' % x for x in sorted(inc)] + ['#include "%s.h"' % x for x in sorted(loc)] + ['']
    if use: o += ['using namespace %s;' % x for x in sorted(use)] + ['']
    fwd |= {c for i, c in enumerate(order) if re.search(r'\b%s\b' % c, '\n'.join(sum([body(x) for x in order[:i]], [])))}
    known = {c for c in fwd if c in UNIT or c in DEP} if NS else set()
    o += ['class %s;' % x for x in sorted(fwd - known)] + ([''] if fwd - known else [])
    if NS and any('%s::%s' % (NS, c) in RAW for c in order): o += ['namespace %s {' % NS, ''] + ['class %s;' % x for x in sorted(known)] + ([''] if known else []); text = text + ['}', '']
    elif NS: o += ['namespace %s { class %s; }' % (NS, x) for x in sorted(known)] + ([''] if known else [])
    os.makedirs(d, exist_ok=True)
    open(p, 'w').write('\n'.join(o + text + ['#endif']) + '\n')
    return p


os.makedirs('src', exist_ok=True); scopes()
H = collections.defaultdict(list)
for c, u in UNIT.items():
    if u: H[re.sub(r'^gen_(\w+)data$', r'\1', u)].append(c)
n = 0
for u, cs in sorted(H.items()):
    if only and u not in only: continue
    if cs == ['DcpAppletIf']: continue
    cs = [c for c in cs if c != 'DcpAppletIf']
    p = write(u, cs)
    if p: n += 1; print(p, ' '.join(cs))
print(n, 'headers')
