#!/usr/bin/env python3
"""Per-function comparison of build/base/<unit>.o with build/target/<unit>.o: instruction
words, call targets, strings and named data (see objfuncs.py).
Usage: quickreport.py [-v] [unit-substring | =unit ...]   (no units: every built unit)
-v lists every function that is not equal; "names" means that only a FUN_ name is open."""
import json, os, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import objfuncs


def main():
    verbose = '-v' in sys.argv
    only = [a for a in sys.argv[1:] if a != '-v']
    tot = good = nf = ng = 0
    for u in json.load(open('data/units.json')):
        if only and not any((o[1:] == u) if o[0] == '=' else (o in u) for o in only):
            continue
        b, t = 'build/base/%s.o' % u, 'build/target/%s.o' % u
        if not os.path.exists(b):
            continue
        TF, BF = objfuncs.load(t), objfuncs.load(b)
        code = ok = n = 0
        bad = []
        for name, f in TF.items():
            code += f.size
            r = objfuncs.compare(BF[name], f) if name in BF else 'missing'
            if r == 'ok':
                ok += f.size; n += 1
            else:
                bad.append((name, f.size, r))
        tot += code; good += ok; nf += len(TF); ng += n
        extra = [k for k in BF if k not in TF]
        print('%-36s %7d bytes %6.1f%%  %3d/%3d funcs%s' % (u, code, 100.0 * ok / code if code else 0,
              n, len(TF), '  (%d only in ours)' % len(extra) if extra else ''))
        if verbose:
            dm = subprocess.run(['c++filt'], input='\n'.join([x[0] for x in bad] + extra),
                                capture_output=True, text=True).stdout.split('\n')
            for (x, s, w), d in zip(bad, dm):
                print('      %-8s %6d  %s' % (w, s, d))
            for x, d in zip(extra, dm[len(bad):]):
                print('      %-8s %6d  %s' % ('ours', BF[x].size, d))
    print('TOTAL %d / %d bytes (%.1f%%), %d / %d functions equal'
          % (good, tot, 100.0 * good / tot if tot else 0, ng, nf))


if __name__ == '__main__':
    main()
