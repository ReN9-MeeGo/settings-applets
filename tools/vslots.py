#!/usr/bin/env python3
"""Find the virtual slots: a qt_metacall case that calls through the vtable instead of
`bl` marks a virtual slot, and the vtable offset gives its slot index. Writes
data/vnames.json {class introducing the virtual: {index: method name}} for genheaders.py.
Usage: vslots.py"""
import json, os, re, subprocess, sys
from project import BINARY

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.getcwd()
TC = os.path.expanduser('~/QtSDK/Madde/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-')
CI = json.load(open('data/classinfo.json'))
FI = json.load(open('data/funcinfo.json'))


def disasm(start, end):
    out = subprocess.run([TC + 'objdump', '-d', '--start-address=%#x' % start, '--stop-address=%#x' % end,
                          BINARY], capture_output=True, text=True).stdout
    ins = []
    for line in out.splitlines():
        m = re.match(r'^\s+([0-9a-f]+):\s+([0-9a-f]{8})\s+(\S+)\s*(.*)$', line)
        if m:
            ins.append((int(m.group(1), 16), m.group(3), m.group(4)))
    return ins


def nslots(cls):
    for off, sl in CI.get(cls, {}).get('slots', []):
        if off == 0:
            return len(sl)
    return 0


def introducer(cls, idx):
    """the most basic local class whose primary vtable has slot idx"""
    cur = cls
    while True:
        b = CI[cur]['bases'][0][0] if CI[cur]['bases'] else None
        if b in CI and nslots(b) > idx:
            cur = b
        else:
            return cur


vnames = {}
for cls, d in sorted(CI.items()):
    moc = d.get('moc')
    if not moc or not moc.get('qt_metacall'):
        continue
    a = int(moc['qt_metacall'], 16)
    f = FI['%08x' % a]
    ins = disasm(a, a + f['size'])
    jt = [k for k, (ad, mn, ops) in enumerate(ins) if mn.startswith('add') and ops.startswith('pc, pc,')]
    methods = moc['methods']
    if jt:
        cases = []
        k = jt[0] + 2
        while k < len(ins) and ins[k][1] == 'b':
            cases.append(int(ins[k][2].split()[0], 16))
            k += 1
    elif len(methods) == 1:
        # one method, no jump table: its call follows the base class's qt_metacall call
        first_bl = next(i for i, (ad, mn, ops) in enumerate(ins) if mn == 'bl')
        cases = [ins[first_bl + 1][0]]
    else:
        if any(mn == 'blx' for ad, mn, ops in ins):
            print('%s: virtual call without a jump table, not resolved' % cls)
        continue
    addr_idx = {ad: i for i, (ad, mn, ops) in enumerate(ins)}
    for n, tgt in enumerate(cases):
        i = addr_idx.get(tgt)
        regs = {}
        while i is not None and i < len(ins):
            ad, mn, ops = ins[i]
            m = re.match(r'(r\d+|ip), \[(r\d+|ip), #(\d+)\]', ops)
            if mn == 'ldr' and m:
                regs[m.group(1)] = int(m.group(3))
            if mn == 'bl':
                break
            if mn == 'blx':
                off = regs.get(ops.strip())
                if off is not None and n < len(methods):
                    idx = off // 4
                    name = methods[n].split('(')[0]
                    intro = introducer(cls, idx)
                    old = vnames.setdefault(intro, {}).get(str(idx))
                    if old and old != name:
                        print('conflict %s[%d]: %s / %s' % (intro, idx, old, name))
                    vnames[intro][str(idx)] = name
                    print('%s slot %d %s -> vtable[%d] of %s' % (cls, n, methods[n], idx, intro))
                break
            if (mn in ('b', 'pop') or mn.startswith('pop') or mn.startswith('ldm')) and len(cases) > 1:
                break
            i += 1
json.dump(vnames, open('data/vnames.json', 'w'), indent=1, sort_keys=True)
