#!/usr/bin/env python3
"""External symbols one side of a unit uses and the other does not.

Usage: imports.py [unit ...]   (repo root; default: every unit with a base object)
An import only the original has is a call or data reference we left out (the gallery
audit found MTextEdit::setLayoutDirection this way). Local FUN_/DAT_ names are skipped."""
import json, os, subprocess, sys
TC = os.path.expanduser('~/QtSDK/Madde/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-'
                        'x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-')


def undef(path):
    out = subprocess.run([TC + 'nm', '-u', '-C', path], capture_output=True, text=True).stdout
    return {l.split(None, 1)[1] for l in out.splitlines() if l.strip()
            and not l.split(None, 1)[1].startswith(('FUN_', 'DAT_', '_GLOBAL_OFFSET_TABLE_'))}


units = sys.argv[1:] or [u for u in json.load(open('data/units.json'))
                         if os.path.exists('build/base/%s.o' % u)]
for u in units:
    t, b = undef('build/target/%s.o' % u), undef('build/base/%s.o' % u)
    for s in sorted(t - b): print('%-28s orig-only %s' % (u, s[:110]))
    for s in sorted(b - t): print('%-28s ours-only %s' % (u, s[:110]))
