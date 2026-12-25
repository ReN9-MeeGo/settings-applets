"""names.txt and ranges.txt for ghidra/DecompRanges.java: ghidranames.py OUTDIR UNIT-REGEX"""
import json, re, subprocess, sys
from gen_target import data_symbols
out, pat = sys.argv[1:3]
fi = json.load(open("data/funcinfo.json"))
ds = data_symbols()
dem = subprocess.run(["c++filt"], input="\n".join(x[2] for x in ds), capture_output=True, text=True).stdout.split("\n")
clean = lambda n: re.sub(r"[^\w]", "_", n.replace("::", "__").replace("~", "D_"))
with open(out + "/names.txt", "w") as f:
    for a, d in fi.items():
        n = d.get("demangled", d["name"])
        f.write("%s %s\n" % (a, clean(n.split("(")[0] if "operator" not in n else n)))
    for (a, e, n), d in zip(ds, dem):
        f.write("%x =%s\n" % (a, clean(d.replace("vtable for ", "vtable_").replace("typeinfo for ", "typeinfo_"))))
with open(out + "/ranges.txt", "w") as f:
    for n, r in json.load(open("data/units.json")).items():
        if re.search(pat, n): f.write("%s %x %x\n" % (n, r["start"], r["end"]))
