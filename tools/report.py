#!/usr/bin/env python3
"""Summarise an objdiff-cli report: per unit and per function match percentages.
Usage: report.py build/report.json [-v] [unit-substring...]
(-v lists every non-100% function; unit arguments restrict the listing)"""
import json, subprocess, sys
r = json.load(open(sys.argv[1]))
verbose = '-v' in sys.argv
only = [a for a in sys.argv[2:] if a != '-v']
_names = [f['name'] for u in r.get('units', []) for f in u.get('functions', [])]
_dm = dict(zip(_names, subprocess.run(['c++filt'], input='\n'.join(_names), capture_output=True,
                                      text=True).stdout.split('\n')))
def dm(n):
    return _dm.get(n, n)
tot_code = tot_match = 0
for u in r.get('units', []):
    m = u.get('measures', {})
    code = int(m.get('total_code', 0)); mc = int(m.get('matched_code', 0))
    fns = u.get('functions', [])
    built = any(f.get('fuzzy_match_percent') is not None for f in fns)
    tot_code += code; tot_match += mc
    if only and not any(o in u['name'] for o in only):
        continue
    full = sum(1 for f in fns if f.get('fuzzy_match_percent', 0) == 100)
    print('%-30s %6d bytes  %5.1f%% exact  %3d/%3d funcs 100%%  fuzzy %5.1f%%' % (
        u['name'], code, 100.0 * mc / code if code else 0, full, len(fns),
        m.get('fuzzy_match_percent', 0)))
    if verbose:
        for f in sorted(fns, key=lambda f: f.get('fuzzy_match_percent', 0)):
            p = f.get('fuzzy_match_percent', 0)
            if p < 100:
                print('    %5.1f%%  %5d  %s' % (p, int(f.get('size', 0)), dm(f['name'])))
print('TOTAL exact: %d / %d bytes (%.1f%%)' % (tot_match, tot_code, 100.0 * tot_match / tot_code if tot_code else 0))
