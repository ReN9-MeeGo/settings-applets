#!/usr/bin/env python3
"""Mangled names for the declarations in src/*.h that carry the target address as a comment
('void foo(int aBar);   // 7282c'): compiles a stub for each in a section named after the
address and stores the symbols in data/manual_names.json. Run make rescan afterwards."""
import glob, json, os, re, subprocess, sys
H = os.path.dirname(os.path.abspath(__file__)); R = os.getcwd()
TC = os.path.expanduser('~/QtSDK/Madde/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-')
MP = 'data/manual_names.json'; M = json.load(open(MP)) if os.path.exists(MP) else {}; FI = json.load(open('data/funcinfo.json'))
order = sorted(FI); n = 0


def nodefault(ps):
    out, d, skip = '', 0, False
    for c in ps:
        d += (c in '(<') - (c in ')>')
        if c == '=' and d == 0: skip = True
        if c == ',' and d == 0: skip = False
        if not skip: out += c
    return out


sys.path.insert(0, H)
import project
cc = project.cxx()
os.makedirs(R + '/build/try', exist_ok=True)
named = {}
for h in project.headers():
    cls, body, k = None, [], 0
    for l in open(h):
        m = re.match(r'class (?:\w+_EXPORT )?(\w+)\b[^;]*$', l)
        if m: cls = m.group(1)
        if l.startswith('};'): cls = None
        m = re.match(r'\s*(.*?)(~?\w+|operator\S+)\((.*)\)( const)?;\s*// ([0-9a-f]{5,8})\b', l)
        if not m or (not cls and l[0].isspace()): continue
        ret, name, ps, cst, a = m.groups()
        ps = nodefault(ps); ret = re.sub(r'\b(virtual|static|explicit|inline)\s+', '', ret + ' ').strip()
        sec = '__attribute__((section(".text.A%08x"))) ' % int(a, 16); k += 1
        if name == cls:
            body.append('struct ZZ%d : %s { void m(%s); };\n%svoid ZZ%d::m(%s) {}\n' % (k, cls, ps, sec, k, ps))
        else:
            # a return type nested in the class needs its scope
            if re.match(r'(const )?(QList<|QPointer<)?[A-Z]\w+', ret) and re.search(r'enum %s\b' % re.escape(ret), open(h).read()):
                ret = cls + '::' + ret
            body.append('%s %s%s%s(%s)%s { for (;;) {} }\n' % (sec, ret + ' ', cls + '::' if cls else '', name, ps, cst or ''))
    if not body: continue
    x = os.path.basename(h)[:-2]
    open('%s/build/try/hn_%s.cpp' % (R, x), 'w').write('#include "%s.h"\n' % x + ''.join(body))
    b = cc + ' -o build/try/hn_%s.o build/try/hn_%s.cpp' % (x, x)
    r = subprocess.run(b + ' -fno-access-control -w', shell=True, cwd=R, capture_output=True, text=True)
    if r.returncode:
        print(x, [e for e in r.stderr.split('\n') if 'error' in e][:3]); continue
    secs = {}
    for l in subprocess.run([TC + 'readelf', '-SW', '%s/build/try/hn_%s.o' % (R, x)], capture_output=True, text=True).stdout.split('\n'):
        m = re.match(r'\s*\[\s*(\d+)\] \.text\.A(\w+)', l)
        if m: secs[m.group(1)] = m.group(2)
    for l in subprocess.run([TC + 'readelf', '-sW', '%s/build/try/hn_%s.o' % (R, x)], capture_output=True, text=True).stdout.split('\n'):
        p = l.split()
        if len(p) == 8 and p[3] == 'FUNC' and p[6] in secs:
            named[secs[p[6]]] = (p[7], x)
cl = json.load(open('data/classinfo.json'))
for a, (s, x) in named.items():
    if a not in FI:
        print('no function at', a, s); continue
    m = re.match(r'_ZN(\d+)ZZ(\d+)1mE(.*)', s)
    todo = {a: s}
    if m:
        src = open('%s/build/try/hn_%s.cpp' % (R, x)).read()
        c = re.search(r'struct ZZ%s : (\w+)' % m.group(2), src).group(1)
        todo = {a: '_ZN%d%sC1E%s' % (len(c), c, m.group(3))}
        i = order.index(a)
        for j in (i - 1, i + 1):
            if FI[order[j]]['size'] == FI[a]['size'] and re.match('FUN_', FI[order[j]]['name']):
                todo[order[j]] = todo[a].replace('C1E', 'C2E'); break
    for k, v in todo.items():
        if FI[k]['name'] != v and M.get(k) != v: M[k] = v; n += 1
json.dump(M, open(MP, 'w'), indent=1, sort_keys=True)
print('declared', len(named), 'new names', n)
