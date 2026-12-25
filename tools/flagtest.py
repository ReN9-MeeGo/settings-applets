#!/usr/bin/env python3
"""Evidence for the compiler flags: build all moc and gen units with variations of CXXFLAGS and
count the functions whose instructions equal the target's (relocated literals ignored)."""
import json, os, re, subprocess, sys
H = os.path.dirname(os.path.abspath(__file__)); R = os.getcwd()
TC = os.path.expanduser('~/QtSDK/Madde/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-')
VAR = [("as in the Makefile", "", ""), ("-Os", "-O2", "-Os"), ("-O1", "-O2", "-O1"), ("-O3", "-O2", "-O3"),
       ("-fomit-frame-pointer", "-fno-omit-frame-pointer", "-fomit-frame-pointer"),
       ("-fno-exceptions", "-O2", "-O2 -fno-exceptions"), ("without QT_NO_DEBUG", "-DQT_NO_DEBUG", ""),
       ("not PIC", "-fPIC", ""), ("-fvisibility=hidden", "-O2", "-O2 -fvisibility=hidden"),
       ("-fvisibility-inlines-hidden", "-O2", "-O2 -fvisibility-inlines-hidden"), ("-fno-strict-overflow", "-O2", "-O2 -fno-strict-overflow"),
       ("-fno-strict-aliasing", "-O2", "-O2 -fno-strict-aliasing"), ("-fstack-protector", "-O2", "-O2 -fstack-protector")]


def code(obj):
    t = subprocess.run([TC + 'objdump', '-d', '--no-show-raw-insn', obj], capture_output=True, text=True).stdout
    out = {}
    for m in re.finditer(r'^[0-9a-f]+ <(\S+)>:\n((?:.+\n)*)', t, re.M):
        out[m.group(1)] = [re.sub(r'\b[0-9a-f]+ <.*|;.*|@.*', '', l.split('\t', 1)[1]).strip()
                           for l in m.group(2).split('\n') if '\t' in l and '.word' not in l]
    return out


sys.path.insert(0, H)
import glob, project
srcs = 'src' in sys.argv; sys.argv = [a for a in sys.argv if a != 'src']   # src: the hand-written units too
cmds = ['%s -o build/base/%s.o build/moc/%s.cpp' % (project.cxx(), u, u) for u in
        (os.path.basename(f)[:-4] for f in sorted(glob.glob('build/moc/*.cpp'))) if os.path.exists('build/target/%s.o' % u)]
if srcs: cmds += ['%s -o build/base/%s.o %s' % (project.cxx(), u, project.source(u)) for u in json.load(open('data/units.json')) if project.source(u)]
os.makedirs(R + '/build/try', exist_ok=True)
for name, a, b in VAR:
    same = total = 0
    for c in cmds[::int(sys.argv[1]) if len(sys.argv) > 1 else 1]:
        u = re.search(r'-o build/base/(\w+)\.o', c).group(1)
        c = c.replace('build/base/%s.o' % u, 'build/try/ft.o')
        assert not a or a in c, a
        if a: c = c.replace(a, b)
        if subprocess.run(c, shell=True, cwd=R, capture_output=True).returncode:
            print('error', u); continue
        t, m = code('%s/build/target/%s.o' % (R, u)), code(R + '/build/try/ft.o')
        total += len(t); same += sum(m.get(f) == x for f, x in t.items())
    print('%-24s %4d of %d functions' % (name, same, total), flush=True)
