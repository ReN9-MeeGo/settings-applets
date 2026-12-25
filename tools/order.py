"""order.py unit...: functions of a unit that are out of the target order (longest common order kept)"""
import subprocess,sys,os,json
TC=os.path.expanduser("~/QtSDK/Madde/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-")
def syms(o):
    r=subprocess.run([TC+"objdump","-t",o],capture_output=True,text=True).stdout; L=[]
    for l in r.splitlines():
        p=l.split()
        if len(p)>=6 and " F .text\t" in l or (" F .text" in l and ".text." not in l): L.append((int(p[0],16),p[-1]))
    return [n for a,n in sorted(L)]
for u in sys.argv[1:]:
    t=syms("build/target/%s.o"%u); b=syms("build/base/%s.o"%u)
    T=[x for x in t if x in b]; B=[x for x in b if x in t]
    import difflib
    print(u, "same order" if T==B else "ORDER DIFFERS", len(T), len(t), len(b))
    if T!=B:
        for l in difflib.unified_diff(T,B,lineterm="",n=1): print("  ",l)
