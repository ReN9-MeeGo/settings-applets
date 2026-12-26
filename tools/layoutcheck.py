#!/usr/bin/env python3
"""Check the class layouts in src/*.h against the notes in the comments: '// 0xNN' after a
member is its offset in the target, '// sizeof 0xNN' above a class its operator new size.
Usage: layoutcheck.py [header-stem]..."""
import glob, os, re, struct, subprocess, sys
H = os.path.dirname(os.path.abspath(__file__)); R = os.getcwd()
TC = os.path.expanduser('~/QtSDK/Madde/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-')
sys.path.insert(0, H)
import project
cc = project.cxx()
os.makedirs(R + '/build/try', exist_ok=True)
good = bad = 0
for h in [project.source(x, '.h') for x in sys.argv[1:]] or project.headers():
    chk, cls, size, depth = [], None, None, 0
    for l in open(h):
        m = re.match(r'// sizeof 0x([0-9a-f]+)', l)
        if m: size = int(m.group(1), 16)
        m = re.match(r'(?:class|struct) (?:\w+_EXPORT )?(\w+)\b[^;]*$', l)
        if m:
            cls = m.group(1)
            t = re.search(r'// sizeof 0x([0-9a-f]+)', l)
            if t: size = int(t.group(1), 16)
            if size: chk.append((cls + ' sizeof', 'sizeof(%s)' % cls, size))
            size = None
        if l.startswith('};'): cls = None
        m = re.match(r'    [^(]*?(\w+)(?:\[[^\]]*\])*;\s*// 0x([0-9a-f]+)', l)
        if m and cls: chk.append((cls + '::' + m.group(1), '__builtin_offsetof(%s, %s)' % (cls, m.group(1)), int(m.group(2), 16)))
    if not chk: continue
    x = os.path.basename(h)[:-2]
    ns = ''.join('using namespace %s;\n' % n for n in sorted(set(re.findall(r'^namespace (\w+)', open(h).read(), re.M))))
    open('%s/build/try/lc_%s.cpp' % (R, x), 'w').write('#include "%s.h"\n' % x + ns + 'extern const unsigned chk[] __attribute__((section(".chk"))) = {\n%s};\n' % (''.join('    %s,\n' % c[1] for c in chk)))
    o = '%s/build/try/lc_%s.o' % (R, x)
    r = subprocess.run(cc + ' -fno-access-control -w -o %s %scpp' % (o, o[:-1]), shell=True, cwd=R, capture_output=True, text=True)
    if r.returncode:
        print(x, [e for e in r.stderr.split('\n') if 'error' in e][:3]); bad += 1; continue
    subprocess.run([TC + 'objcopy', '-O', 'binary', '-j', '.chk', o, o + '.bin'], check=True)
    v = struct.unpack('<%dI' % len(chk), open(o + '.bin', 'rb').read())
    for c, got in zip(chk, v):
        if got != c[2]:
            print('%-24s %-40s is 0x%x, target 0x%x' % (x, c[0], got, c[2])); bad += 1
        else: good += 1
print('%d ok, %d wrong' % (good, bad))
