"""Settings of the target in the current directory, from its config.mk."""
import os, re, subprocess, sys
if not os.path.exists("config.mk"):
    sys.exit("run this in a target directory, or as: ./run TARGET TOOL ARGS")
V = dict(re.findall(r"^(\w+)\s*:?=\s*(.*?)\s*(?:#.*)?$", open("config.mk").read(), re.M))
_hex = lambda k: int(V[k], 16) if V.get(k) else None
BINARY = "target/" + V["LIB"]
IMAGEBASE = _hex("IMAGEBASE") or 0
UNITS_START, GEN_START, MOC_START, UNITS_END = map(_hex, ("UNITS_START", "GEN_START", "MOC_START", "UNITS_END"))
MAKE = ["make", "-s", "--no-print-directory", "-f", "../target.mk"]
SRCDIRS = ["src", "include"] + (V["SHARED"].split() if V.get("SHARED") else [])


def cxx():
    """compile command up to the file names (run it in the target directory)"""
    r = subprocess.run(MAKE + ["printcmd"], capture_output=True, text=True)
    return [l for l in r.stdout.split("\n") if " -c " in l][0].strip()


def headers():
    import glob
    return sorted(h for d in SRCDIRS for h in glob.glob(d + "/*.h"))


def source(unit, ext=".cpp"):
    return next((p for p in (d + "/" + unit + ext for d in SRCDIRS) if os.path.exists(p)), None)


def sdkheader(unit):
    """the header of SDKHDRS that has the unit's class"""
    d = V.get("SDKHDRS", "").replace("$(I)", os.path.expanduser("~/QtSDK/Madde/sysroots/harmattan_sysroot_10.2011.34-1_slim/usr/include"))
    p = d + "/" + unit + ".h"
    return p if d and os.path.exists(p) else None


def moc(header, out):
    """command for the moc file of a header"""
    r = subprocess.run(MAKE + ["printcmd"], capture_output=True, text=True)
    c = [l for l in r.stdout.split("\n") if l.startswith("MOC ")][0][4:].strip()
    d, h = os.path.split(header)
    return "cd %s && %s %s -o %s && cd - >/dev/null" % (d, c, h, os.path.abspath(out))
