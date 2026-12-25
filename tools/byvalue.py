#!/usr/bin/env python3
"""Find out which slot parameters are by value and which are const references: the moc
qt_metacall copies the by-value ones. Flips each class-type parameter in src/<x>.h, builds
the moc unit into build/try/ and keeps a flip that brings qt_metacall closer to the target.
Usage: byvalue.py <x>...   (header stems; edits the headers)"""
import difflib, os, re, subprocess, sys
H = os.path.dirname(os.path.abspath(__file__)); R = os.getcwd()
TC = os.path.expanduser('~/QtSDK/Madde/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-')
SIMPLE = re.compile(r'^(const )?(u?int|bool|qreal|quint32|unsigned int|double|float|void)\b|\*|::(State|Kind|Type|Slot|Status|Error|DialButton|Lock|Key|Orientation|\w*State|\w*Device|\w*Route|\w*Change|\w*Op|\w*Request|\w*Reason|\w*Direction|\w*Send|\w*Error|\w*Reading|LocalHoldState|VoicemailError|ServicePoint)\b')


def code(obj):
    t = subprocess.run([TC + 'objdump', '-d', '--no-show-raw-insn', obj], capture_output=True, text=True).stdout
    out = {}
    for m in re.finditer(r'^[0-9a-f]+ <(\S+)>:\n((?:.+\n)*)', t, re.M):
        if 'qt_metacall' not in m.group(1):
            continue
        out[m.group(1)] = [re.sub(r'\b[0-9a-f]+ <.*|;.*|@.*', '', l.split('\t', 1)[1]).strip() for l in m.group(2).split('\n') if '\t' in l]
    return out


def split(s):
    out, d, c = [], 0, ''
    for ch in s:
        d += (ch == '<') - (ch == '>')
        if ch == ',' and d == 0:
            out.append(c.strip()); c = ''
        else:
            c += ch
    return out + ([c.strip()] if c.strip() else [])


def flip(p):
    d = ''
    if ' = ' in p:
        p, d = p.split(' = ', 1); d = ' = ' + d
    m = re.fullmatch(r'const (.*?) ?&(\w*)', p)
    if m:
        return m.group(1) + (' ' + m.group(2) if m.group(2) else '') + d
    m = re.fullmatch(r'(.*?[>\w])( \w+)?', p)
    if not m:
        return p
    t, n = (m.group(1), (m.group(2) or '').strip()) if m.group(2) else (p, '')
    return 'const %s &%s%s' % (t, n, d)


if '-s' in sys.argv:   # simple types too
    SIMPLE = re.compile(r'\*')
sys.path.insert(0, H)
import project
cc = project.cxx()
os.makedirs(R + '/build/try', exist_ok=True)


def score(x, target):
    a, b = project.moc(project.source(x, '.h'), 'build/try/moc_%s.cpp' % x), cc + ' -o build/try/moc_%s.o build/try/moc_%s.cpp' % (x, x)
    r = subprocess.run('(' + a + ') && ' + b, shell=True, cwd=R, capture_output=True, text=True)
    if r.returncode:
        return -1
    mine = code(R + '/build/try/moc_%s.o' % x)
    s = n = 0
    for f, c in target.items():
        n += 1
        s += difflib.SequenceMatcher(None, c, mine.get(f, []), False).ratio()
    return s / max(n, 1)


for x in [a for a in sys.argv[1:] if a != '-s']:
    path = project.source(x, '.h')
    tgt = code('%s/build/target/moc_%s.o' % (R, x))
    best = score(x, tgt); first = best
    if best < 0:
        print(x, 'does not build'); continue
    L = open(path).read().split('\n')
    # all at once first: one flip alone can look worse while the others are wrong
    for want in ('ref', 'val'):
        L2, insl = [], False
        for l in L:
            if re.match(r'(public|private|protected)( slots)?:|signals:', l):
                insl = 'slots' in l or 'signals' in l
            m = re.fullmatch(r'(\s+.*?\w\()(.*)(\)( const)?( = 0)?;.*)', l) if insl else None
            if m:
                q = [flip(p) if not SIMPLE.search(p.split(' = ')[0]) and p.startswith('const ') == (want == 'val') else p
                     for p in split(m.group(2))]
                l = m.group(1) + ', '.join(q) + m.group(3)
            L2.append(l)
        open(path, 'w').write('\n'.join(L2))
        sc = score(x, tgt)
        if sc > best + 1e-6:
            best, L = sc, L2
    insl = False
    i = 0
    while i < len(L) and best < 0.9999:
        l = L[i]
        if re.match(r'(public|private|protected)( slots)?:|signals:', l):
            insl = 'slots' in l or 'signals' in l
        m = re.fullmatch(r'(\s+.*?\w\()(.*)(\)( const)?( = 0)?;.*)', l) if insl else None
        if m:
            ps = split(m.group(2))
            idx = [k for k, p in enumerate(ps) if not SIMPLE.search(p.split(' = ')[0])]
            sets = ([idx] if idx else []) + ([[k] for k in idx] if len(idx) > 1 else [])
            for ks in sets:
                q = [flip(p) if k in ks else p for k, p in enumerate(ps)]
                L2 = L[:i] + [m.group(1) + ', '.join(q) + m.group(3)] + L[i + 1:]
                open(path, 'w').write('\n'.join(L2))
                sc = score(x, tgt)
                if sc > best + 1e-6:
                    best, L = sc, L2
                    break
        i += 1
    open(path, 'w').write('\n'.join(L))
    print('%-32s %.4f -> %.4f' % (x, first, best), flush=True)
