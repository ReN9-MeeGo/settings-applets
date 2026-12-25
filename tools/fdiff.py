#!/usr/bin/env python3
"""Side-by-side instruction diff of one function, target (original) vs base (ours).
Usage: fdiff.py <unit> <function-substring>   (demangled name substring)"""
import difflib, os, re, subprocess, sys
TC = os.path.expanduser('~/QtSDK/Madde/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-')

def func(obj, want):
    out = subprocess.run([TC + 'objdump', '-dr', '--no-show-raw-insn', '-C', obj],
                         capture_output=True, text=True).stdout
    lines, cur, base = [], None, 0
    for line in out.splitlines():
        m = re.match(r'^([0-9a-f]+) <(.*)>:$', line)
        if m:
            cur = (m.group(2).startswith(want[1:]) if want.startswith("^") else want in m.group(2)) and (not lines)
            base = int(m.group(1), 16)
            if cur:
                name = m.group(2)
            continue
        if not cur or not line.strip():
            continue
        m = re.match(r'^\s*([0-9a-f]+):\s*(.*)$', line)
        if m:
            off = int(m.group(1), 16) - base
            ins = m.group(2)
            ins = re.sub(r'\s*;.*$', '', ins)
            ins = re.sub(r'\b([0-9a-f]+) <[^>+]*\+0x([0-9a-f]+)>', lambda mm: '.+%s' % mm.group(2), ins)
            ins = re.sub(r'\b[0-9a-f]+ <([^>]*)>', r'\1', ins)
            lines.append('%04x  %s' % (off, ins.strip()))
        else:
            r = line.strip().split('\t')[-1]
            r = re.sub(r'(\.LC\w+|DAT_\w+|\.LANCHOR\w+)(\+0x[0-9a-f]+)?', '<data>', r)
            lines.append('      %s' % re.sub(r'\s+', ' ', r))
    return lines

unit, want = sys.argv[1], sys.argv[2]
t = func('build/target/%s.o' % unit, want)
b = func('build/base/%s.o' % unit, want)
strip = lambda L: [re.sub(r'^[0-9a-f]{4}  ', '', l).strip() for l in L]
sm = difflib.SequenceMatcher(None, strip(t), strip(b), autojunk=False)
W = 60
for op, i1, i2, j1, j2 in sm.get_opcodes():
    n = max(i2 - i1, j2 - j1)
    for k in range(n):
        l = t[i1 + k] if i1 + k < i2 else ''
        r = b[j1 + k] if j1 + k < j2 else ''
        mark = ' ' if op == 'equal' else '|'
        if op == 'equal' and '-a' not in sys.argv:
            l = l[:W]; r = r[:W]
        print('%-*s %s %s' % (W, l[:W], mark, r[:W]))
print('ratio %.3f  (target %d lines, base %d lines)' % (sm.ratio(), len(t), len(b)))
