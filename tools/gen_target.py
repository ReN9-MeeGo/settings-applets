#!/usr/bin/env python3
"""Split the stripped original libqcamera.so into per-TU relocatable
objects that objdiff can compare against our gcc 4.4.1 builds.

The .so keeps every C++ symbol in .dynsym (with sizes), so the code itself is
easy to cut out. What makes objdiff useful is putting back the relocations gcc
would have emitted, in the same shape:

  bl/b to a PLT slot           -> R_ARM_PLT32 against the imported/global symbol
  literal used as  add r, pc, r -> R_ARM_GOTPC   _GLOBAL_OFFSET_TABLE_
  literal used as  ldr r,[g, r] -> R_ARM_GOT32   symbol of that GOT slot
  literal used as  add r, g, r  -> R_ARM_GOTOFF32 label in .rodata.str1.4 /
                                   .rodata / .data / .bss
  bl to a static function       -> no relocation (gas resolves it too)

Usage: gen_target.py <orig.so> <units.json> <outdir>
"""
import json
import os
import struct
import sys

import capstone
from capstone import arm as carm

R_ARM_ABS32 = 2
R_ARM_GLOB_DAT = 21
R_ARM_JUMP_SLOT = 22
R_ARM_RELATIVE = 23
R_ARM_GOTOFF32 = 24
COND_CODES = ('eq', 'ne', 'cs', 'hs', 'cc', 'lo', 'mi', 'pl', 'vs', 'vc', 'hi', 'ls', 'ge', 'lt', 'gt', 'le')
R_ARM_GOTPC = 25
R_ARM_GOT32 = 26
R_ARM_PLT32 = 27

PLT_HEADER = 20
PLT_ENTRY = 12


class Elf:
    def __init__(self, path):
        self.data = open(path, 'rb').read()
        d = self.data
        (self.shoff,) = struct.unpack_from('<I', d, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x2e)
        self.sections = []
        for i in range(shnum):
            f = struct.unpack_from('<10I', d, self.shoff + i * shentsize)
            self.sections.append(dict(name_off=f[0], type=f[1], flags=f[2], addr=f[3],
                                      offset=f[4], size=f[5], link=f[6], info=f[7],
                                      align=f[8], entsize=f[9]))
        strtab = self.sections[shstrndx]
        for s in self.sections:
            s['name'] = self._cstr(strtab['offset'] + s['name_off'])
        self.by_name = {s['name']: s for s in self.sections}
        self.exec = struct.unpack_from('<H', d, 16)[0] == 2
        if struct.unpack_from('<H', d, 16)[0] == 3:
            self._bind_own()

    def _bind_own(self):
        """Not prelinked: store the address in every word that refers to an own exported symbol,
        as prelink would do. The code below reads all pointers from the data."""
        s = self.by_name.get('.rel.dyn')
        if not s or s['type'] != 9:
            return
        ds, d = self.dynsyms(), bytearray(self.data)
        for off, sym, typ, _ in self.relas('.rel.dyn'):
            if typ in (R_ARM_ABS32, R_ARM_GLOB_DAT) and sym and ds[sym]['shndx']:
                o = next((x['offset'] + off - x['addr'] for x in self.sections
                          if x['type'] != 8 and x['addr'] and x['addr'] <= off < x['addr'] + x['size']), None)
                if o is not None:
                    add = struct.unpack_from('<I', d, o)[0] if typ == R_ARM_ABS32 else 0
                    struct.pack_into('<I', d, o, (ds[sym]['value'] + add) & 0xffffffff)
        self.data = bytes(d)

    def _cstr(self, off):
        end = self.data.index(b'\0', off)
        return self.data[off:end].decode()

    def sec_bytes(self, name):
        s = self.by_name[name]
        return self.data[s['offset']:s['offset'] + s['size']]

    def read(self, addr, n):
        for s in self.sections:
            if s['addr'] and s['addr'] <= addr < s['addr'] + s['size'] and s['type'] != 8:
                o = s['offset'] + addr - s['addr']
                return self.data[o:o + n]
        return None

    def section_of(self, addr):
        for s in self.sections:
            if s['addr'] and s['addr'] <= addr < s['addr'] + s['size'] and s['flags'] & 2:
                return s
        return None

    def dynsyms(self):
        ds = self.by_name['.dynsym']
        strs = self.by_name['.dynstr']
        out = []
        for i in range(ds['size'] // 16):
            name, value, size, info, other, shndx = struct.unpack_from(
                '<IIIBBH', self.data, ds['offset'] + i * 16)
            out.append(dict(name=self._cstr(strs['offset'] + name), value=value, size=size,
                            bind=info >> 4, type=info & 15, shndx=shndx))
        return out

    def rels(self, name):
        return [r[:3] for r in self.relas(name)]

    def relas(self, name):
        # (offset, sym, type, addend); prelink rewrites .rel.dyn as RELA
        s = self.by_name[name]
        ent = 12 if s['type'] == 4 else 8
        out = []
        for i in range(s['size'] // ent):
            off, info = struct.unpack_from('<II', self.data, s['offset'] + i * ent)
            add = struct.unpack_from('<i', self.data, s['offset'] + i * ent + 8)[0] \
                if ent == 12 else None
            out.append((off, info >> 8, info & 0xff, add))
        return out

    def symtab(self):
        if '.symtab' not in self.by_name:
            return []
        ds = self.by_name['.symtab']
        strs = self.sections[ds['link']]
        out = []
        for i in range(ds['size'] // 16):
            name, value, size, info, other, shndx = struct.unpack_from(
                '<IIIBBH', self.data, ds['offset'] + i * 16)
            out.append(dict(name=self._cstr(strs['offset'] + name), value=value, size=size,
                            bind=info >> 4, type=info & 15, shndx=shndx))
        return out


def exec_words(elf):
    """ET_EXEC has no relocations for its own data: {address: (symbol or None, value)} for every
    aligned data word that points into the image. A pointer to a library function goes through
    its PLT entry, one to library data to the copy in .dynbss."""
    ds = elf.dynsyms()
    plt = elf.by_name['.plt']['addr']
    name = {plt + PLT_HEADER + i * PLT_ENTRY: ds[s]['name'] for i, (_, s, _) in enumerate(elf.rels('.rel.plt'))}
    for off, s, typ in elf.rels('.rel.dyn'):
        if typ == 20:       # R_ARM_COPY
            name[off] = ds[s]['name']
            if ds[s]['name'].startswith('_ZTVN10__cxxabiv1'):
                name[off + 8] = ds[s]['name']
    secs = [s for s in elf.sections if s['addr'] and s['flags'] & 2 and s['name'] in
            ('.text', '.rodata', '.data', '.bss', '.dynbss', '.plt')]
    out = {}
    for n in ('.init_array', '.rodata', '.data'):
        b = elf.by_name[n]
        for o in range(0, b['size'] & ~3, 4):
            v, = struct.unpack_from('<I', elf.data, b['offset'] + o)
            if v in name:
                out[b['addr'] + o] = (name[v], v)
            elif any(s['addr'] <= v < s['addr'] + s['size'] for s in secs if s['name'] != '.plt') and \
                    (v & 3 == 0 or b['name'] != '.text'):
                out[b['addr'] + o] = (None, v)
    return out, name


def movpairs(elf, fa, fe, skip=()):
    """movw/movt pairs of one function: [(movw address, movt address, value)]."""
    out, lo = [], {}
    for a in range(fa, fe, 4):
        if a in skip:
            continue
        w, = struct.unpack('<I', elf.read(a, 4))
        if w >> 28 == 15:
            continue
        op, rd, imm = w >> 20 & 0xff, w >> 12 & 15, (w >> 4 & 0xf000) | (w & 0xfff)
        if op == 0x30:
            lo[w >> 28, rd] = (a, imm)
        elif op == 0x34 and (w >> 28, rd) in lo:
            out.append((lo[w >> 28, rd][0], a, imm << 16 | lo[w >> 28, rd][1]))
    return out


def is_cstring(blob, off):
    end = blob.find(b'\0', off)
    if end < 0:
        return False
    s = blob[off:end]
    return all(32 <= c < 127 or c in (9, 10, 13, 27) for c in s)


class ObjWriter:
    """Minimal ELF32 ARM relocatable writer."""

    def __init__(self):
        self.sections = []   # dicts: name,type,flags,data,size,align,entsize,link,info
        self.syms = []       # dicts: name,value,size,bind,type,shndx
        self.rels = []       # (sym_index_key, offset, type)

    def add_section(self, name, data, type_=1, flags=0, align=4, size=None, entsize=0):
        self.sections.append(dict(name=name, type=type_, flags=flags, data=data,
                                  size=len(data) if size is None else size, align=align,
                                  entsize=entsize, link=0, info=0))
        return len(self.sections)  # index (null section is 0)

    def write(self, path, text_index, rels, attributes):
        # symbol ordering: null, locals, globals
        locs = [s for s in self.syms if s['bind'] == 0]
        globs = [s for s in self.syms if s['bind'] != 0]
        ordered = [dict(name='', value=0, size=0, bind=0, type=0, shndx=0)] + locs + globs
        index = {id(s): i for i, s in enumerate(ordered)}
        secs = list(self.sections)
        attr_idx = len(secs) + 1
        secs.append(dict(name='.ARM.attributes', type=0x70000003, flags=0, data=attributes,
                         size=len(attributes), align=1, entsize=0, link=0, info=0))
        relbuf = b''.join(struct.pack('<II', off, (index[id(sym)] << 8) | typ)
                          for sym, off, typ in sorted(rels, key=lambda r: r[1]))
        strtab = b'\0'
        name_off = {}
        for s in ordered[1:]:
            if s['name'] not in name_off:
                name_off[s['name']] = len(strtab)
                strtab += s['name'].encode() + b'\0'
        symbuf = b''
        for s in ordered:
            symbuf += struct.pack('<IIIBBH', name_off.get(s['name'], 0) if s['name'] else 0,
                                  s['value'], s['size'], (s['bind'] << 4) | s['type'], 0,
                                  s['shndx'])
        symtab_idx = len(secs) + 2
        secs.append(dict(name='.rel.text', type=9, flags=0, data=relbuf, size=len(relbuf),
                         align=4, entsize=8, link=symtab_idx, info=text_index))
        secs.append(dict(name='.symtab', type=2, flags=0, data=symbuf, size=len(symbuf),
                         align=4, entsize=16, link=symtab_idx + 1, info=len(locs) + 1))
        secs.append(dict(name='.strtab', type=3, flags=0, data=strtab, size=len(strtab),
                         align=1, entsize=0, link=0, info=0))
        shstr = b'\0'
        for s in secs:
            s['name_off'] = len(shstr)
            shstr += s['name'].encode() + b'\0'
        secs.append(dict(name='.shstrtab', type=3, flags=0, data=shstr, size=len(shstr),
                         align=1, entsize=0, link=0, info=0, name_off=0))
        secs[-1]['name_off'] = len(shstr)
        shstr += b'.shstrtab\0'
        secs[-1]['data'] = shstr
        secs[-1]['size'] = len(shstr)

        out = bytearray(52)
        for s in secs:
            while len(out) % max(s['align'], 1):
                out.append(0)
            s['offset'] = len(out)
            if s['type'] != 8:
                out += s['data']
        while len(out) % 4:
            out.append(0)
        shoff = len(out)
        out += b'\0' * 40
        for s in secs:
            out += struct.pack('<10I', s['name_off'], s['type'], s['flags'], 0, s['offset'],
                               s['size'], s['link'], s['info'], s['align'], s['entsize'])
        hdr = b'\x7fELF\x01\x01\x01\x00' + b'\0' * 8
        hdr += struct.pack('<HHIIIIIHHHHHH', 1, 40, 1, 0, 0, shoff, 0x05000000, 52, 0, 0,
                           40, len(secs) + 1, len(secs))
        out[:52] = hdr
        open(path, 'wb').write(out)


def data_symbols():
    """[(start, end, symbol)] of the named data in .rodata, .data and .bss."""
    out = []
    for cls, c in json.load(open('data/classinfo.json')).items():
        mg = c.get('mangled')
        cid = cls.replace('::', '__')
        if mg and c.get('vtables'):
            v = [(int(g['addr'], 16), int(g['addr'], 16) + 8 + 4 * g['nslots']) for g in c['vtables']]
            out.append((min(x[0] for x in v), max(x[1] for x in v), '_ZTV' + mg))
        if mg and 'typeinfo' in c:
            a = int(c['typeinfo'], 16)
            out.append((a, a + 8, '_ZTI' + mg))
        if 'staticMetaObject' in c:
            a = int(c['staticMetaObject'], 16)
            out.append((a, a + 16, '_ZN%s16staticMetaObjectE' % ''.join(
                '%d%s' % (len(x), x) for x in cls.split('::'))))
        if 'moc' in c:
            for k, n in (('stringdata', 'qt_meta_stringdata_'), ('data', 'qt_meta_data_')):
                a = int(c['moc'][k], 16)
                out.append((a, a + 4, n + cid))
    p = 'data/data_names.json'   # hand-named: hex address -> symbol
    if os.path.exists(p):
        for a, n in json.load(open(p)).items():
            out.append((int(a, 16), int(a, 16) + 4, n))
    return out


def main():
    so_path, units_path, outdir = sys.argv[1:4]
    elf = Elf(so_path)
    units = json.load(open(units_path))
    text = elf.by_name['.text']
    plt = elf.by_name['.plt']
    got = elf.by_name['.got']['addr']
    got_size = elf.by_name['.got']['size']
    dsyms = elf.dynsyms()

    jump_slots = elf.rels('.rel.plt')
    plt_name = {}
    for i, (_, symi, _) in enumerate(jump_slots):
        plt_name[plt['addr'] + PLT_HEADER + i * PLT_ENTRY] = dsyms[symi]['name']
    got_name = {}
    got_local = {}
    for off, symi, typ in elf.rels('.rel.dyn'):
        if got <= off < got + elf.by_name['.got']['size']:
            if typ in (R_ARM_GLOB_DAT, R_ARM_ABS32) and symi:
                got_name[off - got] = dsyms[symi]['name']
            elif typ == R_ARM_RELATIVE:
                (val,) = struct.unpack('<I', elf.read(off, 4))
                got_local[off - got] = val

    copy_name = {}
    if elf.exec:
        copy_name = exec_words(elf)[1]

    # moc tables referenced from each staticMetaObject {superdata, stringdata, data, extra}
    moc_tables = {}
    for s in dsyms:
        if s['name'].endswith('16staticMetaObjectE') and s['shndx']:
            n = s['name'][3:]
            ln = ''
            while n[0].isdigit():
                ln += n[0]; n = n[1:]
            cls = n[:int(ln)]
            sd, dd = struct.unpack('<II', elf.read(s['value'] + 4, 8))
            moc_tables[sd] = 'qt_meta_stringdata_' + cls
            moc_tables[dd] = 'qt_meta_data_' + cls

    here = os.path.dirname(os.path.abspath(__file__))
    ci_path = 'data/classinfo.json'
    if os.path.exists(ci_path):
        for cls, c in json.load(open(ci_path)).items():
            if 'moc' in c:
                cid = cls.replace('::', '__')
                moc_tables[int(c['moc']['stringdata'], 16)] = 'qt_meta_stringdata_' + cid
                moc_tables[int(c['moc']['data'], 16)] = 'qt_meta_data_' + cid

    # named data from classinfo.json (vtables, typeinfo, staticMetaObject)
    data_names = {}
    if os.path.exists(ci_path):
        for cls, c in json.load(open(ci_path)).items():
            mg = c.get('mangled')
            for v in c.get('vtables', []):
                if mg and v['offset'] == 0:
                    data_names[int(v['addr'], 16)] = '_ZTV' + mg
            if mg and 'typeinfo' in c:
                data_names[int(c['typeinfo'], 16)] = '_ZTI' + mg
            if 'staticMetaObject' in c:
                comps = cls.split('::')
                data_names[int(c['staticMetaObject'], 16)] = '_ZN%s16staticMetaObjectE' % ''.join(
                    '%d%s' % (len(x), x) for x in comps)
    # hand-named globals (data/data_names.json: hex address -> symbol)
    dn_path = 'data/data_names.json'
    if os.path.exists(dn_path):
        for a, n in json.load(open(dn_path)).items():
            data_names[int(a, 16)] = n

    funcs = {}
    for s in dsyms:
        if s['type'] == 2 and s['shndx'] and text['addr'] <= s['value'] < text['addr'] + text['size']:
            funcs.setdefault(s['value'], s)
    lo_all = min(u['start'] for u in units.values()) if units else text['addr']

    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
    md.detail = True

    def insn_at(addr):
        b = elf.read(addr, 4)
        try:
            return next(md.disasm(b, addr))
        except StopIteration:
            return None

    # Full function list from tools/funcscan.py, if it has been run.
    fi_path = 'data/funcinfo.json'
    if os.path.exists(fi_path):
        for a, f in json.load(open(fi_path)).items():
            a = int(a, 16)
            if a not in funcs:
                funcs[a] = dict(name=f['name'], value=a, size=f['size'], bind=0, type=2)
            elif not funcs[a]['size']:
                funcs[a]['size'] = f['size']

    # Static functions: direct bl targets that are not exported.
    tstart, tend = lo_all, text['addr'] + text['size']
    if not os.path.exists(fi_path):
        exported = sorted((a, a + f['size']) for a, f in funcs.items())

        def inside_exported(t):
            return any(s < t < e for s, e in exported)

        for a in range(tstart, tend, 4):
            i = insn_at(a)
            if i and i.id == carm.ARM_INS_BL and i.operands \
                    and i.operands[0].type == carm.ARM_OP_IMM:
                t = i.operands[0].imm
                if tstart <= t < tend and t not in funcs and not inside_exported(t):
                    funcs[t] = dict(name='FUN_%08x' % t, value=t, size=0, bind=0, type=2)
        starts = sorted(funcs)
        for k, a in enumerate(starts):
            f = funcs[a]
            nxt = starts[k + 1] if k + 1 < len(starts) else tend
            if f['size'] == 0:
                f['size'] = nxt - a
            elif a + f['size'] < nxt:
                # gap after an exported function: unreferenced static code
                g = a + f['size']
                pad = (b'\0\0\0\0', struct.pack('<I', 0xe320f000), struct.pack('<I', 0xe1a00000))
                while g < nxt and elf.read(g, 4) in pad:
                    g += 4
                if g < nxt:
                    funcs[g] = dict(name='FUN_%08x' % g, value=g, size=nxt - g, bind=0, type=2)
    starts = sorted(funcs)
    # Names for static functions, as our gcc emits them (e.g. _GLOBAL__I_<unit>.cpp).
    names = 'data/static_names.json'
    if os.path.exists(names):
        for a, n in json.load(open(names)).items():
            if int(a, 16) in funcs:
                funcs[int(a, 16)]["name"] = n

    os.makedirs(outdir, exist_ok=True)
    attributes = elf.sec_bytes('.ARM.attributes')
    report = {}
    for uname, u in units.items():
        lo, hi = u['start'], u['end']
        ufuncs = [funcs[a] for a in starts if lo <= a < hi]
        w = ObjWriter()
        code = bytearray(elf.read(lo, hi - lo))
        text_idx = w.add_section('.text', b'', flags=6, align=8)
        rodata = elf.sec_bytes('.rodata')
        ro = elf.by_name['.rodata']
        data_secs = {}

        def sec_index(name):
            if name not in data_secs:
                if name == '.rodata.str1.4':
                    data_secs[name] = w.add_section(name, rodata, flags=0x32, align=4, entsize=1)
                elif name == '.rodata':
                    data_secs[name] = w.add_section(name, rodata, flags=2, align=4)
                elif name == '.bss':
                    b = elf.by_name['.bss']
                    data_secs[name] = w.add_section(name, b'', type_=8, flags=3,
                                                    size=b['size'], align=4)
                else:
                    data_secs[name] = w.add_section(name, elf.sec_bytes(name), flags=3, align=4)
            return data_secs[name]

        sym_cache = {}

        def undef(name):
            if name not in sym_cache:
                s = dict(name=name, value=0, size=0, bind=1, type=0, shndx=0)
                w.syms.append(s)
                sym_cache[name] = s
            return sym_cache[name]

        def local_label(addr, named=False):
            key = ('L', addr)
            if named and addr in data_names:
                # GOT slot of a vtable / typeinfo / staticMetaObject: gcc names the symbol
                # (GOTOFF refs to data of the same TU go through a section anchor instead)
                s = undef(data_names[addr])
                sym_cache[key] = s
                return s
            if elf.exec and (addr in copy_name or addr in data_names):
                s = undef(copy_name.get(addr) or data_names[addr])
                sym_cache[key] = s
                return s
            s = elf.section_of(addr)
            if s is None:
                return None
            if s['name'] == '.dynbss':      # inside a copied object: its symbol
                base = max((b for b in copy_name if b <= addr), default=None)
                return undef(copy_name[base]) if base else None
            if s['name'] == '.rodata':
                if addr in moc_tables:
                    secname, name, typ = '.rodata', moc_tables[addr], 1
                elif is_cstring(rodata, addr - ro['addr']):
                    secname, name, typ = '.rodata.str1.4', '.LC_%05x' % addr, 0
                else:
                    secname, name, typ = '.rodata', '.LANCHOR_%05x' % addr, 0
                base = ro['addr']
            elif s['name'] in ('.data', '.bss', '.data.rel.ro', '.got'):
                secname, name, typ = s['name'], 'DAT_%05x' % addr, 1
                base = s['addr']
            elif s['name'] == '.text':
                if addr not in funcs:
                    print('  ! text pointer %x is not a known function start' % addr)
                    return None
                nm = funcs[addr]['name']
                return defined.get(nm) or undef(nm)
            else:
                return None
            sym = dict(name=name, value=addr - base, size=0, bind=0, type=typ,
                       shndx=sec_index(secname))
            w.syms.append(sym)
            sym_cache[key] = sym
            return sym

        rels = []
        stats = dict(plt=0, gotpc=0, got32=0, gotoff=0, const=0, unknown=0)
        defined = {}
        for f in ufuncs:
            fs = dict(name=f['name'], value=f['value'] - lo, size=f['size'],
                      bind=f['bind'] if f['bind'] else 0, type=2, shndx=text_idx)
            w.syms.append(fs)
            defined[f['name']] = fs
        for f in ufuncs:
            fa, fe = f['value'], f['value'] + f['size']
            insns = {}
            data_words = set()
            for a in range(fa, fe, 4):
                if a in data_words:
                    continue
                i = insn_at(a)
                insns[a] = i
                if i is None:
                    continue
                for op in i.operands:
                    if op.type == carm.ARM_OP_MEM and op.mem.base == carm.ARM_REG_PC:
                        t = a + 8 + op.mem.disp
                        if fa <= t < fe:
                            n = 8 if (i.mnemonic.startswith('vldr') and i.op_str.startswith('d')) \
                                or i.mnemonic.startswith('ldrd') else 4
                            for x in range(t, t + n, 4):
                                data_words.add(x)
            # non-PIC switch tables: 'ldrls pc, [pc, rX, lsl #2]' followed by code addresses
            if elf.exec:
                for a in range(fa, fe, 4):
                    word, = struct.unpack_from('<I', code, a - lo)
                    if a in data_words or word & 0xfffffff0 != 0x979ff100:
                        continue
                    t = a + 8
                    while t < fe:
                        v, = struct.unpack('<I', elf.read(t, 4))
                        if not fa <= v < fe:
                            break
                        data_words.add(t)
                        struct.pack_into('<I', code, t - lo, v - fa)
                        rels.append((defined[f['name']], t - lo, R_ARM_ABS32))
                        t += 4

            def first_use(reg, b, cc=carm.ARM_CC_AL):
                """Kind of the first instruction reading reg from b on, or ('spill', fp offset).
                Falls back to the targets of the conditional branches on the way."""
                todo, seen = [b], set()
                while todo:
                    b = todo.pop(0)
                    if b not in seen:
                        seen.add(b)
                        kind = first_use_from(reg, b, cc, todo)
                        if kind:
                            return kind
                return None

            def first_use_from(reg, b, cc, todo):
                kind = None
                steps = 0
                while b < fe and steps < 256:
                    if b in data_words:
                        b += 4
                        continue
                    j = insn_at(b)
                    steps += 1
                    if j is None:
                        b += 4
                        continue
                    regs_read, regs_written = j.regs_access()
                    if reg in regs_read:
                        ops = j.operands
                        m = j.mnemonic
                        # conditional adds (addls: gcc's switch tables) count too
                        if (m == 'add' or (m[:3] == 'add' and m[3:] in COND_CODES)) and len(ops) == 3 and ops[1].type == carm.ARM_OP_REG \
                                and ops[2].type == carm.ARM_OP_REG and ops[2].shift.type == 0:
                            other = ops[1].reg if ops[2].reg == reg else ops[2].reg
                            if other == carm.ARM_REG_PC:
                                kind = ('gotpc', b)
                            else:
                                kind = ('gotoff', None)
                        elif m.startswith('ldr') and len(ops) == 2 and ops[1].type == carm.ARM_OP_MEM \
                                and ops[1].mem.index != 0 and ops[1].shift.type == 0:
                            kind = ('got32', None)
                        elif m == 'str' and len(ops) == 2 and ops[0].reg == reg \
                                and ops[1].type == carm.ARM_OP_MEM \
                                and ops[1].mem.base == carm.ARM_REG_R11 and ops[1].mem.index == 0:
                            kind = ('spill', ops[1].mem.disp)
                        elif m.startswith('str') and len(ops) == 2 and ops[1].type == carm.ARM_OP_MEM \
                                and ops[1].mem.index == reg:
                            kind = ('got32', None)
                        else:
                            kind = ('const', None)
                        break
                    # a conditional return pops the register only when it leaves
                    # and a conditional load is not replaced under another condition
                    if reg in regs_written and not (j.cc != carm.ARM_CC_AL and (
                            carm.ARM_REG_PC in regs_written or cc not in (carm.ARM_CC_AL, j.cc))):
                        break
                    if j.cc != carm.ARM_CC_AL and j.id == carm.ARM_INS_B and fa <= j.operands[0].imm < fe:
                        todo.append(j.operands[0].imm)
                    if j.cc == carm.ARM_CC_AL and j.mnemonic == 'b' and fa <= j.operands[0].imm < fe:
                        b = j.operands[0].imm; continue
                    if j.cc == carm.ARM_CC_AL and (j.mnemonic in ('b', 'bx') or (
                            j.mnemonic in ('pop', 'ldm') and carm.ARM_REG_PC in regs_written)):
                        break
                    b += 4
                return kind

            # second pass with the final data set
            literal_kind = {}
            for a in range(fa, fe, 4):
                if a in data_words:
                    continue
                i = insns.get(a) or insn_at(a)
                if i is None or not i.mnemonic.startswith('ldr') or len(i.operands) != 2:
                    continue
                op = i.operands[1]
                if op.type != carm.ARM_OP_MEM or op.mem.base != carm.ARM_REG_PC:
                    continue
                lit = a + 8 + op.mem.disp
                if not (fa <= lit < fe) or lit in literal_kind:
                    continue
                reg = i.operands[0].reg
                (val,) = struct.unpack('<I', elf.read(lit, 4))
                kind = first_use(reg, a + 4, i.cc)
                if kind and kind[0] == 'spill':
                    # Literal kept in a stack slot: classify by the reload's first use.
                    slot, kind = kind[1], None
                    for c in range(fa, fe, 4):
                        j = None if c in data_words else insn_at(c)
                        if j is not None and j.mnemonic == 'ldr' and len(j.operands) == 2 \
                                and j.operands[1].type == carm.ARM_OP_MEM \
                                and j.operands[1].mem.base == carm.ARM_REG_R11 \
                                and j.operands[1].mem.index == 0 \
                                and j.operands[1].mem.disp == slot:
                            k = first_use(j.operands[0].reg, c + 4)
                            # the slot can be shared with another variable: prefer an address use
                            if k and k[0] != 'spill' and (kind is None or kind[0] == 'const'):
                                kind = k
                            if kind and kind[0] != 'const':
                                break
                if kind is None:
                    kind = ('const', None)
                literal_kind[lit] = (kind, val)

            for lit, ((k, pcadd), val) in literal_kind.items():
                off = lit - lo
                if elf.exec:
                    sec = elf.section_of(val)
                    sym = None
                    if sec and val >= text['addr'] and (sec['name'] != '.text' or val in funcs) or val in copy_name:
                        sym = local_label(val)
                    if sym is None:
                        stats['const'] += 1
                        continue
                    struct.pack_into('<I', code, off, 0)
                    rels.append((sym, off, R_ARM_ABS32))
                    stats['abs'] = stats.get('abs', 0) + 1
                    continue
                # no GOTOFF points into .got: a spilled GOT offset misread as one
                if k == 'gotoff' and (val in got_name or val in got_local):
                    k = 'got32'
                if k == 'gotpc' and (got - (pcadd + 8)) & 0xffffffff == val:
                    struct.pack_into('<I', code, off, (lit - (pcadd + 8)) & 0xffffffff)
                    rels.append((undef('_GLOBAL_OFFSET_TABLE_'), off, R_ARM_GOTPC))
                    stats['gotpc'] += 1
                elif k == 'got32' and val in got_name:
                    struct.pack_into('<I', code, off, 0)
                    nm = got_name[val]
                    rels.append((defined.get(nm) or undef(nm), off, R_ARM_GOT32))
                    stats['got32'] += 1
                elif k == 'got32' and val in got_local:
                    # crtbeginS puts __dso_handle (hidden) first in .data; gcc refers to it by name.
                    # (here crt1's data_start word sits before it: .data + 4)
                    if got_local[val] not in data_names and got_local[val] - elf.by_name['.data']['addr'] in (0, 4):
                        sym = undef('__dso_handle')
                    else:
                        sym = local_label(got_local[val], True)
                    if sym is None:
                        stats['unknown'] += 1
                        continue
                    struct.pack_into('<I', code, off, 0)
                    rels.append((sym, off, R_ARM_GOT32))
                    stats['got32'] += 1
                elif k == 'gotoff' or (k == 'got32' and val >= got_size):
                    sym = local_label((got + val) & 0xffffffff)
                    if sym is None:
                        stats['unknown'] += 1
                        print('  ? %s lit@%x gotoff -> %x' % (f['name'], lit, (got + val) & 0xffffffff))
                        continue
                    struct.pack_into('<I', code, off, 0)
                    rels.append((sym, off, R_ARM_GOTOFF32))
                    stats['gotoff'] += 1
                elif k == 'const':
                    stats['const'] += 1
                else:
                    stats['unknown'] += 1
                    print('  ? %s lit@%x kind=%s val=%x' % (f['name'], lit, k, val))

            if elf.exec:
                for lo_a, hi_a, val in movpairs(elf, fa, fe, data_words):
                    if elf.section_of(val) is None or val < text['addr'] and val not in copy_name:
                        stats['const'] += 1
                        continue
                    if text['addr'] <= val < text['addr'] + text['size'] and val not in funcs:
                        stats['const'] += 1
                        continue
                    sym = local_label(val)
                    if sym is None:
                        stats['unknown'] += 1
                        continue
                    for a, t in ((lo_a, 43), (hi_a, 44)):      # R_ARM_MOVW_ABS_NC, R_ARM_MOVT_ABS
                        word, = struct.unpack_from('<I', code, a - lo)
                        struct.pack_into('<I', code, a - lo, word & 0xfff0f000)
                        rels.append((sym, a - lo, t))
                    stats['movw'] = stats.get('movw', 0) + 1

            # branches into the PLT; an executable's objects have R_ARM_CALL / R_ARM_JUMP24
            def call_type(word):
                return R_ARM_PLT32 if not elf.exec else 28 if word >> 24 == 0xeb else 29
            for a in range(fa, fe, 4):
                if a in data_words:
                    continue
                i = insns.get(a)
                if i is None or i.id not in (carm.ARM_INS_B, carm.ARM_INS_BL):
                    continue
                t = i.operands[0].imm
                if t in plt_name:
                    nm = plt_name[t]
                    word = struct.unpack_from('<I', code, a - lo)[0]
                    struct.pack_into('<I', code, a - lo, (word & 0xff000000) | 0xfffffe)
                    rels.append((defined.get(nm) or undef(nm), a - lo, call_type(word)))
                    stats['plt'] += 1
                elif t in funcs and (not lo <= t < hi or not funcs[t]['name'].startswith(('FUN_', '_GLOBAL__'))):
                    # direct call to another unit or to a named (non-static) function:
                    # gcc keeps a reloc for global symbols, even hidden ones
                    nm = funcs[t]['name']
                    word = struct.unpack_from('<I', code, a - lo)[0]
                    struct.pack_into('<I', code, a - lo, (word & 0xff000000) | 0xfffffe)
                    rels.append((defined.get(nm) or undef(nm), a - lo, call_type(word)))
                    stats['plt'] += 1

            # mapping symbols
            state = None
            for a in range(fa, fe, 4):
                st = '$d' if a in data_words else '$a'
                if st != state:
                    w.syms.append(dict(name=st, value=a - lo, size=0, bind=0, type=0,
                                       shndx=text_idx))
                    state = st

        if '.rodata.str1.4' in data_secs:   # keep only the strings in use: objdiff is quadratic here
            new, at = bytearray(), {}
            for y in [y for y in w.syms if y['shndx'] == data_secs['.rodata.str1.4']]:
                v = y['value']
                if v not in at:
                    new += b'\0' * (-len(new) % 4)
                    at[v] = len(new)
                    new += rodata[v:rodata.index(b'\0', v) + 1]
                y['value'] = at[v]
            w.sections[data_secs['.rodata.str1.4'] - 1].update(data=bytes(new), size=len(new))
        for n in ('.rodata', '.data'):      # and only the part of the data around our labels
            v = [y for y in w.syms if n in data_secs and y['shndx'] == data_secs[n]]
            if v:
                sec = w.sections[data_secs[n] - 1]
                lo_, hi_ = min(y['value'] for y in v) & ~3, max(y['value'] for y in v) + 1024
                sec.update(data=sec['data'][lo_:hi_], size=len(sec['data'][lo_:hi_]))
                for y in v:
                    y['value'] -= lo_
        w.sections[text_idx - 1]['data'] = bytes(code)
        w.sections[text_idx - 1]['size'] = len(code)
        w.write(os.path.join(outdir, uname + '.o'), text_idx, rels, attributes)
        report[uname] = dict(functions=len(ufuncs), **stats)
        print('%-32s %3d funcs  %s' % (uname, len(ufuncs), stats))
    json.dump({'%05x' % a: funcs[a]['name'] for a in starts},
              open(os.path.join(outdir, 'functions.json'), 'w'), indent=1)


if __name__ == '__main__':
    main()
