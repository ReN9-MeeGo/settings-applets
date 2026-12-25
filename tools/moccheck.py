#!/usr/bin/env python3
"""Compare the moc string and data tables of build/moc/*.cpp with the target."""
import glob, re, struct, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import project
R = os.getcwd()
t = open(project.BINARY, 'rb').read()
ok = bad = 0
for f in sorted(glob.glob(R + '/build/moc/moc_*.cpp')):
    h = project.source(os.path.basename(f)[4:-4], '.h') or ''
    if os.path.exists(h) and os.path.getmtime(h) > os.path.getmtime(f):
        bad += 1; print('STALE, run make', os.path.relpath(f, R)); continue
    s = open(f).read()
    for m in re.finditer(r'static const uint qt_meta_data_(\w+)\[\] = \{(.*?)\};\s*static const char (qt_meta_stringdata_\w+)\[\] = \{\n(.*?)\n\};', s, re.S):
        d = ''.join(re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(4))).replace('\\0', '\0').replace('\\n', '\n').replace('\\"', '"').encode() + b'\0'
        rows = re.sub(r'//.*', '', m.group(2)).replace('(QMetaType::QReal << 24) | 0x00', '0x87')
        v = [int(x, 0) for x in re.findall(r'0x[0-9a-f]+|\d+', rows)]
        dt = struct.pack('<%dI' % len(v), *v)
        a, b = d in t, dt in t
        if a and b:
            ok += 1
            continue
        bad += 1
        if a:
            print(m.group(1), 'data table differs')
            continue
        best = (-1, 0)
        for q in re.finditer(re.escape(d.split(b'\0')[0] + b'\0'), t):
            e = t[q.start():q.start() + len(d)]
            k = next((j for j in range(len(d)) if e[j:j+1] != d[j:j+1]), len(d))
            best = max(best, (k, q.start()))
        k, i = best
        print(m.group(1), 'at', k, d[max(0, k-20):k+50], '| target', t[i+max(0, k-20):i+k+50])
print('%d equal, %d differ' % (ok, bad))
