#!/usr/bin/env python3
"""Readable copy of the Ghidra text: build/decomp/<unit>.c -> decomp/<unit>.txt.

Resolves the literal pool (DAT_xxx): strings, GOT symbols, data objects and plain numbers;
drops the QString refcount noise; names `param_1 + off` after the members in
data/members.json (written by layoutcheck.py) in functions of a known class."""
import glob, json, os, re, struct, subprocess, sys
H = os.path.dirname(os.path.abspath(__file__)); R = os.getcwd()
sys.path.insert(0, H)
from gen_target import Elf
from project import BINARY
elf = Elf(BINARY); got = elf.by_name['.got']['addr']
FI = {int(a, 16): f for a, f in json.load(open('data/funcinfo.json')).items()}
CI = json.load(open('data/classinfo.json'))
try: MEM = json.load(open('data/members.json'))
except OSError: MEM = {}
ds = elf.dynsyms()
GOTSYM = {}
for sec in ('.rel.dyn', '.rel.plt'):
    for off, s, typ in [r[:3] for r in (elf.relas(sec) if sec == '.rel.dyn' else elf.rels(sec))]:
        if s: GOTSYM[off] = ds[s]['name']
secs = [(s['addr'], s['addr'] + s['size'], n) for n, s in elf.by_name.items() if s['addr']]
OBJ = {}
for c, d in CI.items():
    for k in ('staticMetaObject', 'typeinfo', 'vtable'):
        v = d.get(k)
        if isinstance(v, str): v = int(v, 16)
        if isinstance(v, int): OBJ[v] = '%s::%s' % (c, k)


def refs(s):
    """drop the atomic loops of the reference counts"""
    s = re.sub(r"\n\s*do \{\n(\s*\w+ = \*[^\n]*\n)?\s*bVar\d+ = \(bool\)hasExclusiveAccess\([^\n]*\n\s*\} while \(!bVar\d+\);", "", s)
    s = re.sub(r"\n\s*\*\(?[^\n]*= \*?[^\n]*\+ -?1;\n", "\n", s)
    return re.sub(r"\n\s*if \(\w+ \+ -1 == 0\) \{\n\s*(QString::free|qFree|QHashData::free_helper)\(([^\n]*)\);\n\s*\}", r"\n  /*deref \2*/", s)


def sec(a):
    for s, e, n in secs:
        if s <= a < e and n not in ('.tbss',): return n
    return None


def word(a): return struct.unpack('<I', elf.read(a, 4))[0]


def cstr(a):
    b = b''
    while len(b) < 160:
        c = elf.read(a, 1)
        if c in (b'\0', b''): break
        b += c; a += 1
    try: s = b.decode('utf-8')
    except UnicodeDecodeError: return None
    return s if all(ch >= ' ' or ch in '\n\t' for ch in s) else None


def dem(n):
    if n not in dem.c:
        dem.c[n] = subprocess.run(['c++filt', n], capture_output=True, text=True).stdout.strip()
    return dem.c[n]


dem.c = {}


def nameat(a):
    if a in OBJ: return OBJ[a]
    if a in FI: return (FI[a].get('demangled') or FI[a]['name'])
    if a - 8 in OBJ: return OBJ[a - 8] + '+8'
    return '%s_%x' % ((sec(a) or 'abs').strip('.').replace('.', '_'), a)


def lit(a):
    v = word(a); t = (got + v) & 0xffffffff
    s = sec(t)
    if s and v not in range(0, 0x20) or s == '.got':
        if s == '.rodata':
            c = cstr(t)
            if c is not None: return json.dumps(c, ensure_ascii=False)
            return 'rodata_%x' % t
        if s == '.got':
            if t in GOTSYM: return '@' + dem(GOTSYM[t])
            return '@' + nameat(word(t))
        if s and s not in ('.text', '.plt', '.init', '.fini') and v >= 0xffff0000 or s in ('.bss', '.data'):
            return '&' + nameat(t)
    if any(s2 <= (v + a) & 0xffffffff for s2, e, n in secs[:0]): pass
    if v < 0x10000: return str(v)
    f = struct.unpack('<f', struct.pack('<I', v))[0]
    if 1e-4 < abs(f) < 1e7 and round(f, 4) == f: return '%#x/*%gf*/' % (v, f)
    return '%#x' % v


def datum(k):
    a = int(k.group(1), 16); s = sec(a)
    if s == '.text':
        return lit(a) if not elf.exec else (str(word(a)) if word(a) < 0x10000 else '%#x' % word(a))
    if a in OBJ or a - 8 in OBJ: return nameat(a)
    if elf.exec and s == '.dynbss' and a in COPY: return '@' + dem(COPY[a])
    if elf.exec and s == '.rodata':
        c = cstr(a)
        if c: return json.dumps(c, ensure_ascii=False)
    return k.group(0)


from gen_target import exec_words
COPY = exec_words(elf)[1] if elf.exec else {}


def callee(k):
    """functions that got a name after the Ghidra run"""
    n = FI.get(int(k.group(1), 16), {}).get('name', '')
    if not n or n.startswith('FUN_'): return k.group(0)
    return re.sub(r'\(.*', '', dem(n)).replace('::~', '__D_').replace('::', '__')


def main():
    os.makedirs(R + '/decomp', exist_ok=True)
    starts = sorted(FI)
    for fn in sorted(glob.glob(R + '/build/decomp/*.c')):
        s = refs(open(fn).read())
        parts = re.split(r'(?m)^(?=// =====)', s); out = []
        for p in parts:
            m = re.match(r'// ===== ([0-9a-f]+) (\S+)', p)
            if not m: out.append(p); continue
            f = FI.get(int(m.group(1), 16), {})
            p = re.sub(r'\(char \*\)', '', p)
            p = re.sub(r'\bs?(?:DAT|PTR|UNK)_([0-9a-f]{8})\b', datum, p)
            p = re.sub(r'\bs_\w*?_([0-9a-f]{8})\b', datum, p)
            p = re.sub(r'\b\w?Var\d+ \+ (?=["@&])', '', p)
            p = re.sub(r'(?<!\w)\(((?:@|&)[^()]*|"(?:[^"\\]|\\.)*")\)(?!\()', r'\1', p)
            p = re.sub(r'(?m)^  (?!return|goto|break|continue)\w[\w ]* \*?\**\w+( \[\d+\])?;\n', '', p)
            p = re.sub(r'(?m)^ *(//?\*deref.*\n)', '', p)
            p = re.sub(r'\n +/\*deref [^\n]*', '', p)
            p = re.sub(r'\(Data \*\)QString::fromAscii_helper\(("(?:[^"\\]|\\.)*"),-1\)', r'QString(\1)', p)
            if elf.exec:
                p = re.sub(r'\bExclusiveAccess\([^)]*\);', ';', p)
                p = re.sub(r'(?m)^ *ExclusiveMonitorsStatus[^\n]*\n', '', p)
            p = re.sub(r'QObject::connect', 'connect', p)
            p = re.sub(r'\(undefined4 \*\)', '', p)
            c = f.get('class')
            # for an unnamed function the class is a guess: only believe the unit's own class
            if f.get('name', '').startswith('FUN_') and (c or '').lower() != os.path.basename(fn)[:-2]:
                c = None
            if c in MEM:
                chain = {int(k): v for k, v in MEM[c].items()}
                def mem(k):
                    o = int(k.group(1), 0)
                    return 'this->%s' % chain[o] if o in chain else 'this + ' + k.group(1)
                p = re.sub(r'\*\([^()]*\)\(param_1 \+ (0x[0-9a-f]+|\d+)\)', mem, p)
                p = re.sub(r'param_1\[(0x[0-9a-f]+|\d+)\]', mem, p)
                p = re.sub(r'\(param_1 \+ (0x[0-9a-f]+|\d+)\)', lambda k: '&' + mem(k) if int(k.group(1), 0) in chain else mem(k), p)
                p = re.sub(r'\bparam_1\b', 'this', p)
            p = re.sub(r'\bFUN_([0-9a-f]{8})\b', callee, p)
            dn = f.get('demangled') or f.get('name', '')
            out.append('// ===== %s %s\n' % (m.group(1), dn) + p.split('\n', 1)[1])
        open(R + '/decomp/' + os.path.basename(fn)[:-2] + '.txt', 'w').write(re.sub(r'\n{3,}', '\n\n', ''.join(out)))


main()
