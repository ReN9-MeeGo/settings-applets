#!/usr/bin/env python3
"""operator new sizes: target vs ours, per constructed class.

Usage: newsizes.py [unit ...]   (run in the repo root; default: every unit with a base object)
For each `operator new(N)` the next constructor call names the class. Prints classes
whose size differs between build/target and build/base, and classes seen on one side only
with -v. A smaller size on our side means a heap overflow when our ctor runs."""
import collections, os, re, subprocess, sys, json
TC = os.path.expanduser('~/QtSDK/Madde/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-'
                        'x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-')


def scan(path):
    out = subprocess.run([TC + 'objdump', '-dr', '-C', '-j', '.text', path],
                         capture_output=True, text=True).stdout
    res = collections.defaultdict(set)
    func, regs, pend, words, pool = None, {}, None, {}, {}
    lines = out.splitlines()
    for l in lines:                                   # literal pool words
        m = re.match(r'^\s*([0-9a-f]+):\t([0-9a-f]{8}) \t\.word', l)
        if m: words[int(m.group(1), 16)] = int(m.group(2), 16)
    for l in lines:
        m = re.match(r'^[0-9a-f]+ <(.*)>:$', l)
        if m:
            func, regs, pend = m.group(1), {}, None
            continue
        m = re.match(r'^\s*[0-9a-f]+:\t[0-9a-f]{8} \t(\S+)\s*(.*)$', l)
        if m:
            mn, ops = m.group(1), m.group(2)
            mm = re.match(r'(r\d+), #(\d+)', ops)
            if mn == 'mov' and mm: regs[mm.group(1)] = int(mm.group(2))
            mm = re.match(r'(r\d+), \[pc, #\d+\]\s*; ([0-9a-f]+)', ops)
            if mn == 'ldr' and mm: regs[mm.group(1)] = words.get(int(mm.group(2), 16))
            continue
        m = re.match(r'^\s*[0-9a-f]+: R_ARM_(?:PLT32|CALL|JUMP24)\t(.*)$', l)
        if m:
            callee = m.group(1).strip()
            if callee.startswith('operator new(unsigned int)'):
                pend = regs.get('r0')
            elif pend is not None:
                c = re.match(r'(?:.*::)?(\w+)::(\w+)\(', callee)
                if c and c.group(1) == c.group(2):
                    res[callee.split('(')[0].rsplit('::', 1)[0]].add((pend, func[:70]))
                    pend = None
                elif not callee.startswith(('QString::', 'QFlags', 'qt_', 'QVariant::')):
                    pass
            regs = {}
    return res


def main():
    args = sys.argv[1:]
    verbose = '-v' in args
    args = [a for a in args if a != '-v']
    units = args or [u for u in json.load(open('data/units.json'))
                     if os.path.exists('build/base/%s.o' % u)]
    T, B = collections.defaultdict(set), collections.defaultdict(set)
    for u in units:
        for side, acc in (('target', T), ('base', B)):
            for k, v in scan('build/%s/%s.o' % (side, u)).items():
                acc[k] |= {(n, f, u) for n, f in v}
    same = []
    for cls in sorted(set(T) | set(B)):
        ts = {n for n, f, u in T.get(cls, ())}; bs = {n for n, f, u in B.get(cls, ())}
        if ts and bs and ts != bs:
            print('DIFF %-40s target %s ours %s' % (cls, sorted(ts), sorted(bs)))
            for n, f, u in sorted(B[cls]):
                if n not in ts: print('     ours %s in %s: %s' % (n, u, f))
        elif ts and bs:
            same.append(cls)
        elif verbose and ts != bs:
            print('ONLY %-40s target %s ours %s' % (cls, sorted(ts), sorted(bs)))
    print('%d classes with equal sizes on both sides' % len(same))


if __name__ == "__main__":
    main()
