#!/usr/bin/env python3
"""Write objdiff.json from data/units.json; units without a built base object are listed
target-only (objdiff counts them as 0% instead of failing)."""
import glob, json, os, sys
ONLY = sys.argv[1:]   # unit name substrings: write only these units (objdiff is slow here)
units = []
for n in json.load(open("data/units.json")):
    if ONLY and not any(o in n for o in ONLY):
        continue
    if n.startswith("moc_"):
        src = "build/moc/%s.cpp" % n
    else:
        src = next(iter(glob.glob("src/%s.cpp" % n) + glob.glob("src/*/%s.cpp" % n)), "")
    e = {"name": n, "target_path": "build/target/%s.o" % n, "metadata": {"source_path": src}}
    if os.path.exists("build/base/%s.o" % n):
        e["base_path"] = "build/base/%s.o" % n
    units.append(e)
cfg = {"min_version": "2.0.0", "custom_make": "make", "build_target": False, "build_base": True,
       "watch_patterns": ["*.cpp", "*.h"],
       "options": {"functionRelocDiffs": "none", "arm.archVersion": "v7",
                   "arm.unifiedSyntax": True},
       "units": units}
json.dump(cfg, open("objdiff.json", "w"), indent=2)
