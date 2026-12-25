"""lsda.py unit [name-substring]: compare the EH call-site tables of the original and our object.
Prints functions whose tables (start, length, landing pad, action, handlers) differ. Handlers: "*" is
catch (...), "cleanup", "type" (named types are not told apart), "spec" for an exception specification."""
import json,os,re,struct,subprocess,sys
TC=os.path.expanduser("~/QtSDK/Madde/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-")
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from project import BINARY
def elf(p):
    d=open(p,"rb").read(); so,=struct.unpack_from("<I",d,32); n,x=struct.unpack_from("<HH",d,48)
    S=[list(struct.unpack_from("<10I",d,so+40*i)) for i in range(n)]
    st=S[x]
    def nm(o): return d[st[4]+o:d.index(b"\0",st[4]+o)].decode()
    for s in S: s.append(nm(s[0]))
    return d,S
def uleb(d,p):
    r=s=0
    while 1:
        b=d[p]; p+=1; r|=(b&127)<<s; s+=7
        if b<128: return r,p
def sleb(d,p):
    r=s=0
    while 1:
        b=d[p]; p+=1; r|=(b&127)<<s; s+=7
        if b<128: return r-(1<<s) if b&64 else r,p
def handlers(d,act,at,tt,typed):
    """what an action does, up to the first catch (...)"""
    if not act: return ()
    L=[]; p=at+act-1
    while 1:
        f,q=sleb(d,p); n,_=sleb(d,q)
        L.append("cleanup" if f==0 else "spec" if f<0 else "type" if tt-4*f in typed or struct.unpack_from("<I",d,tt-4*f)[0] else "*")
        if L[-1]=="*" or not n: return tuple(L)
        p=q+n
def lsda(d,p,typed=()):
    # p: file offset of the extab entry (generic personality model)
    if d[p+3]>>7: return []   # compact model, no table
    n=d[p+7]; p+=8+4*n
    lp=d[p]; p+=1
    if lp!=0xff: return "lpstart"
    tt=d[p]; p+=1
    tb=0
    if tt!=0xff: tb,p=uleb(d,p); tb+=p
    enc=d[p]; p+=1; ln,p=uleb(d,p); e=p+ln; L=[]
    while p<e:
        if enc==1:
            a,p=uleb(d,p); b,p=uleb(d,p); c,p=uleb(d,p)
        else:
            a,b,c=struct.unpack_from("<III",d,p); p+=12
        act,p=uleb(d,p); L.append((a,b,c,act))
    return [q+(handlers(d,q[3],e,tb,typed),) for q in L]
def prel(w): w&=0x7fffffff; return w-0x80000000 if w&0x40000000 else w
def target(lo,hi):
    d,S=elf(BINARY); R={}
    def off(a):
        for s in S:
            if s[3] and s[3]<=a<s[3]+s[5] and s[1]!=8: return a-s[3]+s[4]
    x=[s for s in S if s[10]==".ARM.exidx"][0]
    for k in range(0,x[5],8):
        a,w=struct.unpack_from("<II",d,x[4]+k); f=(x[3]+k+prel(a))&0xffffffff
        if lo<=f<hi and not w>>31: R[f]=None if w==1 else lsda(d,off(x[3]+k+4+prel(w)))   # None: cannot unwind
    return R
addr={}
def ours(o):
    d,S=elf(o); R={}
    sy=[s for s in S if s[1]==2][0]; ss=S[sy[6]]
    def sym(i):
        a=struct.unpack_from("<IIIBBH",d,sy[4]+16*i); n=d[ss[4]+a[0]:d.index(b"\0",ss[4]+a[0])].decode(); return n,a[1],a[3],a[5]
    # type table entries with a relocation name a type
    typed=set()
    for s in S:
        if s[10].startswith(".rel.ARM.extab"):
            for k in range(0,s[5],8):
                o_,inf=struct.unpack_from("<II",d,s[4]+k)
                if inf&255 not in(42,0): typed.add(S[s[7]][4]+o_)
    F={}
    for i in range(sy[5]//16):
        n,v,inf,sh=sym(i)
        if inf&15==2: F.setdefault((sh,v&~1),[]).append(n); addr[n]=v
    for s in S:
        if not s[10].startswith(".rel.ARM.exidx"): continue
        x=S[s[7]]; rel={}
        for k in range(0,s[5],8):
            o_,inf=struct.unpack_from("<II",d,s[4]+k)
            if inf&255==42: rel[o_]=inf>>8
        for k in range(0,x[5],8):
            w0,w1=struct.unpack_from("<II",d,x[4]+k); n,v,_,sh=sym(rel[k])
            if k+4 not in rel:
                if w1==1:
                    for nn in F.get((sh,v+prel(w0)),[]): R[nn]=None
                continue
            _,v2,_,sh2=sym(rel[k+4]); 
            for nn in F.get((sh,v+prel(w0)),[]): R[nn]=lsda(d,S[sh2][4]+v2+prel(w1),typed)
    return R
fi=json.load(open("data/funcinfo.json")); un=json.load(open("data/units.json"))
for u in sys.argv[1:2]:
    B=ours("build/base/%s.o"%u)
    out=subprocess.run([TC+"objdump","-t","build/target/%s.o"%u],capture_output=True,text=True).stdout
    names=set(l.split()[-1] for l in out.splitlines() if " F " in l)
    T=target(0,1<<32); same=0
    # compiler clones T.NNNN are T.clone0, T.clone1.. in the order of their addresses
    for i,n in enumerate(sorted((n for n in B if re.fullmatch(r"T\.\d+",n)),key=lambda n:addr.get(n,0))): B["T.clone%d"%i]=B[n]
    lo,hi=(un[u]["start"],un[u]["end"]) if isinstance(un,dict) else (0,1<<32)
    for a,f in sorted(fi.items()):
        if f["name"] not in names or f["name"] not in B and int(a,16) not in T: continue
        if "clone" in f["name"] and not lo<=int(a,16)<hi: continue
        t=T.get(int(a,16)); b=B.get(f["name"])
        if len(sys.argv)>2:
            if sys.argv[2] in f["name"]:
                print(f["name"]); print(" T",[tuple(map(hex,q[:4]))+q[4:] for q in t or []]); print(" B",[tuple(map(hex,q[:4]))+q[4:] for q in b or []])
        elif t==b: same+=1
        else: print("EH differs",a,f["name"],"no table in %s"%("target" if t is None else "ours") if None in (t,b) else "")
    print(u,"EH tables equal:",same)
