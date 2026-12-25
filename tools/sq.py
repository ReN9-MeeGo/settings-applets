#!/usr/bin/env python3
"""Condensed view of decomp/<unit>.txt: no declarations, casts, duplicate ctor/dtor clones.
usage: sq.py unit [-a] [name-substring...]"""
import re, sys
args = sys.argv[1:]; allf = '-a' in args; args = [a for a in args if a != '-a']
txt = open('decomp/%s.txt' % args[0]).read()
seen = set()
for part in re.split(r'^// ===== ', txt, flags=re.M)[1:]:
    head, body = part.split('\n', 1)
    addr, name = head.split(' ', 1)
    if len(args) > 1 and not any(a in head for a in args[1:]): continue
    if not allf:
        if name in seen and not name.startswith('FUN_'):
            print('// == %s %s (clone)' % (addr, name)); continue
        seen.add(name)
        if 'Globals starting with' in body and name.startswith('FUN_'):
            print('// == %s %s (clone, not shown)' % (addr, name)); continue
        if name.startswith('FUN_') and re.search(r'QListData::|qFree\(|FUN_\w+\(this,(?:piVar\d|param_2)\);\n', body) and not re.search(r'connect\(|"', body) and len(body) < 9000:
            print('// == %s %s (template?)' % (addr, name)); continue
        if name.endswith('::instance()') and '__cxa_guard' in body: print('// == %s %s %s' % (addr, name, 'QWeakPointer' if 'getAndRef' in body else 'QPointer' if 'changeGuard' in body else 'other')); 
        if name.endswith('::instance()') and re.search('getAndRef|changeGuard', body): continue
    print('// == %s %s' % (addr.lstrip('0'), name))
    body = re.sub(r'/\*.*?\*/', '', body, flags=re.S)
    # keep string literals as they are: "slot(QObject *)" is not a cast
    lit = []
    body = re.sub(r'"(?:[^"\\]|\\.)*"', lambda m: lit.append(m.group(0)) or '\x01%d\x01' % (len(lit) - 1), body)
    body = re.sub(r'\((?:undefined\d?|uint|int|QObject|QString|code|QGraphicsItem|float|Data|void|MWidgetController|QList|QVariant|QEvent|MWidget|MSceneManager|MWidgetView) \*+\)', '', body)
    body = re.sub(r'\((?:undefined4|uint|int)\)', '', body)
    body = body.replace('undefined4', 'u4').replace('QGraphicsItem::', 'QGI::').replace('@data_119a4c', '@dso')
    body = re.sub('\x01(\\d+)\x01', lambda m: lit[int(m.group(1))], body)
    lines = []
    for l in body.split('\n'):
        s = l.strip()
        if not s: continue
        if re.match(r'^(const )?[\w:]+( \*+| )\w+( ?\[\d+\])?;$', s) and not s.startswith(('return', 'goto')): continue
        if '__cxa_guard' in s or s.startswith('__aeabi_atexit'): s = '#guard'
        ind = (len(l) - len(l.lstrip())) // 2
        lines.append(' ' * max(ind - 1, 0) + s)
    out = []
    for l in lines:
        s = l.strip()
        if s == '{' and out and not out[-1].endswith(';'): out[-1] += ' {'; continue
        if s == '#guard' and out and out[-1].strip() == '#guard': continue
        if s in ('}', '};') and out and out[-1].endswith('}') : out[-1] += ' }'; continue
        out.append(l)
    print('\n'.join(out))
