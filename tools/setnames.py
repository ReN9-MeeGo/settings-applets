"""names given on stdin as 'addr mangled' go to data/manual_names.json"""
import json, sys
p = 'data/manual_names.json'
M = json.load(open(p))
for l in sys.stdin:
    if l.strip():
        a, n = l.split()
        M['%08x' % int(a, 16)] = n
json.dump(M, open(p, 'w'), indent=1, sort_keys=True)
