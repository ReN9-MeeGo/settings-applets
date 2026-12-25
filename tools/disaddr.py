#!/usr/bin/env python3
"""Disassemble an address range of the original binary with names: functions from
funcinfo.json, PLT targets, GOT slots (symbol or local target) and GOTOFF literals
(strings shown). Usage: disaddr.py <start-hex> [end-hex | +bytes]
A function name (substring of the demangled name) also works as <start>."""
import json, os, re, struct, sys
import capstone
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from gen_target import Elf, PLT_HEADER, PLT_ENTRY, R_ARM_RELATIVE
from project import BINARY
elf = Elf(BINARY)
fi = json.load(open('data/funcinfo.json'))
names = {int(a, 16): f.get('demangled', f['name']) for a, f in fi.items()}
sizes = {int(a, 16): f['size'] for a, f in fi.items()}
ds = elf.dynsyms()
plt = elf.by_name['.plt']['addr']
pltn = {plt + PLT_HEADER + k * PLT_ENTRY: ds[s]['name'] for k, (_, s, _) in enumerate(elf.rels('.rel.plt'))}
got = elf.by_name['.got']['addr']
gotn = {}
for off, s, t in elf.rels('.rel.dyn'):
    v = struct.unpack('<I', elf.read(off, 4))[0]
    gotn[off] = ds[s]['name'] if s else ('&' + names.get(v, '%x' % v))
import subprocess
def dm(n):
    return subprocess.run(['c++filt', n], capture_output=True, text=True).stdout.strip() if n.startswith('_Z') else n
def cstr(a):
    b = elf.read(a, 200)
    if not b:
        return None
    s = b.split(b'\0')[0]
    if s and all(32 <= c < 127 or c in (9, 10) for c in s):
        return s.decode()
    return None
arg = sys.argv[1]
try:
    lo = int(arg, 16)
except ValueError:
    lo = next(a for a, n in sorted(names.items()) if arg in n)
e = sys.argv[2] if len(sys.argv) > 2 else None
if e is None:
    hi = lo + sizes.get(lo, 0x80)
else:
    hi = lo + int(e[1:], 0) if e.startswith('+') else int(e, 16)
md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
code = elf.read(lo, hi - lo)
lits = {}
for a in range(lo, hi, 4):
    i = next(md.disasm(code[a - lo:a - lo + 4], a), None)
    if i and i.mnemonic.startswith('ldr') and '[pc, #' in i.op_str:
        m = re.search(r'\[pc, #(-?0x[0-9a-f]+|-?\d+)\]', i.op_str)
        lits[a + 8 + int(m.group(1), 0)] = a
for a in range(lo, hi, 4):
    if a in names:
        print('\n%08x <%s>:' % (a, names[a]))
    w = code[a - lo:a - lo + 4]
    v = int.from_bytes(w, 'little')
    i = next(md.disasm(w, a), None) if a not in lits else None
    note = ''
    if a in lits:
        t = (got + v) & 0xffffffff
        if v in range(0, elf.by_name['.got']['size']) and got + v in gotn:
            note = 'GOT[%s]' % dm(gotn[got + v])
        elif t in names:
            note = 'GOTOFF %s' % names[t]
        elif cstr(t):
            note = 'GOTOFF "%s"' % cstr(t)[:70]
        elif elf.section_of(t):
            note = 'GOTOFF %s+%x' % (elf.section_of(t)['name'], t - elf.section_of(t)['addr'])
        print('%08x: %08x  .word %s' % (a, v, note))
        continue
    if i and i.mnemonic.startswith('b') and i.op_str.startswith('#'):
        t = int(i.op_str[1:], 16)
        note = '  ; ' + (dm(pltn[t]) if t in pltn else names.get(t, ''))
    print('%08x: %08x  %s %s%s' % (a, v, i.mnemonic if i else '.word', i.op_str if i else '', note))
