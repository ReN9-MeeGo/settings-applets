#!/usr/bin/env python3
"""Condensed symbolic listing of a function: calls with arguments, stores, branches; QString
refcount code folded. Usage: cdis.py [-b] <unit> [name|address ...]   (-b: our object)
v<n> = result of a call, &lNN = stack slot at fp-NN, x->0xNN = load, @sym = GOT address."""
import json, os, re, struct, subprocess, sys
R = os.getcwd()
TC = os.path.expanduser('~/QtSDK/Madde/toolchains/arm-2009q3-67-arm-none-linux-gnueabi-x86_64-unknown-linux-gnu/arm-2009q3-67/bin/arm-none-linux-gnueabi-')
CC = ('eq','ne','cs','cc','hs','lo','mi','pl','vs','vc','hi','ls','ge','lt','gt','le')
REL = {'eq':'==','ne':'!=','cs':'>=u','hs':'>=u','cc':'<u','lo':'<u','mi':'<0','pl':'>=0','hi':'>u','ls':'<=u','ge':'>=','lt':'<','gt':'>','le':'<='}
NEG = {'eq':'ne','ne':'eq','cs':'cc','cc':'cs','hs':'lo','lo':'hs','mi':'pl','pl':'mi','hi':'ls','ls':'hi','ge':'lt','lt':'ge','gt':'le','le':'gt'}
try: MEM = json.load(open('data/members.json'))
except Exception: MEM = {}
SHORT = [('QString::fromAscii_helper(char const*, int)', 'fromAscii'), ('std::basic_string<char, std::char_traits<char>, std::allocator<char> >', 'std::string'),
         ('QtMobility::', ''), ('unsigned int', 'uint')]

def short(s):
    for a, b in SHORT: s = s.replace(a, b)
    return s

def bare(s):
    """callee without its parameter list"""
    s = short(s)
    if s.endswith(' const'): s = s[:-6]
    if not s.endswith(')'): return s
    d = 0
    for k in range(len(s) - 1, -1, -1):
        d += s[k] == ')'; d -= s[k] == '('
        if d == 0: return s[:k] if s[:k] and not s[:k].endswith('operator') else s
    return s

class Ins:
    __slots__ = ('a', 'mn', 'ops', 'rel', 'w')

def load(obj):
    out = subprocess.run([TC + 'objdump', '-drz', '-C', obj], capture_output=True, text=True).stdout
    fs, cur = [], None
    for line in out.splitlines():
        m = re.match(r'^([0-9a-f]+) <(.*)>:$', line)
        if m:
            cur = [m.group(2), int(m.group(1), 16), []]; fs.append(cur); continue
        m = re.match(r'^\s*([0-9a-f]+):\t([0-9a-f]{8}) \t(\S+)\s*(.*)$', line)
        if m and cur:
            i = Ins(); i.a = int(m.group(1), 16); i.w = int(m.group(2), 16); i.mn = m.group(3)
            i.ops = m.group(4); i.rel = None; cur[2].append(i); continue
        m = re.match(r'^\s+([0-9a-f]+): (R_ARM_\w+)\s+(.*)$', line)
        if m and cur: cur[2][-1].rel = (m.group(2), m.group(3))
    return fs

def split(s):
    out, d, c = [], 0, ''
    for ch in s:
        d += ch in '[{'; d -= ch in ']}'
        if ch == ',' and d == 0: out.append(c.strip()); c = ''
        else: c += ch
    if c.strip(): out.append(c.strip())
    return out

OPS = ['vldmia','vstmdb','vldr','vstr','vmov','vcmpe','vcmp','vmrs','vcvt','vadd','vsub','vmul','vdiv','vneg','vabs','vpush','vpop','ldrexd','ldrex','strex','ldrsh','ldrsb','ldrh','ldrb','ldrd','strh','strb','strd','ldr','str',
       'movw','movt','mov','mvn','cmp','cmn','tst','teq','add','sub','rsb','and','orr','eor','bic','lsl','lsr','asr','mul','mla','blx','bl','bx','b','push','pop','ldm','stm','smull','umull','ubfx','sbfx','uxtb','uxth','sxth','sxtb','adc','sbc','rsc','ror','bfi','mls','rev','clz','nop']
def dec(mn):
    core = mn.split('.')[0]
    if core == 'bls': return 'b', 'ls', False
    for b in OPS:
        if core.startswith(b):
            r = core[len(b):]
            s = False
            if r.startswith('s') and r[1:] in ('',)+CC and r not in CC: s = True; r = r[1:]
            if r == '' or r in CC: return b, r, s
            if b in ('ldm','stm'):
                for c in CC:
                    if r.startswith(c): return b, c, False
                return b, '', False
    return mn, '', False

def func(f, funcaddr):
    name, start, ins = f
    end = ins[-1].a + 4
    words = {i.a: i for i in ins}
    # trailing literal pool: reached through pc loads
    pool = set()
    for i in ins:
        m = re.search(r'\[pc.*;\s*([0-9a-f]+)', i.ops)
        if m:
            pool.add(int(m.group(1), 16))
            if i.mn.startswith('vldr') and i.ops.startswith('d'): pool.add(int(m.group(1), 16) + 4)
    code = [i for i in ins if i.a not in pool and not i.mn.startswith('.')]
    def tgt(i):
        m = re.match(r'([0-9a-f]+) <', i.ops)
        return int(m.group(1), 16) if m else None
    # fold atomics: ldrex rA,[rB]; add/sub; strex; teq; bne
    folded, k, skip = [], 0, set()
    for k, i in enumerate(code):
        if i.a in skip: continue
        if i.mn == 'ldrex':
            j = k + 1; got = [i]; op = None
            while j < len(code) and len(got) < 8:
                got.append(code[j])
                if code[j].mn.startswith(('add', 'sub')) and op is None: op = code[j]
                if code[j].mn == 'bne' and tgt(code[j]) == i.a: break
                j += 1
            else: op = None
            if op is not None and got[-1].mn == 'bne' and len(got) <= 7:
                q = Ins(); q.a = i.a; q.mn = 'ATOM'; q.rel = None; q.w = 0
                q.ops = '%s, %s, %s' % (split(op.ops)[0], re.search(r'\[(\w+)', i.ops).group(1), '++' if op.mn.startswith('add') else '--')
                tmp = split(got[-3].ops)[0] if got[-3].mn == 'strex' else 'r99'
                folded.append(q); skip |= {x.a for x in got[1:]}
                continue
        folded.append(i)
    code = folded
    labels = set()
    for i in code:
        b, c, s = dec(i.mn)
        if b == 'b' and i.rel is None:
            t = tgt(i)
            if t is not None and start <= t < end: labels.add(t)
    # leaders and liveness of registers
    regs = ['r%d' % n for n in range(11)] + ['fp', 'ip', 'lr', 'sl', 'r12']
    cls = name.rsplit('(', 1)[0]
    cls = re.sub(r'\(.*', '', name).rsplit('::', 1)[0] if '::' in re.sub(r'\(.*', '', name) else None
    out = []
    st = {}; types = {}
    vn = [0]
    FPSET = [False]
    assigned = {}
    def rn(r): return {'r12': 'ip', 'r10': 'sl', 'r11': 'fp'}.get(r, r)
    # callee-saved registers assigned exactly once keep their value over labels
    cnt = {}
    for i in code:
        b, c, s = dec(i.mn)
        if b in ('str','strb','strh','cmp','cmn','tst','teq','b','bx','blx','bl','push','stm','vstr','strd','pop','strex','vpush','vcmp','vcmpe'): 
            m = re.match(r'.*\[(\w+), .*\]!|.*\[(\w+)\], ', i.ops)
            if m: cnt[rn(m.group(1) or m.group(2))] = cnt.get(rn(m.group(1) or m.group(2)), 0) + 1
            continue
        o = split(re.sub(r'\s*;.*', '', i.ops))
        if o:
            d = rn(o[0]); cnt[d] = cnt.get(d, 0) + (2 if c else 1)
            if b == 'ldrd': cnt['r%d' % (int(d[1:]) + 1)] = cnt.get('r%d' % (int(d[1:]) + 1), 0) + 1
            if re.search(r'\]!|\], ', i.ops):
                m = re.search(r'\[(\w+)', i.ops); cnt[rn(m.group(1))] = cnt.get(rn(m.group(1)), 0) + 1
    SAVED = ['r4','r5','r6','r7','r8','r9','sl']
    sig = re.match(r'(.*?)\((.*)\)( const)?$', name)
    argn = {'r0': 'this' if cls and cls[0] != 'F' else 'a0', 'r1': 'a1', 'r2': 'a2', 'r3': 'a3'}
    for r in argn: st[r] = argn[r]
    types['this'] = cls
    types.update(MTYPES)
    if sig:
        ps, d, cc = [], 0, ''
        for ch in sig.group(2):
            d += ch in '<('; d -= ch in '>)'
            if ch == ',' and d == 0: ps.append(cc.strip()); cc = ''
            else: cc += ch
        ps.append(cc.strip())
        for q, pp in enumerate(ps):
            mm = re.match(r'(\w+)( const)?[*&]$', pp)
            if mm: types['a%d' % (q + (1 if cls else 0))] = mm.group(1)
    for n in range(8): st['d%d' % n] = 'd%d' % n; 
    fresh = set()
    entry = {}
    sticky = {}
    spargs = {}
    cmpx = [None]
    reach = True
    def val(r):
        r = rn(r)
        if r in st: return st[r]
        return r
    def wrap(x): return x if re.match(r'^[\w@&\->.*]+$', x) else '(' + x + ')'
    last = {}
    def emit(s):
        m = re.match(r'(r[0-3]|ip|lr) = (.*)$', s)
        if m:
            if last.get(m.group(1)) == m.group(2): return
            last[m.group(1)] = m.group(2)
        out.append('    ' + s)
    def field(base, off, w=''):
        if base.startswith('&l') or base.startswith('&sp'):
            m = re.match(r'&l(\d+)$', base)
            if m:
                n = int(m.group(1)) - off
                return 'l%d%s' % (n, w)
            if off == 0: return base[1:] + w
        m = re.match(r'(.*)\+(\d+)$', base)
        if m and base.count('+') == 1: base, off = m.group(1), off + int(m.group(2))
        t = types.get(base) or types.get(re.sub(r'.*->', '->', base))
        if t in MEM and str(off) in MEM[t]: return '%s->%s%s' % (wrap(base), MEM[t][str(off)], w)
        if base.startswith('@') and off == 0: return base[1:] + w
        if base.startswith('$') and off == 0: return '*' + base + w
        return '%s->0x%x%s' % (wrap(base), off, w)
    def num(s):
        s = s.lstrip('#')
        try: return int(s, 0)
        except ValueError: return None
    def poolval(i, m):
        a = int(m.group(1), 16); p = words.get(a)
        if p is None: return '?'
        if p.rel:
            t, s = p.rel
            if t == 'R_ARM_GOTPC': return 'GOT'
            if t == 'R_ARM_GOT32': return 'got:' + re.sub(r'\+0x[0-9a-f]+$', '', s)
            if t == 'R_ARM_GOTOFF32':
                if STR: s = STR(s, p.w)
                elif p.w and not s.startswith('"'): s = '%s+%d' % (s, p.w)
                return 'off:' + (s if s.startswith('"') else '$' + s)
            return '$' + s
        if i.mn.startswith('vldr'):
            if i.ops.startswith('d'):
                return '%r' % struct.unpack('<d', struct.pack('<II', p.w, words[a + 4].w))[0]
            return '%rf' % struct.unpack('<f', struct.pack('<I', p.w))[0]
        return hex(p.w)
    def setr(d, v, c):
        d = rn(d)
        if c:
            old = val(d)
            v = '(%s ? %s : %s)' % (cond(c), v, old)
        st[d] = v; fresh.add(d)
        if d in SAVED:
            if cnt.get(d, 0) == 1 and len(v) < 60 and not re.match(r'^r\d$|^ip$|^lr$', v): sticky[d] = v
            elif v == 'GOT': sticky[d] = v
            elif 'GOT' in v: pass
            elif v.startswith('off:') or v.startswith('got:') and cnt.get(d, 0) > 1: sticky.pop(d, None)
            else:
                sticky.pop(d, None)
                emit('%s = %s' % (d, v)); st[d] = d; types[d] = types.get(v)
        elif len(v) > 220:
            emit('%s = %s' % (d, v)); st[d] = d
    def cond(c, x=None):
        x = x or cmpx[0]
        if x and x[0] == 'cc':
            _, prev, k, new = x
            if k == 'ne' and c == 'eq': return '%s || %s' % (cond(c, prev), cond(c, new))
            if k == 'ne' and c == 'ne': return '%s && %s' % (cond(c, prev), cond(c, new))
            if k == 'eq' and c == 'ne': return '%s || %s' % (cond(c, prev), cond(c, new))
            if k == 'eq' and c == 'eq': return '%s && %s' % (cond(c, prev), cond(c, new))
            return '(%s ? %s : %s)' % (cond(k, prev), cond(c, new), cond(c, prev))
        if x is None: return c
        if x[0] == 'tst': return '%s%s & %s' % ('!' if c == 'eq' else '', wrap(x[1]), x[2])
        if x[0] == 's' : return '%s %s 0' % (x[1], REL[c].replace('0', '') if c in ('mi','pl') else REL[c])
        return '%s %s %s' % (x[1], REL[c], x[2])
    def shiftop(o):
        # last operands "rX, lsl #n"
        return o
    def operand(o, k):
        v = num(o[k])
        if o[k].startswith('#') and v is not None: return str(v)
        x = val(o[k])
        if len(o) > k + 1:
            m = re.match(r'(lsl|lsr|asr|ror) (.*)', o[k + 1])
            if m:
                q = m.group(2); q = q.lstrip('#') if q.startswith('#') else val(q)
                sym = {'lsl': '<<', 'lsr': '>>u', 'asr': '>>', 'ror': 'ror'}[m.group(1)]
                x = '(%s %s %s)' % (wrap(x), sym, q)
        return x
    KN = {'__cxa_guard_acquire': 1, '__cxa_guard_release': 1, '__aeabi_atexit': 3, 'memcpy': 3, 'clock_gettime': 2, 'free': 1}
    def nargs(callee):
        if callee in KN: return KN[callee]
        m = re.match(r'(.*?)\((.*)\)( const)?$', callee)
        if not m: return 4
        ps, d, c = [], 0, ''
        for ch in m.group(2):
            d += ch in '<('; d -= ch in '>)'
            if ch == ',' and d == 0: ps.append(c); c = ''
            else: c += ch
        if c.strip() and c.strip() != 'void': ps.append(c)
        n = sum(2 if p.strip() in ('double', 'long long', 'unsigned long long', 'float') and 0 else 1 for p in ps)
        return min(4, n + 2)
    def call(callee, tail=False, c=''):
        args = []
        lim = nargs(callee)
        hi = -1
        for n in range(4):
            if 'r%d' % n in fresh or (len(out) == 0 and n < 4 and False): hi = n
        hi = min(hi, lim - 1)
        for n in range(hi + 1):
            args.append(val('r%d' % n))
        mm = re.match(r'(\w+)::~?\w+\(', callee)
        if mm and mm.group(1) in MEM and args and not args[0].startswith('&'): types.setdefault(args[0], mm.group(1))
        if hi < 0: args = [val('r0')] if lim > 1 or True else []
        while len(args) > 1 and re.match(r'^(r\d\??|inc|dec|got:.*|off:.*)$', args[-1]): args.pop()
        fa = [st.get('d%d' % n, '?') for n in range(3) if 'd%d' % n in fresh]
        s = '%s(%s)' % (bare(callee), ', '.join(args))
        if fa: s += ' {fp: %s}' % ', '.join(fa)
        if spargs: s += ' [sp: %s]' % ', '.join('%s=%s' % (k, v) for k, v in sorted(spargs.items()))
        spargs.clear()
        if c: s = 'if (%s) %s' % (cond(c), s)
        vn[0] += 1
        if tail: emit('return ' + s)
        else:
            v = 'v%d' % vn[0]
            emit('%s = %s' % (v, s))
            if mm and callee.endswith('::instance()'): types[v] = mm.group(1)
            last.clear()
            for r in ('r1','r2','r3','ip','lr'): st[r] = r + '?'
            st['r0'] = v
        for n in range(8): fresh.discard('d%d' % n); st.pop('d%d' % n, None)
        for r in ('r0','r1','r2','r3'): fresh.discard(r)
    n = 0
    while n < len(code):
        i = code[n]; n += 1
        if i.a in labels:
            # registers that differ between predecessors are shown by name
            if reach:
                for r in ('r0','r1','r2','r3','ip','lr'):
                    v = st.get(r)
                    if v and not v.startswith(r) and livein(code, n - 1, r, labels, tgt): emit('%s = %s' % (r, v)); types[r] = types.get(v)
            for r in list(st):
                if r in ('fp',): continue
                if r in sticky: st[r] = sticky[r]
                else: st.pop(r)
            for r in SAVED: 
                if r in sticky: st[r] = sticky[r]
            fresh |= {r for r in ('r0','r1','r2','r3') if livein(code, n - 1, r, labels, tgt)}
            last.clear(); out.append('L%x:' % i.a); reach = True; cmpkeep = cmpx[0]
        b, c, s = dec(i.mn) if i.mn != 'ATOM' else ('ATOM', '', False)
        txt = i.ops
        pm = re.search(r'\[pc.*;\s*([0-9a-f]+)', txt)
        o = split(re.sub(r'\s*;.*', '', txt))
        if b == 'ATOM':
            p = val(o[1]);
            # fold "cmp x,#0; bne T; ldr r0; bl free; T:" into a destructor
            seq = code[n:n + 6]
            mm = [dec(q.mn)[0] for q in seq]
            done = False
            if o[2] == '--':
                j = n; tq = None; tail = []
                while j < len(code) and j < n + 8:
                    q = code[j]
                    if q.a in labels: break
                    qb, qc, qs = dec(q.mn)
                    if qb == 'b' and qc == 'ne' and q.rel is None:
                        tq = tgt(q)
                        k2 = j + 1
                        if k2 + 1 < len(code) and k2 + 1 < j + 4:
                            fr = [x for x in code[k2:k2 + 4] if x.rel and 'QString::free(' in x.rel[1]]
                            if fr and code[code.index(fr[0]) + 1].a == tq:
                                done = (j, code.index(fr[0]))
                        break
                    j += 1
            if done:
                emit('~QString(%s)' % p)
                st[rn(o[0])] = 'dec'
                mid = [q for q in code[n:done[0]] if not (dec(q.mn)[0] == 'cmp' and split(q.ops)[0] == split(i.ops)[0])]
                code[n:done[1] + 1] = mid
                for r in ('r0',): pass
                continue
            if o[2] == '++': emit('ref(%s)' % p)
            else: emit('unref(%s)' % p)
            st[rn(o[0])] = 'dec' if o[2] == '--' else 'inc'
            continue
        if b in ('push', 'vpush', 'nop', 'vpop', 'vldmia') or (b in ('pop', 'ldm') and 'pc' not in txt and ('sp' in txt or b == 'pop')): continue
        if b in ('pop',) or (b == 'ldm' and 'pc' in txt) or (b == 'bx' and o[0] == 'lr'):
            r0 = val('r0')
            emit(('if (%s) ' % cond(c) if c else '') + 'return %s' % r0 + (' {fp: %s}' % st.get('d0') if 'd0' in fresh else ''))
            if not c: reach = False
            continue
        if b in ('bl', 'blx') or (b in ('b', 'bx') and (i.rel or b == 'bx')):
            if i.rel: call(re.sub(r'\+0x[0-9a-f]+$', '', i.rel[1]), b == 'b', c)
            else:
                t = tgt(i)
                if t is not None:
                    m = re.search(r'<(.*)>', txt); call(m.group(1), b == 'b', c)
                else:
                    x = val(o[0]); m = re.match(r'(.*)->0x0->0x([0-9a-f]+)$', x)
                    call('virtual[%s]' % m.group(2) if m else 'indirect:' + x, b == 'bx', c)
            if b in ('b', 'bx') and not c: reach = False
            continue
        if b == 'b':
            t = tgt(i)
            if start <= t < end:
                lv = [r for r in ('r0','r1','r2','r3','ip','lr') if st.get(r) and not st[r].startswith(r)]
                j = next((k for k, q in enumerate(code) if q.a == t), None)
                if j is not None:
                    for r in lv:
                        if livein(code, j, r, labels, tgt): emit('%s = %s' % (r, st[r])); types[r] = types.get(st[r]); st[r] = r if not c else st[r]
                emit('if (%s) goto L%x' % (cond(c), t) if c else 'goto L%x' % t)
                if not c: reach = False
            else: emit('b ' + txt)
            continue
        if c and b in ('cmp', 'cmn', 'tst', 'teq') and cmpx[0]:
            y = operand(o, 1)
            cmpx[0] = ('cc', cmpx[0], c, ('tst' if b == 'tst' else 'cmp', val(o[0]), ('-' if b == 'cmn' else '') + y)); continue
        if b in ('cmp', 'vcmp', 'vcmpe'):
            cmpx[0] = ('cmp', val(o[0]) if o[0][0] not in 'ds' or b == 'cmp' else st.get(o[0], o[0]), operand(o, 1) if b == 'cmp' else st.get(o[1], o[1])); continue
        if b == 'vmrs': continue
        if b == 'cmn': cmpx[0] = ('cmp', val(o[0]), '-' + operand(o, 1)); continue
        if b == 'tst': cmpx[0] = ('tst', val(o[0]), operand(o, 1)); continue
        if b == 'teq': cmpx[0] = ('cmp', val(o[0]), operand(o, 1)); continue
        if b in ('ldr','ldrb','ldrh','ldrsb','ldrsh','ldrd','vldr'):
            w = {'ldr':'','ldrb':'.b','ldrh':'.h','ldrsb':'.sb','ldrsh':'.sh','ldrd':'.d','vldr':'.' + o[0][0]}[b]
            if pm:
                v = poolval(i, pm)
                if b == 'vldr': st[o[0]] = v; fresh.add(o[0]); fresh.add('d%d' % (int(o[0][1:]) // 2)) if o[0][0] == 's' else None
                else: setr(o[0], v, c)
                continue
            m = re.match(r'\[(\w+)(?:, (.*))?\](!?)$', o[1])
            if not m: emit(i.mn + ' ' + txt); continue
            base = val(m.group(1)); off = m.group(2)
            if m.group(1) == 'sp': base = '&sp'
            post = num(o[2]) if len(o) > 2 and o[2].startswith('#') else None
            if off is None or off.startswith('#'):
                oo = num(off) if off else 0
                v = field(base, oo, w)
                if m.group(1) == 'sp': v = 'sp%d%s' % (oo, w)
                if m.group(3): emit('%s += %d' % (rn(m.group(1)), oo)); st.pop(rn(m.group(1)), None); v = field(rn(m.group(1)), 0, w)
                if post is not None: st.pop(rn(m.group(1)), None); emit('%s += %d (after)' % (rn(m.group(1)), post)); v = field(rn(m.group(1)), 0, w) + '(before)'
            else:
                x = operand(split(off), 0)
                if 'GOT' in (base, x) and (x + base).count('got:'): v = '@' + (x + base).replace('GOT', '').replace('got:', '')
                else: v = '%s[%s]%s' % (wrap(base), x, w)
            if b == 'vldr':
                st[o[0]] = v; fresh.add(o[0])
                if o[0][0] == 's': fresh.add('d%d' % (int(o[0][1:]) // 2)); st['d%d' % (int(o[0][1:]) // 2)] = v
            elif b == 'ldrd':
                setr(o[0], v, c); setr('r%d' % (int(o[0][1:]) + 1), v + 'hi', c)
            else: setr(o[0], v, c)
            continue
        if b in ('str','strb','strh','strd','vstr'):
            w = {'str':'','strb':'.b','strh':'.h','strd':'.d','vstr':'.' + o[0][0]}[b]
            v = val(o[0]) if b != 'vstr' else st.get(o[0], o[0])
            m = re.match(r'\[(\w+)(?:, (.*))?\](!?)$', o[1])
            if not m: emit(i.mn + ' ' + txt); continue
            base = val(m.group(1)); off = m.group(2)
            pre = 'if (%s) ' % cond(c) if c else ''
            if m.group(1) == 'sp' and (off is None or off.startswith('#')):
                oo = num(off) if off else 0
                spargs[oo] = v + (w if w == '.b' else '')
                emit(pre + 'sp%d%s = %s' % (oo, w, v)); continue
            if off is None or off.startswith('#'):
                oo = num(off) if off else 0
                emit(pre + '%s = %s' % (field(base, oo, w), v))
                if m.group(3):
                    bb = re.match(r'&l(\d+)$', base)
                    st[rn(m.group(1))] = '&l%d' % (int(bb.group(1)) - oo) if bb else '%s+%d' % (wrap(base), oo)
                    fresh.add(rn(m.group(1)))
                elif len(o) > 2: st.pop(rn(m.group(1)), None); emit('%s += %s' % (rn(m.group(1)), o[2]))
            else: emit(pre + '%s[%s]%s = %s' % (wrap(base), operand(split(off), 0), w, v))
            continue
        if b in ('mov','movw','vmov') and len(o) >= 2 and not i.rel:
            if b == 'vmov':
                if o[0][0] in 'ds' and len(o) == 2:
                    v = st.get(o[1], o[1]) if o[1][0] in 'ds' else (o[1] if o[1][0] == '#' else val(o[1]))
                    st[o[0]] = v; fresh.add(o[0])
                    if o[0][0] == 's': st['d%d' % (int(o[0][1:]) // 2)] = v; fresh.add('d%d' % (int(o[0][1:]) // 2))
                elif o[0][0] == 'd': st[o[0]] = '%s:%s' % (val(o[1]), val(o[2])); fresh.add(o[0])
                elif len(o) == 3 and o[2][0] == 'd': setr(o[0], st.get(o[2], o[2]) + '.lo', c); setr(o[1], st.get(o[2], o[2]) + '.hi', c)
                else: setr(o[0], st.get(o[1], o[1]), c)
                continue
            setr(o[0], operand(o, 1), c)
            if s: cmpx[0] = ('s', val(o[0]))
            continue
        if b in ('movw', 'movt') and i.rel:     # absolute address, movw carries the name
            if b == 'movw':
                t = STR(i.rel[1], 0) if STR else i.rel[1]
                setr(o[0], t if t.startswith('"') else '$' + t, c)
            continue
        if b == 'movt': setr(o[0], '(%s | %s<<16)' % (val(o[0]), o[1].lstrip('#')), c); continue
        if b == 'mvn':
            v = num(o[1]) if o[1].startswith('#') else None
            setr(o[0], str(~v) if v is not None else '~' + wrap(operand(o, 1)), c)
            if s: cmpx[0] = ('s', val(o[0]))
            continue
        if b in ('add','sub','rsb','and','orr','eor','bic','lsl','lsr','asr','mul','adc','sbc','rsc','ror') :
            if o[0] == 'sp': continue
            if len(o) == 2: o = [o[0]] + o
            if o[0] in ('fp', 'r11') and o[1] == 'sp': st['fp'] = '&l0'; continue
            x = val(o[1]) if o[1] != 'pc' else 'PC'
            y = operand(o, 2)
            if o[1] == 'sp': x = '&sp'; v = '&sp%s' % y
            elif 'GOT' in (x, y) and 'PC' in (x, y): v = 'GOT'
            elif 'GOT' in (x, y) and (x + y).count('off:'): v = (x + y).replace('GOT', '').replace('off:', '')
            elif b in ('add', 'sub') and re.match(r'&l-?\d+$', x) and num(y) is not None:
                v = '&l%d' % (int(x[2:]) + (int(y) if b == 'sub' else -int(y)))
            elif b == 'add' and num(y) is not None and re.match(r'.*\+\d+$', x) and x.count('+') == 1:
                m = re.match(r'(.*)\+(\d+)$', x); v = '%s+%d' % (m.group(1), int(m.group(2)) + int(y))
            else:
                if num(y) == 0 and b in ('sub', 'add'):
                    setr(o[0], x, c)
                    if s: cmpx[0] = ('s', x)
                    continue
                op = {'add':'+','sub':'-','rsb':'rsb','and':'&','orr':'|','eor':'^','bic':'&~','lsl':'<<','lsr':'>>u','asr':'>>','mul':'*','adc':'+c','sbc':'-c','rsc':'rsc','ror':'ror'}[b]
                v = '%s-%s' % (wrap(y), wrap(x)) if b == 'rsb' else ('%s+%s' % (wrap(x), y) if b == 'add' and num(y) is not None else '%s %s %s' % (wrap(x), op, wrap(y)))
            setr(o[0], v, c)
            if s: cmpx[0] = ('s', v)
            continue
        if b == 'strex': emit('strex ' + txt); continue
        if b in ('vcvt','vadd','vsub','vmul','vdiv','vneg','vabs'):
            a = [st.get(x, x) for x in o[1:]]
            sym = {'vadd':' + ','vsub':' - ','vmul':' * ','vdiv':' / '}.get(b)
            v = '(' + sym.join(a if len(a) > 1 else [st.get(o[0], o[0])] + a) + ')' if sym else '%s(%s)' % (i.mn, ', '.join(a))
            st[o[0]] = v; fresh.add(o[0])
            if o[0][0] == 's': st['d%d' % (int(o[0][1:]) // 2)] = v; fresh.add('d%d' % (int(o[0][1:]) // 2))
            continue
        if b in ('uxtb','uxth','sxth','sxtb','ubfx','sbfx','clz'): setr(o[0], '%s(%s)' % (b, ', '.join(val(x) for x in o[1:])), c); continue
        emit('?? %s %s' % (i.mn, ', '.join('%s{%s}' % (x, st[rn(x)]) if rn(x) in st else x for x in o)))
        if o:
            for r in re.findall(r'\b(r\d+|ip|lr|sl)\b', txt if b in ('ldm',) else o[0]):
                st.pop(rn(r), None)
            if b in ('smull', 'umull'): st.pop(rn(o[1]), None)
    return out

def squeeze(L):
    """Drop the node copy loops of QList detach_grow."""
    out, i = [], 0
    while i < len(L):
        out.append(L[i])
        if 'QListData::detach_grow(' in L[i]:
            j = i + 1
            while j < len(L) and not re.match(r'\s+unref\(', L[j]): j += 1
            if j < len(L) and j - i < 150:
                calls = sorted({re.sub(r'^\s*\w+ = ', '', x)[:80] for x in L[i:j] if re.match(r'\s+v\d+ = .*\(', x)} - {re.sub(r'^\s*\w+ = ', '', L[i])[:80]})
                out.append('    [node copies %s]' % '; '.join(calls)); i = j; continue
        i += 1
    # destructors whose free call was moved out of line
    def lab(x): return re.match(r'(L[0-9a-f]+):$', x)
    pos = {x[:-1]: k for k, x in enumerate(out) if lab(x)}
    refs = {}
    for x in out:
        for m in re.findall(r'goto (L[0-9a-f]+)', x): refs[m] = refs.get(m, 0) + 1
    kill = set()
    for k, x in enumerate(out):
        m = re.match(r'    unref\((.*)\)$', x)
        if not m or k + 1 >= len(out): continue
        X = m.group(1); q = k + 1
        while q < len(out) and re.match(r'    (r\d|ip|lr) = ', out[q]): q += 1
        g = re.match(r'    if \(dec == 0\) goto (L[0-9a-f]+)$', out[q])
        if g and refs[g.group(1)] == 1 and g.group(1) in pos and q + 1 < len(out) and lab(out[q + 1]):
            a = pos[g.group(1)]
            b1 = out[a + 1] if a + 1 < len(out) else ''
            b2 = out[a + 2] if a + 2 < len(out) else ''
            if re.search(r'(QString::free\(|qFree\(|QList<.*>::free\()', b1) and b2 == '    goto ' + out[q + 1][:-1]:
                out[k] = '    ~%s(%s)' % ('QString' if 'QString::free' in b1 else 'QList' if 'QList<' in b1 else 'qFree', X)
                kill |= set(range(k + 1, q + 1)) | {a, a + 1, a + 2}
                continue
        g = re.match(r'    if \(dec != 0\) goto (L[0-9a-f]+)$', out[q])
        if g:
            j = q + 1
            z = out[j] if j < len(out) else ''
            if z == '    if (%s->0x0 != 0) goto %s' % (X, g.group(1)): j += 1; z = out[j]
            if j + 1 < len(out) and re.search(r'(qFree\(|QList<.*>::free\()', z) and out[j + 1] in (g.group(1) + ':', '    goto ' + g.group(1)):
                out[k] = '    ~QList(%s)' % X
                kill |= set(range(k + 1, j + 1))
    out = [x for k, x in enumerate(out) if k not in kill]
    used = {m for x in out for m in re.findall(r'goto (L[0-9a-f]+)', x)}
    return [x for x in out if not re.match(r'L[0-9a-f]+:$', x) or x[:-1] in used]

def livein(code, k, r, labels, tgt, depth=0, seen=None):
    seen = seen if seen is not None else set()
    while k < len(code):
        i = code[k]
        if i.a in seen: return False
        seen.add(i.a)
        b, c, s = dec(i.mn) if i.mn != 'ATOM' else ('ATOM', '', False)
        o = split(re.sub(r'\s*;.*', '', i.ops))
        if b == 'ATOM':
            if o[1] == r: return True
            if o[0] == r: return False
            k += 1; continue
        if b in ('bl', 'blx'):
            if b == 'blx' and o[0] == r: return True
            return r in ('r0',) and False or (r in ('r0', 'r1', 'r2', 'r3') and argof(i, r))
        if b in ('b', 'bx') and (i.rel or b == 'bx'):
            if b == 'bx' and o[0] == 'lr': return r == 'r0'
            if r in ('r0', 'r1', 'r2', 'r3') and argof(i, r): return True
            if not c: return False
            k += 1; continue
        if b == 'b':
            t = tgt(i)
            j = next((x for x, q in enumerate(code) if q.a == t), None)
            if j is None: return False
            if c:
                if livein(code, j, r, labels, tgt, depth + 1, seen): return True
                k += 1; continue
            k = j; continue
        if b == 'pop' or (b == 'ldm' and 'pc' in i.ops): return r == 'r0'
        ro = re.findall(r'\b(r\d+|ip|lr|sl|fp)\b', re.sub(r'\s*;.*', '', i.ops))
        stt = b in ('str','strb','strh','strd','cmp','cmn','tst','teq','push','strex','vstr') or b == 'stm'
        if stt:
            if r in ro: return True
        else:
            m = re.match(r'(\w+), ?(.*)$', re.sub(r'\s*;.*', '', i.ops))
            if m and re.search(r'\b%s\b' % r, m.group(2)): return True
            if c and m and m.group(1) == r: k += 1; continue
            if m and m.group(1) == r: return False
            if len(o) == 2 and b in ('add', 'sub') and o[0] == r: return True
        k += 1
    return False

def argof(i, r):
    m = re.match(r'(.*?)\((.*)\)( const)?(\+0x[0-9a-f]+)?$', i.rel[1]) if i.rel else None
    if i.rel and i.rel[1] in ('__cxa_guard_acquire', '__cxa_guard_release'): return r == 'r0'
    if not m: return True
    ps, d, c = 0, 0, ''
    for ch in m.group(2):
        d += ch in '<('; d -= ch in '>)'
        if ch == ',' and d == 0: ps += 1
    if m.group(2).strip() not in ('', 'void'): ps += 1
    ps += '::' in m.group(1)
    return int(r[1]) < ps + 0

MTYPES = {}
STR = None
import glob
for _h in glob.glob(R + '/src/*.h') + glob.glob(R + '/../common-cellular/*.h'):
    _c = None
    for _l in open(_h):
        _m = re.match(r'(?:class|struct) (\w+)\b[^;]*$', _l)
        if _m: _c = _m.group(1)
        _m = re.search(r'(\w+);\s*// 0x([0-9a-f]+)', _l)
        if _m and _c: MEM.setdefault(_c, {})[str(int(_m.group(2), 16))] = _m.group(1)
        _m = re.match(r'\s+(?:const )?(\w+) \*(?:const )?(\w+);\s*// 0x', _l)
        if _m: MTYPES.setdefault('->' + _m.group(2), _m.group(1))
if __name__ == '__main__':
    av = sys.argv[1:]
    ours = '-b' in av
    av = [a for a in av if a != '-b']
    unit, want = av[0], av[1:]
    obj = R + '/build/%s/%s.o' % ('base' if ours else 'target', unit)
    if ours:
        import re as _re
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        from semcheck import Obj
        O = Obj(obj)
        def STR(s, w):
            m = re.match(r'(.*?)(?:\+0x([0-9a-f]+))?$', s)
            try: x = O.resolve(m.group(1), int(m.group(2) or '0', 16) + (w if not m.group(2) else 0))
            except Exception: x = s
            return '"%s"' % eval(x[4:]) if x.startswith("str:'") and x.endswith("'") else x
    else:
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        from gen_target import Elf
        E = Elf(__import__('project').BINARY)
        def STR(s, w):
            m = re.match(r'\.LC_([0-9a-f]+)(?:\+0x([0-9a-f]+))?$', s)
            if not m: return s
            b = (E.read(int(m.group(1), 16) + int(m.group(2) or '0', 16), 3000) or b'').split(b'\0')[0]
            return json.dumps(b.decode('utf8', 'replace'))
    fi = json.load(open('data/funcinfo.json'))
    bya = {}
    for a, f in fi.items():
        bya.setdefault(f.get('demangled', f['name']), []).append(a.lstrip('0'))
    addr = {a.lstrip('0'): f.get('demangled', f['name']) for a, f in fi.items()}
    fs = load(obj)
    wn = [addr.get(w, w) for w in want]
    for f in fs:
        if not f[2]: continue
        if want and not any(w == f[0] or w in f[0] for w in wn): continue
        print('=== %s %s  (%d bytes)' % (','.join(bya.get(f[0], [])), short(f[0]), len(f[2]) * 4))
        try: print('\n'.join(squeeze(func(f, 0))))
        except Exception as e:
            import traceback; traceback.print_exc()
