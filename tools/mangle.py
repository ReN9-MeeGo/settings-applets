#!/usr/bin/env python3
"""Small Itanium C++ ABI helpers: mangle the type strings moc and Q_FUNC_INFO print,
move a mangled member name to another class, and demangle in batches via c++filt."""
import re
import subprocess

BUILTIN = {
    'void': 'v', 'bool': 'b', 'char': 'c', 'signed char': 'a', 'unsigned char': 'h',
    'uchar': 'h', 'short': 's', 'unsigned short': 't', 'ushort': 't', 'int': 'i',
    'unsigned int': 'j', 'unsigned': 'j', 'uint': 'j', 'long': 'l', 'unsigned long': 'm',
    'ulong': 'm', 'long long': 'x', 'unsigned long long': 'y', 'qint64': 'x',
    'quint64': 'y', 'qlonglong': 'x', 'qulonglong': 'y', 'float': 'f', 'double': 'd',
    'qreal': 'f', 'qint32': 'i', 'quint32': 'j', 'qint16': 's', 'quint16': 't',
    'qint8': 'a', 'quint8': 'h', 'wchar_t': 'w', 'long double': 'e',
}
_WORDS = {'unsigned', 'signed', 'long', 'short', 'int', 'char', 'double'}

_cache = {}


def demangle(names):
    """c++filt a list of names (cached); returns a list."""
    todo = [n for n in set(names) if n not in _cache]
    if todo:
        out = subprocess.run(['c++filt'], input='\n'.join(todo) + '\n', capture_output=True,
                             text=True).stdout.split('\n')
        for n, d in zip(todo, out):
            _cache[n] = d
    return [_cache[n] for n in names]


def dm(name):
    return demangle([name])[0]


# ---- type strings -> mangled ----------------------------------------------------------

def _tokens(s):
    return re.findall(r'::|[A-Za-z_]\w*|[<>,*&()]', s)


class _P:
    def __init__(self, s):
        self.t = _tokens(s)
        self.i = 0

    def peek(self):
        return self.t[self.i] if self.i < len(self.t) else None

    def take(self):
        self.i += 1
        return self.t[self.i - 1]

    def type(self):
        const = False
        if self.peek() == 'const':
            self.take()
            const = True
        if self.peek() in _WORDS:
            w = []
            while self.peek() in _WORDS:
                w.append(self.take())
            node = ('b', BUILTIN[' '.join(w)])
        else:
            comps = [self.comp()]
            while self.peek() == '::':
                self.take()
                comps.append(self.comp())
            if len(comps) == 1 and comps[0][1] is None and comps[0][0] in BUILTIN:
                node = ('b', BUILTIN[comps[0][0]])
            else:
                node = ('n', tuple(comps))
        if self.peek() == 'const':
            self.take()
            const = True
        if const:
            node = ('K', node)
        while self.peek() in ('*', '&'):
            node = ('P' if self.take() == '*' else 'R', node)
            if self.peek() == 'const':
                self.take()
                node = ('K', node)
        return node

    def comp(self):
        name = self.take()
        args = None
        if self.peek() == '<':
            self.take()
            args = [self.type()]
            while self.peek() == ',':
                self.take()
                args.append(self.type())
            assert self.take() == '>'
            args = tuple(args)
        return (name, args)


def parse_type(s):
    p = _P(s)
    t = p.type()
    assert p.peek() is None, s
    return t


def _seq(i):
    if i < 0:
        raise ValueError(i)
    if i == 0:
        return 'S_'
    i -= 1
    d = ''
    digits = '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ'
    while True:
        d = digits[i % 36] + d
        i //= 36
        if not i:
            break
    return 'S%s_' % d


class Mangler:
    def __init__(self):
        self.subs = []

    def _sub(self, key):
        return _seq(self.subs.index(key)) if key in self.subs else None

    def type(self, node):
        if node[0] == 'b':
            return node[1]
        s = self._sub(node)
        if s:
            return s
        if node[0] == 'n':
            return self.name(node[1])
        out = node[0] + self.type(node[1])
        self.subs.append(node)
        return out

    def _comp(self, prefix, c):
        out = '%d%s' % (len(c[0]), c[0])
        if c[1] is not None:
            self.subs.append(('n', prefix + ((c[0], None),)))
            out += 'I' + ''.join(self.type(a) for a in c[1]) + 'E'
        self.subs.append(('n', prefix + (c,)))
        return out

    def prefix(self, comps):
        """Mangled pieces of a qualified name (no N/E); returns (string, ncomps_emitted)."""
        comps = tuple(comps)
        start = 0
        out = ''
        for k in range(len(comps), 0, -1):
            s = self._sub(('n', comps[:k]))
            if s:
                out, start = s, k
                break
        for k in range(start, len(comps)):
            out += self._comp(comps[:k], comps[k])
        return out, len(comps) - start, start

    def name(self, comps):
        s, emitted, reused = self.prefix(comps)
        if len(comps) > 1 and emitted:
            return 'N' + s + 'E'
        return s


def mangle_method(cls, method, params, const=False):
    """cls: qualified class string, method: identifier, params: list of type strings."""
    m = Mangler()
    ccomps = parse_type(cls)[1]
    s, _, _ = m.prefix(ccomps)
    out = '_ZN' + ('K' if const else '') + s + '%d%s' % (len(method), method) + 'E'
    ps = [parse_type(p) for p in params if p and p != 'void']
    if not ps:
        return out + 'v'
    return out + ''.join(m.type(p) for p in ps)


def split_params(s):
    """'QUrl,QMap<int,QString>' -> ['QUrl', 'QMap<int,QString>']"""
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch == ',' and depth == 0:
            out.append(cur.strip())
            cur = ''
            continue
        depth += ch == '<'
        depth -= ch == '>'
        cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


# ---- move a mangled member function to another class ----------------------------------

_OPEN = set('NIFX')


def _skip_name(s, i):
    """Index after one <unqualified-name> (+ template args) starting at s[i]."""
    if s[i] == 'L' and s[i + 1].isdigit():      # static function of a namespace
        i += 1
    if s[i].isdigit():
        j = i
        while s[j].isdigit():
            j += 1
        i = j + int(s[i:j])
    elif s[i] in 'CD' and i + 1 < len(s) and s[i + 1].isdigit():
        i += 2
    elif s[i] == 'S':
        j = s.index('_', i) if s[i + 1] != 't' else i + 1
        i = j + 1
    elif s.startswith('cv', i):
        i = _skip_type(s, i + 2)
    else:
        i += 2          # operator name
    if i < len(s) and s[i] == 'I':
        i = _skip_args(s, i)
    return i


def _skip_args(s, i):
    depth = 0
    while True:
        c = s[i]
        if c.isdigit():
            j = i
            while s[j].isdigit():
                j += 1
            i = j + int(s[i:j])
            continue
        if c == 'L' and s[i + 1].islower():
            i = s.index('E', i) + 1
            continue
        if c == 'S':
            m = re.match(r'S[0-9A-Z]*_', s[i:])
            i += m.end() if m else 2
            continue
        if c in _OPEN:
            depth += 1
        elif c == 'E':
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1


def _skip_type(s, i):
    # good enough for conversion operators
    while s[i] in 'PRKV':
        i += 1
    if s[i] in 'N':
        return _skip_args(s, i)
    if s[i].isdigit():
        return _skip_name(s, i)
    return i + 1


def split_member(name):
    """'_ZNK7QObject10metaObjectEv' -> ('K', ['7QObject'], '10metaObject', 'v')"""
    if not name.startswith('_ZN'):
        return None
    i = 3
    cv = ''
    while name[i] in 'rVK':
        cv += name[i]
        i += 1
    comps = []
    while name[i] != 'E':
        j = _skip_name(name, i)
        comps.append(name[i:j])
        i = j
    return cv, comps[:-1], comps[-1], name[i + 1:]


def _subst_tokens(s):
    """Yield (start, end, index) of every S<seq>_ in a mangled tail."""
    i = 0
    while i < len(s):
        c = s[i]
        if c.isdigit():
            j = i
            while s[j].isdigit():
                j += 1
            i = j + int(s[i:j])
            continue
        if c == 'L' and i + 1 < len(s) and s[i + 1].islower():
            i = s.index('E', i) + 1
            continue
        if c == 'S' and i + 1 < len(s):
            m = re.match(r'S([0-9A-Z]*)_', s[i:])
            if m:
                q = m.group(1)
                idx = 0 if q == '' else int(q, 36) + 1
                yield i, i + m.end(), idx
                i += m.end()
                continue
            i += 2      # St, Sa, Ss, ...
            continue
        i += 1


def _shift(tail, nold, delta, old=None):
    """Renumber substitutions after the class prefix changed size. With old (the old
    prefix components), references to the old class are spelled out instead."""
    out, last = '', 0
    for a, b, idx in _subst_tokens(tail):
        if idx >= nold:
            rep = _seq(idx + delta)
        elif old is not None:
            rep = ''.join(old[:idx + 1])
        else:
            rep = _seq(idx + delta)
        out += tail[last:a] + rep
        last = b
    return out + tail[last:]


def class_comps(cname):
    """'11MediaWidget' / 'N12WorkerThread10SaveAsTaskE' -> component list."""
    if cname.startswith('N') and cname.endswith('E'):
        s, i, out = cname[1:-1], 0, []
        while i < len(s):
            j = _skip_name(s, i)
            out.append(s[i:j])
            i = j
        return out
    return [cname]


def class_demangled(cname):
    return dm('_ZTS' + cname).replace('typeinfo name for ', '')


def rehome(name, new_cname):
    try:
        return _rehome(name, new_cname)
    except (IndexError, ValueError):
        return None, False


def _rehome(name, new_cname):
    """Re-qualify a member function name to class new_cname. Returns (name, ok) where ok
    means c++filt confirms the result reads as the old signature under the new class."""
    sp = split_member(name)
    if not sp or not sp[1]:
        return None, False
    cv, old, meth, tail = sp
    new = class_comps(new_cname)
    old_q = class_demangled(old[0] if len(old) == 1 else 'N' + ''.join(old) + 'E')
    new_q = class_demangled(new_cname)
    base = dm(name)
    if not base.startswith(old_q + '::'):
        return None, False
    rest = base[len(old_q):]
    if meth.startswith('D') or meth.startswith('C'):
        # destructor/constructor names carry the class' own name
        ob, nb = old_q.split('<')[0].split('::')[-1], new_q.split('<')[0].split('::')[-1]
        rest = rest.replace('::~' + ob + '(', '::~' + nb + '(', 1).replace('::' + ob + '(', '::' + nb + '(', 1)
    want = new_q + rest
    cands = []
    for spell in (None, old):
        for delta in [len(new) - len(old)] + list(range(-4, 10)):
            try:
                cand = '_ZN' + cv + ''.join(new) + meth + 'E' + _shift(tail, len(old), delta, spell)
            except ValueError:
                continue
            if cand not in cands:
                cands.append(cand)
    if not cands:
        return None, False
    got = demangle(cands)
    for c, g in zip(cands, got):
        if g == want:
            return c, True
    return cands[0], False


if __name__ == '__main__':
    print(mangle_method('GalleryFullScreenPage', 'itemSaved', ['const QUrl&', 'const QUrl&']))
    print(mangle_method('GalleryGridPage', 'multiSelectionDone', ['QList<QUrl>']))
    print(rehome('_ZN7QObject5eventEP6QEvent', '11MediaWidget'))
    print(rehome('_ZNK7QObject10metaObjectEv', '14QFutureWatcherIbE'))
    print(rehome('_ZN7QObjectD1Ev', 'N12WorkerThread10SaveAsTaskE'))
    print(rehome('_ZN18QAbstractItemModel11setItemDataERK11QModelIndexRK4QMapIi8QVariantE', '14QFutureWatcherIbE'))
