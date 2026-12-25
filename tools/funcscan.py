#!/usr/bin/env python3
"""Find, name and attribute every function in the original .so's .text.

Function starts: exports, .ARM.exidx, bl targets, tail-call b targets, code pointers in
data (vtables, moc, init_array; prelinked absolute values) and GOTOFF literals, then
recursive descent per function; leftover non-padding code becomes a function too.
Names: dynsym, vtable slots re-homed from the base class' vtable in its own library,
non-virtual thunks, staticMetaObject owners, signals (QMetaObject::activate index +
moc stringdata), qt_metacall case calls, Q_FUNC_INFO strings.
Classes: the above, then callers, then neighbours in .text.

Usage: funcscan.py <orig.so> [ghidra_funcs.txt]
Writes data/funcinfo.json, data/classinfo.json, data/static_names.json."""
import collections
import glob
import json
import os
import re
import struct
import sys

import capstone
from capstone import arm as A

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from gen_target import Elf, PLT_HEADER, PLT_ENTRY, R_ARM_ABS32, R_ARM_RELATIVE, exec_words, movpairs  # noqa
import mangle  # noqa

BASELIB_DIRS = [os.path.expanduser('~/MeeGo/pr13-baselibs/usr/lib'),
                os.path.expanduser('~/MeeGo/pr13-baselibs/lib'),
                os.path.expanduser('~/QtSDK/Madde/sysroots/harmattan_sysroot_10.2011.34-1_slim/usr/lib')]
NORETURN = {'__cxa_throw', '__cxa_rethrow', '_Unwind_Resume', 'abort', 'exit', '_exit',
            '__stack_chk_fail', '__cxa_bad_cast', '__cxa_bad_typeid', '_ZSt9terminatev',
            '__cxa_call_unexpected', '_Z6qFatalPKcz', '__cxa_end_cleanup'}
PAD = {0, 0xe320f000, 0xe1a00000}
# Slots of classes whose vtable no base library exports (inline/abstract in headers),
# written as members of some class and re-homed.
KNOWN_SLOTS = [
    (r'^QRunnable$', ['_ZN9QRunnable3runEv', '_ZN9QRunnableD1Ev', '_ZN9QRunnableD0Ev']),
    (r'^MCellCreator$', ['_ZN12MCellCreatorD1Ev', '_ZN12MCellCreatorD0Ev',
                         '_ZNK12MCellCreator10createCellERK11QModelIndexR14MWidgetRecycler',
                         '_ZNK12MCellCreator10updateCellERK11QModelIndexP7MWidget',
                         '_ZNK12MCellCreator8cellSizeEv']),
    (r'^QFutureWatcher<', [None] * 12 + ['_ZNK18QFutureWatcherBase15futureInterfaceEv',
                                         '_ZN18QFutureWatcherBase15futureInterfaceEv']),
    (r'^MWidgetNullCreator<', ['_ZN18MWidgetCreatorBaseD1Ev', '_ZN18MWidgetCreatorBaseD0Ev',
                               '_ZNK18MWidgetCreatorBase6createEv',
                               '_ZNK18MWidgetCreatorBase10metaObjectEv']),
    # from the 2011 SDK header; slots 9-12 are newer and unknown
    (r'^GalleryEditUiProvider$', [mangle.mangle_method('GalleryEditUiProvider', m, p, c) for m, p, c in [
        ('convertScreenCoordToImageCoord', ['const QPoint&'], True),
        ('fullImageSize', [], True), ('imageArea', [], True), ('zoomFactor', [], True),
        ('viewPortOffset', [], True), ('forceScreenRepaint', [], False),
        ('runEditFilter', ['const QString&',
                           'const QHash<QuillImageFilter::QuillFilterOption,QVariant>&', 'bool'], False),
        ('editPluginCount', [], True), ('extensionOperation', ['int', 'const QVariant&'], False)]]),
    (r'^QtConcurrent::RunFunctionTaskBase<', ['_ZN9QRunnableD1Ev', '_ZN9QRunnableD0Ev',
                                              '_ZN9QRunnable3runEv', '_ZN9QRunnable10runFunctorEv']),
]
ACTIVATE = '_ZN11QMetaObject8activateEP7QObjectPKS_iPPv'
TI_KINDS = {'_ZTVN10__cxxabiv117__class_type_infoE': 'class',
            '_ZTVN10__cxxabiv120__si_class_type_infoE': 'si',
            '_ZTVN10__cxxabiv121__vmi_class_type_infoE': 'vmi'}


class Insn:
    __slots__ = ('id', 'cc', 'mn', 'ops', 'rd', 'wr', 'dbl')


def decode_all(elf, lo, hi):
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
    md.detail = True
    code = elf.read(lo, hi - lo)
    out = {}
    o = 0
    while o < len(code):
        last = None
        for i in md.disasm(code[o:], lo + o):
            x = Insn()
            x.id, x.cc, x.mn = i.id, i.cc, i.mnemonic
            x.dbl = (i.mnemonic.startswith('vldr') and i.op_str.startswith('d')) or i.mnemonic.startswith('ldrd')
            ops = []
            for op in i.operands:
                if op.type == A.ARM_OP_REG:
                    ops.append(('r', op.reg, op.shift.type, op.shift.value))
                elif op.type == A.ARM_OP_IMM:
                    ops.append(('i', op.imm))
                elif op.type == A.ARM_OP_MEM:
                    ops.append(('m', op.mem.base, op.mem.index, op.mem.disp))
                else:
                    ops.append(('?',))
            x.ops = ops
            r, w = i.regs_access()
            x.rd, x.wr = frozenset(r), frozenset(w)
            out[i.address] = x
            last = i.address
        o = (last - lo + 8) if last is not None else o + 4
    return out


class Target:
    def __init__(self, path):
        self.elf = e = Elf(path)
        self.text = t = e.by_name['.text']
        self.lo, self.hi = t['addr'], t['addr'] + t['size']
        self.got = e.by_name['.got']['addr']
        self.dsyms = e.dynsyms()
        plt = e.by_name['.plt']
        self.plt_name = {}
        for k, (_, symi, _) in enumerate(e.rels('.rel.plt')):
            self.plt_name[plt['addr'] + PLT_HEADER + k * PLT_ENTRY] = self.dsyms[symi]['name']
        self.rel = {}      # location -> (symname or None, type, value)
        for off, symi, typ, add in e.relas('.rel.dyn'):
            self.rel[off] = (self.dsyms[symi]['name'] if symi else None, typ, self.word(off))
        if e.exec:
            words, self.copy = exec_words(e)
            self.rel = {}
            for loc, (sym, val) in words.items():
                self.rel[loc] = (sym, R_ARM_ABS32 if sym else R_ARM_RELATIVE, val)
        self.ins = decode_all(e, self.lo, self.hi)
        self.lpads = landing_pads(self)

    def word(self, a):
        b = self.elf.read(a, 4)
        return struct.unpack('<I', b)[0] if b else None

    def cstr(self, a):
        b = self.elf.read(a, 512)
        return b.split(b'\0')[0].decode('latin-1') if b else None

    def in_text(self, a):
        return self.lo <= a < self.hi

    def sec(self, a):
        s = self.elf.section_of(a)
        return s['name'] if s else None


# ---- function discovery ----------------------------------------------------------------

def exidx_starts(T):
    x = T.elf.by_name['.ARM.exidx']
    out = set()
    for k in range(x['size'] // 8):
        a, = struct.unpack_from('<I', T.elf.data, x['offset'] + 8 * k)
        v = a & 0x7fffffff
        if v & 0x40000000:
            v -= 0x80000000
        s = (x['addr'] + 8 * k + v) & 0xffffffff
        if T.in_text(s):
            out.add(s)
    return out


def prel31(T, a):
    v = T.word(a) & 0x7fffffff
    if v & 0x40000000:
        v -= 0x80000000
    return (a + v) & 0xffffffff


def uleb(b, i):
    r = sh = 0
    while True:
        c = b[i]
        i += 1
        r |= (c & 0x7f) << sh
        sh += 7
        if not c & 0x80:
            return r, i


def landing_pads(T):
    """function start -> landing pad addresses, from the LSDAs in .ARM.extab."""
    x = T.elf.by_name['.ARM.exidx']
    out = collections.defaultdict(set)
    for k in range(x['size'] // 8):
        ent = x['addr'] + 8 * k
        fn = prel31(T, ent)
        w = T.word(ent + 4)
        if w == 1 or w & 0x80000000:
            continue
        e = prel31(T, ent + 4)
        h = T.word(e)
        if h & 0x80000000:
            continue        # compact model, no LSDA
        n = T.word(e + 4) >> 24
        lsda = e + 8 + 4 * n
        b = T.elf.read(lsda, 8192)
        if not b:
            continue
        try:
            i = 0
            lpenc = b[i]; i += 1
            if lpenc != 0xff:
                continue
            tenc = b[i]; i += 1
            if tenc != 0xff:
                _, i = uleb(b, i)
            csenc = b[i]; i += 1
            if csenc != 0x01:
                continue
            ln, i = uleb(b, i)
            end = i + ln
            while i < end:
                _, i = uleb(b, i)
                _, i = uleb(b, i)
                lp, i = uleb(b, i)
                _, i = uleb(b, i)
                if lp:
                    out[fn].add(fn + lp)
        except IndexError:
            pass
    return out


def jump_table(T, a):
    """Entries of a gcc 'addls pc, pc, rX, lsl #2' table at a, or None."""
    i = T.ins[a]
    if i.mn != 'addls' or len(i.ops) != 3 or i.ops[0][:2] != ('r', A.ARM_REG_PC) \
            or i.ops[1][:2] != ('r', A.ARM_REG_PC):
        return None
    reg = i.ops[2][1]
    for b in range(a - 4, a - 40, -4):
        j = T.ins.get(b)
        if j and j.mn == 'cmp' and j.ops[0][:2] == ('r', reg) and j.ops[1][0] == 'i':
            return [a + 8 + 4 * k for k in range(j.ops[1][1] + 1)]
    return None


def word_table(T, a):
    """(table address, entries) of a non-PIC 'ldrls pc, [pc, rX, lsl #2]' at a, or None."""
    i = T.ins.get(a)
    if i is None or i.mn != 'ldrls' or i.ops[0][:2] != ('r', A.ARM_REG_PC) or i.ops[1][0] != 'm' \
            or i.ops[1][1] != A.ARM_REG_PC or not i.ops[1][2]:
        return None
    for b in range(a - 4, a - 40, -4):
        j = T.ins.get(b)
        if j and j.mn == 'cmp' and j.ops[0][:2] == ('r', i.ops[1][2]) and j.ops[1][0] == 'i':
            return a + 8, [T.word(a + 8 + 4 * k) for k in range(j.ops[1][1] + 1)]
    return None


def explore(T, start, limit, known):
    """Recursive descent from start; stays below limit. Returns dict with code, lits,
    calls, tails (branches out), gotoff (literal targets got+v)."""
    code, lits = set(), set()
    calls, tails, gotoff = set(), set(), {}
    work = [start] + sorted(T.lpads.get(start, ()))
    while work:
        a = work.pop()
        while start <= a < limit and a not in code and a not in lits:
            i = T.ins.get(a)
            if i is None:
                break
            code.add(a)
            wt = word_table(T, a) if T.elf.exec else None
            if wt:
                lits.update(range(wt[0], wt[0] + 4 * len(wt[1]), 4))
                work.extend(wt[1])
                a += 4
                continue
            for op in i.ops:
                if op[0] == 'm' and op[1] == A.ARM_REG_PC:
                    t = a + 8 + op[3]
                    n = 8 if i.dbl else 4
                    for x in range(t, t + n, 4):
                        lits.add(x)
                        code.discard(x)
                    if i.mn.startswith('ldr') and n == 4:
                        v = T.word(t)
                        if v is not None:
                            gotoff[t] = (T.got + v) & 0xffffffff
            if i.id in (A.ARM_INS_BL, A.ARM_INS_BLX) and i.ops and i.ops[0][0] == 'i':
                t = i.ops[0][1]
                calls.add(t)
                if T.plt_name.get(t) in NORETURN and i.cc == A.ARM_CC_AL:
                    break
                a += 4
                continue
            if i.id == A.ARM_INS_B and i.ops and i.ops[0][0] == 'i':
                t = i.ops[0][1]
                if t in T.plt_name or (t in known and t != start) or not (start <= t < limit):
                    tails.add(t)
                else:
                    work.append(t)
                if i.cc == A.ARM_CC_AL:
                    break
                a += 4
                continue
            if A.ARM_REG_PC in i.wr and i.id != A.ARM_INS_BLX:
                jt = jump_table(T, a)
                if jt:
                    work.extend(jt)
                    a += 4
                    continue
                if i.cc == A.ARM_CC_AL:
                    break
            a += 4
    if T.elf.exec:
        end = max(code | {start}) + 4
        gotoff = {a: v for a, _, v in movpairs(T.elf, start, end, lits)}
        gotoff.update((a, T.word(a)) for a in lits if T.word(a) and T.word(a) >= T.hi)
    return dict(code=code, lits=lits, calls=calls, tails=tails, gotoff=gotoff)


def find_functions(T):
    starts = {}
    for s in T.dsyms:
        if s['type'] == 2 and s['shndx'] and T.in_text(s['value']):
            starts.setdefault(s['value'], set()).add('export')
    for a in exidx_starts(T):
        starts.setdefault(a, set()).add('exidx')
    starts.setdefault(T.lo, set()).add('text-start')     # crti's call_gmon_start
    datap = {}
    cases = set()
    if T.elf.exec:
        for a in range(T.lo, T.hi, 4):
            cases.update((word_table(T, a) or (0, ()))[1])
    for loc, (sym, typ, val) in T.rel.items():
        if val is not None and T.in_text(val) and val not in cases and (not T.elf.exec or val % 4 == 0 and T.word(val) >> 28 == 14):
            starts.setdefault(val, set()).add('dataptr')
            datap.setdefault(val, []).append(loc)
    # crtstuff before the first 16-aligned function is not ours, but keep it as functions
    for it in range(20):
        known = sorted(starts)
        info = {}
        new = {}
        for k, a in enumerate(known):
            lim = known[k + 1] if k + 1 < len(known) else T.hi
            r = explore(T, a, lim, starts)
            info[a] = r
            for t in r['calls']:
                if T.in_text(t) and t not in starts:
                    new.setdefault(t, set()).add('bl')
            for t in r['tails']:
                if T.in_text(t) and t not in starts:
                    new.setdefault(t, set()).add('tail')
            for lit, t in r['gotoff'].items():
                if T.in_text(t) and t not in cases and t % (4 if T.elf.exec else 16) == 0 and t not in starts and T.word(t) >> 28 == 14:
                    new.setdefault(t, set()).add('gotoff')
            # leftover code after the explored extent
            ext = max(r['code'] | r['lits'] | {a}) + 4
            g = ext
            while g < lim and T.word(g) in PAD:
                g += 4
            if g < lim:
                new.setdefault(g, set()).add('gap')
        # a start inside another function's explored code is a misdetection (except export)
        for t in list(new):
            if 'gap' not in new[t] and any(t in r['code'] and t != a for a, r in info.items()
                                           if a < t < a + 0x4000):
                del new[t]
        if not new:
            break
        for t, ev in new.items():
            starts.setdefault(t, set()).update(ev)
    return starts, info, datap


# ---- base libraries -------------------------------------------------------------------

class BaseLibs:
    """Index of _ZTV/_ZTI symbols over the base libraries (first dir wins)."""

    def __init__(self, dirs):
        self.vt = {}       # mangled class -> (path, value, size)
        self.ti = {}       # mangled class -> (path, typeinfo address)
        self.libs = {}
        self.dirs = list(dirs)
        self._index(self.dirs.pop(0))

    def _index(self, d):
        if True:
            for p in sorted(glob.glob(os.path.join(d, '*.so*'))):
                if os.path.islink(p) or not os.path.isfile(p):
                    continue
                try:
                    e = Elf(p)
                    syms = e.dynsyms()
                except Exception:
                    continue
                for s in syms:
                    if s['name'].startswith('_ZTV') and s['shndx'] and s['size']:
                        self.vt.setdefault(s['name'][4:], (p, s['value'], s['size']))
                    elif s['name'].startswith('_ZTI') and s['shndx']:
                        self.ti.setdefault(s['name'][4:], (p, s['value']))

    _slots = {}

    def lib(self, p):
        if p not in self.libs:
            e = Elf(p)
            syms = e.dynsyms() + e.symtab()
            byaddr = {}
            for s in syms:
                if s['type'] == 2 and s['shndx'] and s['value']:
                    byaddr.setdefault(s['value'], s['name'])
            rel = {}
            for sec in ('.rel.dyn', '.rela.dyn'):
                if sec in e.by_name:
                    for off, symi, typ, add in e.relas(sec):
                        rel[off] = (syms[symi]['name'] if symi else None, typ)
            self.libs[p] = (e, byaddr, rel)
        return self.libs[p]

    def groups(self, cname):
        """[(offset_to_top, [slot names or None])] of a base library vtable."""
        if cname in self._slots:
            return self._slots[cname]
        while cname not in self.vt and self.dirs:
            self._index(self.dirs.pop(0))   # fall back to the next directory
        if cname not in self.vt:
            self._slots[cname] = None
            return None
        p, va, size = self.vt[cname]
        e, byaddr, rel = self.lib(p)
        words = [struct.unpack('<I', e.read(va + 4 * k, 4))[0] for k in range(size // 4)]
        out = []
        k = 0
        while k + 1 < len(words):
            off = struct.unpack('<i', struct.pack('<I', words[k]))[0]
            k += 2
            slots = []
            while k < len(words):
                loc = va + 4 * k
                r = rel.get(loc)
                if r is None:
                    break   # next offset-to-top
                nm = r[0] if r[0] else byaddr.get(words[k])
                if nm and nm.startswith('_ZTI'):
                    break
                slots.append(None if nm in (None, '__cxa_pure_virtual') else nm)
                k += 1
            out.append((off, slots))
        self._slots[cname] = out
        if out and None in out[0][1]:
            self._fill_pure(cname, out[0][1])
        return out

    def primary_base(self, cname):
        if cname not in self.ti:
            return None
        p, ta = self.ti[cname]
        e, byaddr, rel = self.lib(p)
        kind = rel.get(ta, (None,))[0] or ''
        loc = ta + 8 if 'si_class' in kind else ta + 16 if 'vmi_class' in kind else None
        if loc is None:
            return None
        if 'vmi_class' in kind and struct.unpack('<I', e.read(ta + 20, 4))[0] >> 8:
            return None
        r = rel.get(loc)
        return r[0][4:] if r and r[0] and r[0].startswith('_ZTI') else None

    def _fill_pure(self, cname, slots):
        # name pure slots from any subclass (same libraries) that implements them
        for y in list(self.vt):
            if self.vt[y][0] != self.vt[cname][0] and 'QtGui' not in self.vt[y][0]:
                continue
            b, n = y, 0
            while b and b != cname and n < 12:
                b, n = self.primary_base(b), n + 1
            if b != cname or y == cname:
                continue
            g = self.groups(y)
            if not g:
                continue
            for k, nm in enumerate(slots):
                if nm is None and k < len(g[0][1]) and g[0][1][k]:
                    r, ok = mangle.rehome(g[0][1][k], cname)
                    if ok:
                        slots[k] = r
            if None not in slots[3:]:
                break


def strip_thunk(n):
    m = re.match(r'_ZThn(\d+)_(.*)', n or '')
    return ('_Z' + m.group(2), int(m.group(1))) if m else (n, 0)


# ---- RTTI and vtables in the target ----------------------------------------------------

def parse_rtti(T):
    """typeinfo address -> dict(cname, kind, bases=[(base key, offset)])."""
    tis = {}
    for loc, (sym, typ, val) in T.rel.items():
        if sym in TI_KINDS:
            kind = TI_KINDS[sym]
            nsym = T.rel.get(loc + 4, (None,))[0]
            # the name of an exported/weak typeinfo is reached through its symbol
            name = nsym[4:] if nsym and nsym.startswith('_ZTS') else T.cstr(T.word(loc + 4))
            d = dict(cname=name, kind=kind, bases=[], addr=loc)
            if kind == 'si':
                d['bases'] = [(ti_key(T, loc + 8), 0)]
                d['size'] = 12
            elif kind == 'vmi':
                n = T.word(loc + 12)
                for k in range(n):
                    of = struct.unpack('<i', T.elf.read(loc + 20 + 8 * k, 4))[0]
                    d['bases'].append((ti_key(T, loc + 16 + 8 * k), of >> 8))
                d['size'] = 16 + 8 * n
            else:
                d['size'] = 8
            tis[loc] = d
    return tis


def ti_key(T, loc):
    """Class mangled name of the typeinfo pointer stored at loc."""
    sym, typ, val = T.rel.get(loc, (None, None, None))
    if sym and sym.startswith('_ZTI'):
        return sym[4:]
    v = T.word(loc)
    name_ptr = T.word(v + 4)
    return T.cstr(name_ptr)


def parse_vtables(T, tis):
    inside = set()
    for a, d in tis.items():
        inside.update(range(a, a + d['size'], 4))
    vts = collections.defaultdict(list)   # cname -> [(addr of slot 0, offset, [slot values])]
    ti_addr = {d['cname']: a for a, d in tis.items()}
    for loc in sorted(T.rel):
        if loc in inside:
            continue
        sym, typ, val = T.rel[loc]
        if sym and sym.startswith('_ZTI'):
            cname = sym[4:]
        elif val in tis:
            cname = tis[val]['cname']
        else:
            continue
        if (loc - 4) in T.rel:
            continue
        off = struct.unpack('<i', T.elf.read(loc - 4, 4))[0]
        if off > 0 or off < -0x10000:
            continue
        slots = []
        a = loc + 4
        while a in T.rel and a not in inside:
            s2, t2, v2 = T.rel[a]
            if (s2 and s2.startswith('_ZTI')) or v2 in tis or s2 in TI_KINDS:
                break
            if T.elf.exec and not (T.in_text(v2) and (v2 in T.fstart) or s2 and T.sec(v2) == '.plt'):
                break
            slots.append((a, s2, v2))
            a += 4
        vts[cname].append(dict(addr=loc - 4, offset=off, slots=slots))
    return vts, ti_addr


# ---- moc --------------------------------------------------------------------------------

def find_metaobjects(T):
    """staticMetaObject records in .data.rel.ro: {superdata, stringdata, data, extra}."""
    s = T.elf.by_name['.rodata' if T.elf.exec else '.data.rel.ro']
    ro = T.elf.by_name['.rodata']
    out = {}
    for a in range(s['addr'], s['addr'] + s['size'] - 12, 4):
        sd, dd = T.word(a + 4), T.word(a + 8)
        if not (ro['addr'] <= sd < ro['addr'] + ro['size'] and ro['addr'] <= dd < ro['addr'] + ro['size']):
            continue
        if (a + 4) not in T.rel or (a + 8) not in T.rel or a not in T.rel:
            continue
        if T.word(dd) not in (4, 5, 6):
            continue
        d = lambda k: T.word(dd + 4 * k)
        cls = T.cstr(sd + d(1))
        if not cls or not re.match(r'^[A-Za-z_][\w:]*$', cls):
            continue
        meth = []
        for k in range(d(4)):
            sig, par, ty, tag, fl = (d(d(5) + 5 * k + j) for j in range(5))
            meth.append(dict(sig=T.cstr(sd + sig), type=T.cstr(sd + ty), flags=fl))
        sup = T.rel[a][0] or ('local:%x' % T.word(a))
        out[a] = dict(cls=cls, stringdata=sd, data=dd, methods=meth, superdata=sup,
                      nsignals=sum(1 for m in meth if m['flags'] & 0x0c == 0x04))
    return out


TYPEDEFS = {'QVariantList': 'QList<QVariant>', 'QVariantMap': 'QMap<QString,QVariant>',
            'QVariantHash': 'QHash<QString,QVariant>', 'QModelIndexList': 'QList<QModelIndex>'}


def param_type(t):
    """moc-normalized parameter type -> (C++ type string, certain)."""
    t = re.sub(r'\b(%s)\b' % '|'.join(TYPEDEFS), lambda m: TYPEDEFS[m.group(1)], t)
    pt = mangle.parse_type(t)
    if pt[0] == 'b' or pt[0] in ('P', 'R'):
        return t, True
    comps = pt[1] if pt[0] == 'n' else None
    if comps and len(comps) > 1 and comps[-1][1] is None and comps[0][0] in ('Qt', 'M', 'QVariant', 'QMetaObject') or \
            (comps and len(comps) > 1 and comps[-1][0][:1].isupper() and comps[-1][0] not in CLASSNAMES):
        return t, False      # enum by value, probably
    return 'const %s&' % t, False


CLASSNAMES = set()


def mangle_moc(cls, sig, const=False):
    m = re.match(r'^([\w]+)\((.*)\)$', sig)
    params = mangle.split_params(m.group(2))
    certain = True
    tps = []
    for p in params:
        t, c = param_type(p)
        certain &= c
        tps.append(t)
    return mangle.mangle_method(cls, m.group(1), tps, const), certain


# ---- main --------------------------------------------------------------------------------

def main():
    so = sys.argv[1]
    T = Target(so)
    starts, info, datap = find_functions(T)
    addrs = sorted(starts)
    F = {}
    for k, a in enumerate(addrs):
        r = info.get(a) or explore(T, a, addrs[k + 1] if k + 1 < len(addrs) else T.hi, starts)
        info[a] = r
        end = max(r['code'] | r['lits'] | {a}) + 4
        F[a] = dict(addr=a, size=end - a, found=sorted(starts[a]), name=None, cls=None,
                    evidence=[], uncertain=False)
    exported = {}
    for s in T.dsyms:
        if s['type'] == 2 and s['shndx'] and T.in_text(s['value']):
            exported.setdefault(s['value'], []).append(s)
    for a, ss in exported.items():
        s = sorted(ss, key=lambda s: s['name'])[0]
        F[a]['name'] = s['name']
        F[a]['evidence'].append('export')
        F[a]['exported'] = True
        if s['size'] and s['size'] != F[a]['size']:
            F[a]['size_note'] = 'dynsym size %d, explored %d' % (s['size'], F[a]['size'])
            F[a]['size'] = s['size']

    def setname(a, name, ev, uncertain=False, force=False):
        f = F.get(a)
        if f is None or not name:
            return False
        if f['name'] and not force:
            if f['name'] != name and ev not in f['evidence']:
                f.setdefault('alt_names', []).append([name, ev])
            return False
        f['name'] = name
        f['evidence'].append(ev)
        f['uncertain'] = uncertain
        return True

    # hand-made names win over everything derived below
    mp = 'data/manual_names.json'
    manual = {int(k, 16): v for k, v in json.load(open(mp)).items()} if os.path.exists(mp) else {}
    for a, n in manual.items():
        if a in F and not F[a].get('exported'):
            setname(a, n, 'manual', force=True)

    # thunks: sub r0, r0, #N ; b target
    thunk = {}
    for a in addrs:
        i0, i1 = T.ins.get(a), T.ins.get(a + 4)
        if i0 and i1 and i0.mn in ('sub', 'add') and i0.ops[0][:2] == ('r', A.ARM_REG_R0) \
                and i0.ops[1][:2] == ('r', A.ARM_REG_R0) and i0.ops[2][0] == 'i' \
                and i1.id == A.ARM_INS_B and i1.cc == A.ARM_CC_AL:
            thunk[a] = (i0.ops[2][1] if i0.mn == 'sub' else -i0.ops[2][1], i1.ops[0][1])

    T.fstart = F
    # RTTI / vtables
    tis = parse_rtti(T)
    vts, ti_addr = parse_vtables(T, tis)
    classes = {}
    for a, d in tis.items():
        classes[d['cname']] = dict(cname=d['cname'], kind=d['kind'], bases=d['bases'],
                                   typeinfo=a)
    CLASSNAMES.update(mangle.class_demangled(c) for c in classes)
    BL = BaseLibs(BASELIB_DIRS)

    def demangled(c):
        return mangle.class_demangled(c)

    computed = {}   # cname -> [(offset, [names], [values])] as seen from that class

    def placeholder(cname, k):
        d = demangled(cname)
        for x, y in (('::', '__'), ('<', '_'), ('>', '_'), (',', '_'), ('*', 'P'), (' ', '')):
            d = d.replace(x, y)
        return '%s__vslot%d' % (d, k)

    def known_names(cname, n):
        d = demangled(cname)
        for pat, src in KNOWN_SLOTS:
            if re.match(pat, d):
                return [mangle.rehome(x, cname)[0] if x else None for x in src] + [None] * max(0, n - len(src))
        return None

    def calls_delete(a):
        return a in info and any(T.plt_name.get(t) == '_ZdlPv' for t in info[a]['calls'] | info[a]['tails'])

    def groups_of(cname, final):
        """Name the vtable slots of cname from its bases; final adds placeholders."""
        if cname in computed:
            return computed[cname]
        if cname not in classes:
            g = BL.groups(cname)
            computed[cname] = [(o, n, None) for o, n in g] if g else None
            return computed[cname]
        computed[cname] = None   # cycle guard
        c = classes[cname]
        expect = []          # (offset, names, values) from bases
        for bkey, boff in c['bases']:
            for go, names, vals in groups_of(bkey, final) or []:
                expect.append((go - boff, names, vals))
        out = []
        for g in sorted(vts.get(cname, []), key=lambda g: g['addr']):
            base_names = base_vals = None
            for eo, names, vals in expect:
                if eo == g['offset'] and names is not None:
                    base_names, base_vals = names, vals
                    break
            if g['offset'] == 0:
                kn = known_names(cname, len(g['slots']))
                if kn:
                    base_names = [b if b else kn[k] if k < len(kn) else None
                                  for k, b in enumerate((base_names or []) + [None] * (len(g['slots']) - len(base_names or [])))]
            names, vals = [], []
            for k, (loc, sym, val) in enumerate(g['slots']):
                vals.append(val)
                bn = base_names[k] if base_names and k < len(base_names) else None
                if base_vals and k < len(base_vals) and base_vals[k] == val:
                    names.append(bn)     # inherited, not overridden
                    continue
                if not T.in_text(val):
                    names.append(bn if sym == '__cxa_pure_virtual' else sym)
                    continue
                tgt, toff = val, 0
                if val in thunk:
                    toff, tgt = thunk[val]
                underlying = strip_thunk(bn)[0] if bn else None
                nn, ok = mangle.rehome(underlying, cname) if underlying and underlying.startswith('_Z') \
                    else (None, False)
                if nn:
                    setname(tgt, nn, 'vtable', not ok)
                elif final and tgt in F and not F[tgt]['name']:
                    prev = g['slots'][k - 1][2] if k else None
                    prev = thunk[prev][1] if prev in thunk else prev
                    if calls_delete(tgt) and prev in F and prev != tgt and \
                            (k <= 4 or prev in info[tgt]['calls'] | info[tgt]['tails']) and \
                            (not F[prev]['name'] or '__vslot' in F[prev]['name']):
                        # deleting destructor follows the complete-object one
                        cc = ''.join(mangle.class_comps(cname))
                        setname(prev, '_ZN%sD1Ev' % cc, 'vtable-dtor', True, force=True)
                        setname(tgt, '_ZN%sD0Ev' % cc, 'vtable-dtor', True)
                        nb = names.pop() if names and k else None
                        names.append(F[prev]['name'] if nb is not None else None)
                    else:
                        setname(tgt, placeholder(cname, k), 'vtable-new', True)
                if tgt in F and not F[tgt]['cls']:
                    F[tgt]['cls'] = cname
                nm = F[tgt]['name'] if tgt in F else None
                if toff and nm:
                    tn = '_ZThn%d_%s' % (toff, nm[2:]) if nm.startswith('_Z') else '%s_thunk%d' % (nm, toff)
                    setname(val, tn, 'vtable-thunk', F[tgt]['uncertain'])
                    F[val]['cls'] = F[val]['cls'] or cname
                    nm = tn
                names.append(nm)
            out.append((g['offset'], names, vals))
        computed[cname] = out
        return out

    def name_vtables(final):
        computed.clear()
        for _ in range(2):      # secondary-base thunks may name primary-only slots
            for cname in sorted(classes):
                groups_of(cname, final)
            computed.clear()
        for cname in sorted(classes):
            groups_of(cname, final)

    name_vtables(False)

    # moc
    mos = find_metaobjects(T)
    mo_by_addr = {a: m for a, m in mos.items()}
    for a, m in mos.items():
        CLASSNAMES.add(m['cls'])

    def gotoff_refs(fa):
        return set(info[fa]['gotoff'].values())

    plt_of = {}
    for fa in addrs:
        plt_of[fa] = {T.plt_name[t] for t in info[fa]['calls'] | info[fa]['tails'] if t in T.plt_name}

    signal_of = {}
    for fa in addrs:
        if ACTIVATE not in plt_of[fa]:
            continue
        refs = [m for m in gotoff_refs(fa) if m in mos]
        if len(refs) != 1:
            continue
        mo = mos[refs[0]]
        # index: last 'mov r2, #imm' before the activate call
        idx = None
        consts = {}
        f = F[fa]
        for b in range(fa, fa + f['size'], 4):
            i = T.ins.get(b)
            if i is None:
                continue
            if i.mn in ('mov', 'movw') and i.ops[0][0] == 'r' and i.ops[1][0] == 'i':
                consts[i.ops[0][1]] = i.ops[1][1]
            elif i.mn == 'mov' and i.ops[0][0] == 'r' and i.ops[1][0] == 'r' and i.ops[1][2] == 0:
                consts[i.ops[0][1]] = consts.get(i.ops[1][1])
            else:
                for r in i.wr:
                    consts.pop(r, None)
            idx = consts.get(A.ARM_REG_R2)
            if i.id in (A.ARM_INS_BL, A.ARM_INS_B) and i.ops[0][0] == 'i' and \
                    T.plt_name.get(i.ops[0][1]) == ACTIVATE:
                break
        sigs = [m for m in mo['methods'] if m['flags'] & 0x0c == 0x04]
        if idx is None or idx >= len(sigs):
            continue
        nm, certain = mangle_moc(mo['cls'], sigs[idx]['sig'])
        signal_of[fa] = (mo['cls'], sigs[idx]['sig'])
        setname(fa, nm, 'signal', not certain)
        F[fa]['cls'] = F[fa]['cls'] or mangle_cname(mo['cls'])
        F[fa]['signal'] = sigs[idx]['sig']

    # where each family's vtable/exported code sits; a moc case call far from it is an
    # out-of-line helper of an inlined slot, not the slot
    frange = {}
    for a in addrs:
        f = F[a]
        if f['cls'] and {'export', 'vtable', 'vtable-thunk'} & set(f['evidence']) and \
                not re.search(r'(metaObject|qt_metacast|qt_metacall)', f['name'] or ''):
            fm = family(f['cls'])
            lo, hi = frange.get(fm, (a, a))
            frange[fm] = (min(lo, a), max(hi, a))

    # qt_metacall: case k of the method switch calls method k (local index)
    for a, m in mos.items():
        cname = mangle_cname(m['cls'])
        mc = [fa for fa in addrs if F[fa]['name'] and F[fa]['name'].startswith(
            '_ZN' + ''.join(mangle.class_comps(cname)) + '11qt_metacallE')]
        if not mc:
            continue
        fa = mc[0]
        m['qt_metacall'] = fa
        for b in sorted(info[fa]['code']):
            jt = jump_table(T, b) if T.ins[b].mn == 'addls' else None
            if not jt:
                continue
            if len(jt) != len(m['methods']):
                continue
            for k, e in enumerate(jt):
                i = T.ins.get(e)
                if not i or i.id != A.ARM_INS_B:
                    continue
                # the case block must call exactly one function of ours (else the slot
                # was inlined and the call is something else)
                hits = []
                c = i.ops[0][1]
                for _ in range(40):
                    j = T.ins.get(c)
                    if j is None:
                        break
                    if j.id == A.ARM_INS_BL and j.ops[0][0] == 'i':
                        t = j.ops[0][1]
                        if T.in_text(t) and not (F.get(t, {}).get('exported') and
                                                 not F[t]['name'].startswith('_ZN' + ''.join(mangle.class_comps(cname)))):
                            hits.append(t)
                    if j.id == A.ARM_INS_B and j.cc == A.ARM_CC_AL:
                        t = j.ops[0][1]
                        if t in F and t != fa:
                            hits.append(t)      # tail call
                            break
                        if t < c:
                            break
                        c = t
                        continue
                    if A.ARM_REG_PC in j.wr and j.id != A.ARM_INS_BLX and j.cc == A.ARM_CC_AL:
                        break
                    c += 4
                if len(set(hits)) != 1 or hits[0] not in F:
                    continue
                tgt = hits[0]
                fr = frange.get(family(cname))
                if fr and not fr[0] - 0x10000 <= tgt <= fr[1] + 0x10000:
                    continue
                meth = m['methods'][k]
                try:
                    nm, certain = mangle_moc(m['cls'], meth['sig'])
                except Exception:
                    continue
                kind = {0: 'method', 4: 'signal', 8: 'slot'}.get(meth['flags'] & 0x0c, 'method')
                if F[tgt]['name'] and F[tgt]['name'].startswith('_ZN') and nm.split('E', 1)[0] == F[tgt]['name'].split('E', 1)[0]:
                    continue
                if setname(tgt, nm, 'moc-' + kind, not certain):
                    F[tgt]['moc_sig'] = meth['sig']
                F[tgt]['cls'] = F[tgt]['cls'] or cname
            break

    # Q_FUNC_INFO / __PRETTY_FUNCTION__ strings
    ro = T.elf.by_name['.rodata']
    pretty = {}
    blob = T.elf.sec_bytes('.rodata')
    for mt in re.finditer(rb'[ -~]{6,}', blob):
        s = mt.group().decode()
        m = re.match(r'^(?:(?:virtual|static) )?(?:[\w:<>*&, ]+ )?([A-Za-z_]\w*(?:::\w+)+)\((.*)\)( const)?$', s)
        if m and blob[mt.start() - 1:mt.start()] in (b'\0', b''):
            pretty[ro['addr'] + mt.start()] = (s, m)
    for fa in addrs:
        refs = [r for r in gotoff_refs(fa) if r in pretty]
        for r in refs:
            s, m = pretty[r]
            q = m.group(1).split('::')
            cls, meth = '::'.join(q[:-1]), q[-1]
            if meth.startswith('~') or meth == q[-2] or meth.startswith('operator'):
                continue
            try:
                params = [] if m.group(2).strip() in ('', 'void') else mangle.split_params(m.group(2))
                nm = mangle.mangle_method(cls, meth, params, bool(m.group(3)))
            except Exception:
                continue
            users = [g for g in addrs if r in gotoff_refs(g)]
            setname(fa, nm, 'Q_FUNC_INFO', len(users) > 1)
            F[fa]['cls'] = F[fa]['cls'] or mangle_cname(cls)
            F[fa].setdefault('pretty', s)

    name_vtables(True)

    # static initializers
    ia = T.elf.by_name['.init_array']
    for k in range(ia['size'] // 4):
        v = T.word(ia['addr'] + 4 * k)
        if v in F:
            F[v]['static_init'] = True
            F[v]['evidence'].append('init_array')

    # class of named functions from their name
    for a in addrs:
        f = F[a]
        if f['name'] and not f['cls']:
            sp = mangle.split_member(strip_thunk(f['name'])[0])
            if sp and sp[1]:
                c = sp[1][0] if len(sp[1]) == 1 else 'N' + ''.join(sp[1]) + 'E'
                f['cls'] = c

    # callers
    callers = collections.defaultdict(set)
    for fa in addrs:
        for t in info[fa]['calls'] | info[fa]['tails']:
            if t in F:
                callers[t].add(fa)
        for t in set(info[fa]['gotoff'].values()):
            if t in F:
                callers[t].add(fa)
    for a, locs in datap.items():
        if a in F:
            F[a]['data_refs'] = ['%08x' % l for l in sorted(locs)[:8]]
    changed = True
    while changed:
        changed = False
        for a in addrs:
            f = F[a]
            if f['cls'] or not callers[a]:
                continue
            cs = {family(F[c]['cls']) for c in callers[a]}
            if len(cs) == 1 and None not in cs:
                c0 = sorted({F[c]['cls'] for c in callers[a]})[0]
                f['cls'] = c0
                f['evidence'].append('callers')
                changed = True

    # neighbours: unowned run between two functions of the same family
    owned = [a for a in addrs if F[a]['cls'] and not is_foreign(F[a]['cls'])]
    for a in addrs:
        f = F[a]
        if f['cls']:
            continue
        prev = [o for o in owned if o < a]
        nxt = [o for o in owned if o > a]
        if prev and nxt and family(F[prev[-1]]['cls']) == family(F[nxt[0]]['cls']):
            f['cls'] = F[prev[-1]]['cls']
            f['evidence'].append('neighbours')

    # names for the rest
    for a in addrs:
        f = F[a]
        if not f['name']:
            f['name'] = 'FUN_%08x' % a
            f['unnamed'] = True

    # ---- Ghidra cross-check ----
    gh = None
    if len(sys.argv) > 2 and os.path.exists(sys.argv[2]):
        gh = {}
        for line in open(sys.argv[2]):
            p = line.split()
            a = int(p[0], 16)
            if T.in_text(a):
                gh[a] = (int(p[1]), p[2] if len(p) > 2 else '')
    # ---- output ----
    dem = mangle.demangle([F[a]['name'] for a in addrs])
    out = collections.OrderedDict()
    for a, d in zip(addrs, dem):
        f = F[a]
        e = collections.OrderedDict(name=f['name'], size=f['size'])
        if d != f['name']:
            e['demangled'] = d
        if f['cls']:
            e['class'] = mangle.class_demangled(f['cls']) if not f['cls'].startswith('_') else f['cls']
        e['evidence'] = f['evidence'] or []
        e['found'] = f['found']
        for k in ('uncertain', 'unnamed', 'exported', 'static_init', 'signal', 'moc_sig', 'pretty',
                  'alt_names', 'size_note'):
            if f.get(k):
                e[k] = f[k]
        if gh is not None:
            e['ghidra'] = a in gh
        out['%08x' % a] = e
    json.dump(out, open('data/funcinfo.json', 'w'), indent=1)

    ci = collections.OrderedDict()
    for cname in sorted(classes, key=lambda c: classes[c]['typeinfo']):
        c = classes[cname]
        ci[mangle.class_demangled(cname)] = dict(
            mangled=cname, kind=c['kind'], typeinfo='%08x' % c['typeinfo'],
            bases=[[mangle.class_demangled(b), o] for b, o in c['bases']],
            vtables=[dict(addr='%08x' % g['addr'], offset=g['offset'], nslots=len(g['slots']))
                     for g in vts.get(cname, [])],
            slots=[[o, n] for o, n, v in (computed.get(cname) or [])])
    for a, m in mos.items():
        ci.setdefault(m['cls'], {})['staticMetaObject'] = '%08x' % a
        ci[m['cls']]['moc'] = dict(stringdata='%08x' % m['stringdata'], data='%08x' % m['data'],
                                   superdata=m['superdata'], methods=[x['sig'] for x in m['methods']],
                                   nsignals=m['nsignals'],
                                   qt_metacall='%08x' % m['qt_metacall'] if 'qt_metacall' in m else None)
    json.dump(ci, open('data/classinfo.json', 'w'), indent=1)

    sn = collections.OrderedDict()
    for a in addrs:
        f = F[a]
        if not f.get('exported') and not f.get('unnamed'):
            sn['%08x' % a] = f['name']
    p = 'data/static_names.json'
    old = json.load(open(p)) if os.path.exists(p) else {}
    for k, v in old.items():      # keep mkunits' _GLOBAL__I_* names
        if v.startswith('_GLOBAL__I_') and v.endswith('.cpp') and '%08x' % int(k, 16) in out and F[int(k, 16)]['name'].startswith('FUN_'):
            sn['%08x' % int(k, 16)] = v
    json.dump(dict(sorted(sn.items())), open(p, 'w'), indent=1)

    # ---- summary ----
    n = len(addrs)
    first = min(a for a in addrs if a % 16 == 0)
    cnt = collections.Counter()
    for a in addrs:
        f = F[a]
        cnt['exported' if f.get('exported') else 'unnamed' if f.get('unnamed') else
            'named-uncertain' if f['uncertain'] else 'named'] += 1
    print('functions: %d  (%s)' % (n, ', '.join('%s %d' % kv for kv in sorted(cnt.items()))))
    print('with class: %d' % sum(1 for a in addrs if F[a]['cls']))
    ev = collections.Counter(e for a in addrs for e in F[a]['evidence'])
    print('evidence:', dict(ev))
    fd = collections.Counter(x for a in addrs for x in F[a]['found'])
    print('found by:', dict(fd))
    covered = sum(F[a]['size'] for a in addrs)
    print('bytes in functions: %d of %d' % (covered, T.hi - T.lo))
    print('classes with typeinfo: %d, vtables: %d, staticMetaObjects: %d, signals: %d' % (
        len(classes), sum(len(v) for v in vts.values()), len(mos), len(signal_of)))
    if gh is not None:
        only_g = sorted(set(gh) - set(addrs))
        only_u = sorted(set(addrs) - set(gh))
        print('ghidra: %d funcs in .text; only ghidra %d, only ours %d' % (len(gh), len(only_g), len(only_u)))
        for a in only_g[:40]:
            host = max([x for x in addrs if x < a], default=None)
            print('  only ghidra %08x %-30s inside %s' % (a, gh[a][1], F[host]['name'] if host else '-'))
        for a in only_u[:40]:
            print('  only ours   %08x %s %s' % (a, F[a]['name'], F[a]['found']))
    # exported-name check of the vtable naming
    bad = [(a, f) for a, f in F.items() if f.get('exported') and f.get('alt_names')]
    print('exported functions where derived names disagree: %d' % len(bad))
    for a, f in bad[:30]:
        print('  %08x %s  vs %s' % (a, f['name'], f['alt_names']))


def mangle_cname(cls):
    comps = cls.split('::')
    if len(comps) == 1 and '<' not in cls:
        return '%d%s' % (len(cls), cls)
    m = mangle.Mangler()
    return m.name(mangle.parse_type(cls)[1])


FOREIGN = re.compile(r'^(\d+)?(N?\d*)?(Q(String|Map|MultiMap|List|Hash|Vector|Debug|ByteArray|'
                     r'StringList|MutexLocker|SharedDataPointer|Flags|Future|FutureWatcher|'
                     r'FutureInterface|Pointer|WeakPointer|Set|Pair|ScopedPointer|SharedPointer|'
                     r'Size|SizeF|Rect|RectF|Point|PointF|Url|Variant|Image|Pixmap)\b|'
                     r'MWidgetNullCreator|MAbstractCellCreator|QtConcurrent|QtSharedPointer)')


def is_foreign(cname):
    d = mangle.class_demangled(cname) if cname and cname[0].isdigit() or cname.startswith('N') and cname[1:2].isdigit() else cname
    return bool(d and (re.match(r'^(Q[A-Z]\w*|QtConcurrent|QtSharedPointer|MWidgetNullCreator|'
                                r'MAbstractCellCreator|MCellCreator|std)\b', d) and not d.startswith('QuillManager')))


def family(cname):
    if not cname:
        return None
    d = mangle.class_demangled(cname) if cname[0].isdigit() or cname.startswith('N') and cname[1:2].isdigit() else cname
    d = d.split('::')[0]
    return re.sub(r'Private$', '', d)


if __name__ == '__main__':
    main()
