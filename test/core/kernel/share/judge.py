"""The judge of the shared crate (doc/core/KERNEL-IDIOM-SURVEY.md §11; bin/core-kernel c2r-crate-judge for its fixture, the kernel demo's ladder for the kernel's units).
Arbace's own, EPL-1.0.
    judge.py code [--dead] [-jN] DIR A B [UNIT FUNCTION...]
        each unit's objects DIR/ID.A.o and DIR/ID.B.o: the global names, the undefined ones; code function by function; every other section entry by entry; each relocation by what stands
        where it points (FUNCTION+OFFSET, a string, a constant's own bytes); of each section that a program loads and that both have, by its name, its type, flags, entry size and alignment; and
        the crate's own object DIR/kernel.o, which holds nothing. Not compared: the order of the functions, and of the objects in a section; a panic's file, line and column; how many zeros stand
        behind a constant without a name; the numbers in c2r's own names, and of the assembler's labels; .eh_frame's contents; a section that no program loads (symbols, relocations' tables, .comment, debugging), one without a
        byte; a symbol's visibility and a function's size field. A function that nothing in its object names or calls is a difference like any other; with --dead one that only A or B has is counted instead.
        With UNIT and FUNCTIONs their difference
    judge.py differ DIR A B UNIT
        the functions of UNIT whose code differs, or that one of the two objects lacks, a line each
    judge.py shims DIR A B PRINTS-A PRINTS-B GCC...
        the C shims' entries each unit's Rust calls, A's compiled from PRINTS-A/ID.shim.c, B's from PRINTS-B's or from the crate's (DIR/kernel.*.shim.c): each the same function, instruction for
        instruction, whatever section it is in, with the functions and objects it names, their bytes and strings, and the entries of tables that name them; none twice, none missing
Status 1 where anything differs. C2R_LISTS_FAULT judge-text: of a shim what stands in .text alone is read; judge-labels: a constant's label says nothing; judge-tables: a shim's objects and tables aren't asked; judge-tmp: an
assembler's label is a function of its number's name; judge-last: of several sections of one name the last one's constants alone; judge-ends: `ends`."""
import sys,glob,os,re,subprocess,collections,struct,bisect,difflib
import concurrent.futures as cf
arg=sys.argv[1:];MODE=arg.pop(0)
DEAD='--dead' in arg[:2];J=next((int(x[2:]) for x in arg[:2] if x.startswith('-j')),1)
while arg[0].startswith('-'): arg.pop(0)
D,A,B=arg[:3];MORE=arg[3:];FAULT=os.environ.get('C2R_LISTS_FAULT','')
run=lambda *a: subprocess.run(a,capture_output=True,text=True,check=True).stdout
memo={}
OWN=[r'\w+__\w+']      # the crates whose name says nothing of an item, for the other text has it in another crate: the units', by the kernel's paths, and the one at hand by its own name
def unit(u): OWN[1:]=[re.escape(re.sub(r'\W','_',u))]
# a name that rustc made: v0's path from a crate's root, which has the crate's hash and the length of its name. C's own name may begin with _R too
MADE=re.compile(r'_R[A-Z].*Cs[0-9A-Za-z]+_[0-9]')
def N(s):
    s=re.sub(r'^(c2r_(?:asm|stmt|imm))_(?:[0-9a-f]{8}|kernel)_',r'\1_#_',s)
    if s not in memo:
        t=run('c++filt','-s','rust',s).strip() if s.startswith('_R') else s
        t=re.sub(r'\b(?:kernel|%s|[ab])(?:\[\w+\])?::'%'|'.join(OWN),'',t)
        memo[s]=re.sub(r'\bc2r_([a-z]+)\d+\b',r'c2r_\1#',t) if s.startswith('_R') else t
        if s.startswith('_R') and s==t: memo[s]=re.sub(r'Cs\w+?_\d+\w+?_*(?=\d)','C',s)
    return memo[s]
def elf(p):
    b=open(p,'rb').read();so,=struct.unpack_from('<Q',b,40);n,si=struct.unpack_from('<HH',b,60);S=[]
    for i in range(n):
        nm,ty,fl,ad,of,sz,ln,inf,al,es=struct.unpack_from('<IIQQQQIIQQ',b,so+64*i);S.append(dict(nm=nm,ty=ty,fl=fl,of=of,sz=sz,ln=ln,inf=inf,al=al,es=es,d=b[of:of+sz] if ty!=8 else b'\0'*sz))
    st=S[si]['d'];z=lambda t,o:t[o:t.index(b'\0',o)].decode()
    for s in S: s['n']=z(st,s['nm'])
    Y=[]
    for s in S:
        if s['ty']==2:
            t=S[s['ln']]['d']
            for o in range(0,s['sz'],24):
                nm,inf,ot,sh,v,sz=struct.unpack_from('<IBBHQQ',s['d'],o);Y.append(dict(n=z(t,nm),ty=inf&15,bi=inf>>4,sh=sh,v=v,sz=sz))
    R=collections.defaultdict(list)
    for s in S:
        if s['ty']==4:
            for o in range(0,s['sz'],24):
                of,inf,ad=struct.unpack_from('<QQq',s['d'],o);R[s['inf']].append((of,inf&0xffffffff,Y[inf>>32],ad))
    return S,Y,R
class Place(str):
    """what stands at a place; ALSO: what else it can be, for of an address alone nobody can say whether it is an object's end, one without a byte, or the begin of what comes next"""
    also=frozenset()
class Places:
    """what stands at a place of a section: FUNCTION+OFFSET, OBJECT+OFFSET, a string, or, where no symbol tells it, the constant's own bytes and relocations up to the next place anything points at"""
    def __init__(self,E):
        self.S,self.Y,self.R=S,Y,R=E;self.F=collections.defaultdict(list);self.O=collections.defaultdict(list);self.H=collections.defaultdict(set);self.m={}
        for y in Y:
            if 0<y['sh']<len(S):
                if y['ty']==2: self.F[y['sh']].append((y['v'],y['sz'],N(y['n'])));self.H[y['sh']].add(y['v'])
                elif y['ty']==1: self.O[y['sh']].append((y['v'],y['sz'],N(y['n'])));self.H[y['sh']]|={y['v'],y['v']+y['sz']}
        for i,rs in R.items():
            for of,t,y,ad in rs:
                if 0<y['sh']<0xff00: self.H[y['sh']].add(y['v']+ad+(4 if t in(2,4) and S[i]['fl']&4 else 0))
        self.A={k:sorted(v) for k,v in self.H.items()}
    def at(self,sh,at,depth=0):
        r=Place(self.at_(sh,at,depth))
        r.also=frozenset([n for v,z,n in self.O.get(sh,()) if v+z==at and not re.match(r'\.?L?(anon|alloc|switch)|\.L',n)]+[self.at_(sh,at,depth,True)])
        return r
    def at_(self,sh,at,depth,filled=False):
        S=self.S;s=S[sh]
        f=[x for x in self.F.get(sh,()) if x[0]<=at<x[0]+x[1]]
        if f: return '%s+%#x'%(max(f)[2],at-max(f)[0])
        o=[x for x in self.O.get(sh,()) if x[0]<=at<x[0]+(x[1] if filled else max(x[1],1))]
        if o: o=max(o);return '%s+%#x'%(re.sub(r'^\.?L?(anon|alloc|switch)\S*',r'\1',o[2]),at-o[0])
        if at<0 or at>=s['sz']: return '%s outside%+d'%(s['n'],at if at<0 else at-s['sz'])
        if s['fl']&0x20 or '.str' in s['n']:
            d=s['d'];e=d.index(b'\0',at) if b'\0' in d[at:] else len(d);return 'str:'+repr(d[at:e])
        k=(sh,at)
        if k in self.m: return self.m[k]
        if depth>6: return 'deep'
        a=self.A.get(sh,[]);j=bisect.bisect_right(a,at);e=min(a[j] if j<len(a) else s['sz'],s['sz']);b=bytearray(s['d'][at:e]);q=[]
        for of,t,y,ad in sorted(self.R.get(sh,()),key=lambda r:r[0]):
            if at<=of<e:
                g=self.at_(y['sh'],y['v']+ad+(4 if t in(2,4) and s['fl']&4 else 0),depth+1) if 0<y['sh']<0xff00 else N(y['n'])+'%+d'%ad
                if g.startswith('str:') and g.endswith(".rs'"): b[of-at+8:of-at+24]=bytes(len(b[of-at+8:of-at+24]));g="a panic's place"
                q.append((of-at,t,g))
        self.m[k]='{%s %s %s}'%(re.sub(r'\.\d+$','',s['n']),bytes(b).rstrip(b'\0').hex(),q);return self.m[k]
def tables(p):
    """{section: [(bytes, relocations)] an entry} of all but code"""
    S,Y,R=elf(p);F=collections.defaultdict(list);out=collections.defaultdict(list)
    for y in Y:
        if y['ty']==2 and y['sh']<len(S): F[y['sh']].append((y['v'],y['sz'],N(y['n'])))
    for v in F.values(): v.sort()
    PL=Places((S,Y,R));place=PL.at
    # a patch's new code with its entry, wherever it stands in its section; the feature tests of .altinstr_aux, three relocations each, likewise
    rep=next((i for i,s in enumerate(S) if s['n']=='.altinstr_replacement'),None)
    def where(y,ad): return place(y['sh'],y['v']+ad) if y['sh'] and y['sh']<0xff00 else N(y['n'])
    def patch(at,n): return S[rep]['d'][at:at+n].hex(),tuple((of-at,t,where(y,ad)) for of,t,y,ad in sorted(R.get(rep,()),key=lambda r:r[0]) if at<=of<at+n)
    for i,s in enumerate(S):
        if s['n']=='.altinstr_aux':
            q=[(t,where(y,ad+(4 if t in(2,4) and y['sh'] and y['sh']<0xff00 else 0))) for of,t,y,ad in sorted(R.get(i,()),key=lambda r:r[0])]
            out['.altinstr_aux']=[('',str(q[k:k+3]),()) for k in range(0,len(q),3)]
    for i,s in enumerate(S):
        if not s['fl']&2 or s['fl']&4 or not s['sz'] or s['n'] in('.eh_frame',) or s['fl']&0x20: continue
        es={'__bug_table':12,'__ex_table':12,'.static_call_sites':8,'__jump_table':16,'.altinstructions':14,'.smp_locks':4}.get(s['n'])
        n=re.sub(r'\.L.*|\.\.L.*','',s['n']);rel=[]
        for of,t,y,ad in sorted(R.get(i,()),key=lambda r:r[0]):
            pc=t in(2,24);base=ad
            tgt=place(y['sh'],y['v']+ad) if y['sh'] and y['sh']<0xff00 else N(y['n'])+('%+d'%ad if ad else '')
            rel.append((of,t,tgt))
        if s['n']=='.altinstructions':
            rs_={of:(y,ad) for of,t,y,ad in R.get(i,())}
            for k in range(0,s['sz'],14):
                y,ad=rs_[k+4];out[n].append(('',s['d'][k+8:k+14].hex(),(str(rel[[o for o,_,_ in rel].index(k)][2]),patch((y['v']+ad if y['ty']==3 else y['v']+ad),s['d'][k+13]))))
            continue
        cut=[y for y in Y if y['sh']==i and y['ty']==1 and y['sz']]
        if cut or not es:      # what no symbol covers, constant by constant
            pts=[a for a in [0]+PL.A.get(i,[]) if a<s['sz'] and not any(y['v']<=a<y['v']+y['sz'] for y in cut)]
            if FAULT=='judge-last': out[n+' without a name']=[]
            out[n+' without a name']+=[x for x in [('',PL.at_(i,a,0,FAULT!='judge-ends'),()) for a in sorted(set(pts))] if not re.match(r'\{\S+  \[\]\}$',x[1])]
            if not cut: continue
        if es and s['sz']%es==0: parts=[(k,k+es,'') for k in range(0,s['sz'],es)]
        elif cut: parts=[(y['v'],y['v']+y['sz'],N(y['n']) if not y['n'].startswith('.L') else '') for y in cut]
        else: parts=[(0,s['sz'],'')]
        seen=set()
        for a,b,nm in parts:
            if (a,b) in seen and not nm: continue
            seen.add((a,b));out[n].append((nm,s['d'][a:b].hex(),tuple((o-a,t,g) for o,t,g in rel if a<=o<b)))
    # a panic's place, (file, length, line, column): the texts' own lines, no code of the unit's; blanked, and counted in PLACES
    def place_(e):
        if not e[2] or isinstance(e[2][0],str): return e
        nm,h,rel=e;b=bytearray.fromhex(h);r=[]
        for o,t,g in rel:
            if isinstance(g,str) and g.startswith('str:') and g.endswith(".rs'"): b[o+8:o+24]=bytes(16);g='a panic\'s place'
            r.append((o,t,g))
        return nm,b.hex(),tuple(r)
    return {k:sorted(map(str,map(place_,v))) for k,v in out.items()}
def funcs(o):
    f=collections.defaultdict(list);cur=None;E_=elf(o);PL=Places(E_);sx={x['n']:i for i,x in enumerate(E_[0]) if x['n']};sl={y['n']:(y['sh'],y['v']) for y in E_[1] if y['n'].startswith('.L') and 0<y['sh']<0xff00 and FAULT!='judge-labels'};wait=[];tx=next((i for i,x in enumerate(E_[0]) if x['n']=='.text'),None);heads={y['v']:N(y['n']) for y in E_[1] if y['ty']==2 and y['sh']==tx}
    ex=[a for s in elf(o)[0] if s['fl']&4 and s['sz'] for a in('-j',s['n'])]
    for l in (run('objdump','-dr','--no-show-raw-insn',*ex,o) if ex else '').split('\n'):
        m=re.match(r'Disassembly of section (\S+):',l)
        if m: raw=m[1];sec=re.sub(r'(?<=\.)_R\w+$',lambda q:N(q[0]),m[1]);continue      # (a section of a function's own has its name)
        m=re.match(r'\s*([0-9a-f]+)(?: <.+>)?:(?!\s+R_X86)',l)
        if m or not l.strip():
            for c,k,t,sh,ad,of in wait: c[k]=(t,PL.at(sh,ad+((int(m[1],16)-of if m else 4) if t in('R_X86_64_PC32','R_X86_64_PLT32') else 0)),'')
            wait.clear()
        m=re.match(r'([0-9a-f]+) <(.+)>:$',l)
        if m and sec in('.altinstr_replacement','.altinstr_aux'): cur=None;continue      # (tables')
        if m and re.match(r'\.Ltmp\d+$',m[2]) and FAULT!='judge-tmp':      # (an assembler's label has a number by its turn: inside a function it is none, else its name is the function's behind it)
            v=int(m[1],16);h=sorted((y['v'],y['sz'],N(y['n'])) for y in E_[1] if y['ty']==2 and 0<y['sh']<len(E_[0]) and E_[0][y['sh']]['n']==raw)
            if any(o<=v<o+z for o,z,_ in h) and cur is not None: continue
            cur=[sec];base=v;f['before '+next((n for o,_,n in h if o>=v),'the end')].append(cur);continue
        if m: cur=[sec];base=int(m[1],16);f[N(m[2])].append(cur);continue
        if cur is None or not l.strip(): continue
        m=re.match(r'\s*[0-9a-f]+:\s+(R_\S+)\s+(\S+)',l)
        if m:
            s=re.match(r'(.+?)([-+]0x[0-9a-f]+)?$',m[2])
            if s[1]=='.text':
                k=int(s[2] or '0',16)+(4 if m[1] in('R_X86_64_PC32','R_X86_64_PLT32') else 0)
                if k in heads: cur.append((m[1],heads[k],'-0x4' if m[1] in('R_X86_64_PC32','R_X86_64_PLT32') else ''));continue
            if s[1] in sx or s[1] in sl:      # (a constant's or a string's label, `.LC0`, `.LCPI0_0`: by its place too)
                sh,v=sl[s[1]] if s[1] in sl else (sx[s[1]],0);wait.append((cur,len(cur),m[1],sh,v+int(s[2] or '0',16),int(re.match(r'\s*([0-9a-f]+):',l)[1],16)));cur.append(None);continue
            cur.append((m[1],N(s[1]) if not s[1].startswith('.') else re.sub(r'\.L\S*|\.\d+$','',s[1]),'' if s[1].startswith('.') else s[2] or ''));continue
        m=re.match(r'\s*([0-9a-f]+):\s+(.*)$',l)
        if m:
            t=re.sub(r'\s+#.*$','',m[2]);t=re.sub(r'\b([0-9a-f]+) <([^>]+?)(\+0x[0-9a-f]+)?>',lambda q:'<%s%s>'%(N(q[2]),q[3] or ''),t)
            cur.append(('@',t.strip(),int(m[1],16)-base))
    for v in f.values():
        for c in v:
            while c and (c[-1][1] if isinstance(c[-1],tuple) and c[-1][0]=='@' else c[-1]) in('nop',) or c and isinstance(c[-1],tuple) and c[-1][0]=='@' and re.match(r'(nop|cs nop|int3|xchg +%ax,%ax|data16)',c[-1][1]): c.pop()
            at={x[2]:k for k,x in enumerate([y for y in c if isinstance(y,tuple) and y[0]=='@'])};k=0
            while k<len(c):
                x=c[k]
                if isinstance(x,tuple) and x[0]=='@':
                    t=x[1]
                    # a place in the function itself, by its instruction; a call by a symbol and a call within the section alike
                    m=re.search(r'<(.+?)\+(0x[0-9a-f]+)>$',t)
                    if m and re.match(r'j|call|loop|xbegin',t) and int(m[2],16) in at: t=t[:m.start()]+'#%d'%at[int(m[2],16)]
                    n=c[k+1] if k+1<len(c) else None
                    if isinstance(n,tuple) and n[0] in('R_X86_64_PLT32','R_X86_64_PC32') and (q:=re.match(r'((?:cs )?(?:call|jmp|j\w+))\b',t)) and n[2]=='-0x4': t=q[1]+' <'+n[1]+'>';del c[k+1]
                    c[k]=re.sub(r'^(j\w+|call) +',r'\1 ',t)
                k+=1
    return f
def ends(a,b):
    """How many places two copies of a function differ in that can both be the same (Place's ALSO), and in nothing else; None where in more. What stands behind an end is the order of the objects. C2R_LISTS_FAULT judge-ends: not asked"""
    if len(a)!=len(b) or FAULT=='judge-ends': return None
    n=0
    for x,y in zip(a,b):
        if x==y: continue
        if not (isinstance(x,tuple) and isinstance(y,tuple) and len(x)==len(y)==3 and (x[0],x[2])==(y[0],y[2]) and getattr(x[1],'also',frozenset())&getattr(y[1],'also',frozenset())): return None
        n+=1
    return n
def shapes(o):
    """{section: its sorted (type, flags, entry size, alignment)} of what a program loads; an alignment of 0 is one of 1"""
    out=collections.defaultdict(set)
    for s in elf(o)[0]:
        if s['fl']&2 and s['sz']: out[re.sub(r'\.L.*|\.\.L.*','',re.sub(r'_R\w+$',lambda m:N(m[0]),s['n']))].add((s['ty'],s['fl'],s['es'],max(s['al'],1)))
    return {k:sorted(v) for k,v in out.items()}
def syms(o,*a): return sorted((l.split()[-2],N(l.split()[-1])) for l in run('nm',*a,o).split('\n') if l.strip())
def one(u):
    unit(u)
    if not os.path.exists(f'{D}/{u}.{B}.o'): return u,0,0,['no object'],0,'',[]
    w,s=(f'{D}/{u}.{v}.o' for v in(A,B))
    g=lambda o:sorted((l.split()[-2],l.split()[-1]) for l in run('nm','-g',o).split('\n') if l.strip() and l.split()[-2]!='U' and not MADE.match(l.split()[-1]));ud=lambda o:{x[1] for x in syms(o,'-u')}
    a,b=funcs(w),funcs(s);S=lambda x:sorted(map(str,x));bad=[]
    if g(w)!=g(s): bad.append(('globals',sorted(set(g(w))^set(g(s)))[:4]))
    if ud(w)!=ud(s): bad.append(('undefined',sorted(ud(w)^ud(s))[:4]))
    same=[n for n in a if n in b and S(a[n])==S(b[n])];d=[n for n in a if n in b and S(a[n])!=S(b[n])]
    en={n:ends(a[n][0],b[n][0]) for n in d if len(a[n])==len(b[n])==1};d=[n for n in d if en.get(n) is None];same+=[n for n in en if en[n] is not None]
    if d: bad.append(('differ',d[:6]))
    # a copy of a function that nothing in its object names or calls (rustc leaves a generic one's, all its calls inlined)
    def dead(o,f,ns):
        S_,Y,R=elf(o);code={i for i,x in enumerate(S_) if x['fl']&4};at={(y['sh'],y['v']):N(y['n']) for y in Y if y['ty']==2};named=set()
        for sec,rs_ in R.items():
            for of,t,y,ad in rs_:
                n=N(y['n']) if y['ty']!=3 else at.get((y['sh'],ad+(4 if t in(2,4) else 0)))
                if n: named.add(n)
        for n,cs in f.items():
            for c in cs:
                for l in c[1:]:
                    if isinstance(l,str): named|={q for q in re.findall(r'<(.+?)>$',l) if q!=n}
        return {n for n in ns if n not in named}
    oa=set(a)-set(b);ob=set(b)-set(a);da=dead(w,a,oa) if DEAD and oa else set();db=dead(s,b,ob) if DEAD and ob else set()
    if (oa-da)|(ob-db): bad.append(('only',sorted(oa-da)[:6],sorted(ob-db)[:6]))
    x,y=tables(w),tables(s);t=[k for k in sorted(set(x)|set(y)) if x.get(k)!=y.get(k)]
    if t: bad.append(('sections',t))
    x_,y_=shapes(w),shapes(s);t=[(k,x_[k],y_[k]) for k in sorted(set(x_)&set(y_)) if x_[k]!=y_[k]]
    if t: bad.append(('type, flags, entry size, alignment of',t[:4]))
    return u,len(a),len(same),bad,len(da)+len(db),' '.join('%s:%d'%(re.sub(r'(\._R\w+)$','',k),len(v)) for k,v in sorted(x.items()) if v),['%s:%s'%(u,n) for n in en if en[n] is not None]

def code():
    if MORE:
        unit(MORE[0]);a,b=(funcs(f'{D}/{MORE[0]}.{v}.o') for v in(A,B))
        for n in MORE[1:]:
            for x,y in zip(a.get(n) or [[]],b.get(n) or [[]]): print('\n'.join(difflib.unified_diff(list(map(str,x)),list(map(str,y)),A+' '+n,B+' '+n,n=3,lineterm='')))
        return 0
    us=[os.path.basename(w)[:-len(A)-3] for w in sorted(glob.glob(f'{D}/*.{A}.o'))]
    if J>1:
        with cf.ProcessPoolExecutor(J) as p: R=list(p.map(one,us))
    else: R=list(map(one,us))
    for u,n,_,bad,dead,secs,_ in R:
        if bad: print('  ',u,'DIFFERS',str(bad)[:500])
        elif len(R)<20: print('  ',u,n,'functions, sections',secs[:160],'| the same')
    k=D+'/kernel.o';held={s['n']:s['sz'] for s in elf(k)[0] if s['fl']&2 and s['sz'] and not s['n'].startswith('.note')} if os.path.exists(k) else {}
    if held: print("   the crate's object holds",held)
    n=sum(r[1] for r in R);bad=[r[0] for r in R if r[3]]
    print('   units',len(R),'differ',len(bad),'| functions',n,'the same',sum(r[2] for r in R),*(['| copies that nothing calls, left out',sum(r[4] for r in R)] if DEAD else []),*(['| ends or objects without a byte, read as the same:',' '.join(e for r in R for e in r[6])] if any(r[6] for r in R) else []))
    return int(bool(bad or held) or not n)

def differ():
    unit(MORE[0]);a,b=(funcs(f'{D}/{MORE[0]}.{v}.o') for v in(A,B));print('\n'.join(n for n in sorted(set(a)|set(b)) if sorted(map(str,a.get(n,[])))!=sorted(map(str,b.get(n,[])))));return 0

PA,PB,CC=(MORE[0],MORE[1],MORE[2:]) if MODE=='shims' else ('','',[])
und=lambda o:{l.split()[-1] for l in run('nm','-u',o).splitlines()}
canon=lambda n:re.sub(r'^(c2r_(?:asm|stmt|imm))_(?:[0-9a-f]{8}|kernel)_',r'\1_#_',n)
def used(shim,to,names):
    keep,r=True,[]
    for l in open(shim):
        m=re.match(r'/\* c2r-(entry (\S+)|aliases) \*/',l)
        if m: keep=m[2] is None or m[2] in names
        if keep: r.append(l)
    open(to,'w').writelines(r)
def cc(src,o): subprocess.run(CC+['-w','-c','-x','cpp-output',src,'-o',o],check=True)
def fns(o):
    """{symbol: (its function's name, {function or object: its code, or bytes, and the entries of tables that name it} of all it reaches in the object)}"""
    at=collections.defaultdict(list);sy={};code={}
    for y in elf(o)[1]:
        if y['ty'] in(1,2) and 0<y['sh']<0xff00: at[y['sh'],y['v'],y['ty']].append(y['n']);sy[y['n']]=(y['sh'],y['v'],y['ty'])
    nm={n:N(min(at[a],key=lambda n:(n.startswith('c2r_'),n))) for n,a in sy.items()};by={N(n):m for n,m in nm.items()}
    words=lambda x:re.sub(r'[\w.$#]+',lambda q:by.get(q[0],q[0]),str(x));held=lambda l:{q for q in re.findall(r'[\w.$#]+',l) if q in names};names=set(nm.values())
    for n,cs in (funcs(o) if sy else {}).items(): code.setdefault(words(n),[]).extend(words(x) for c in cs if c[0]=='.text' or FAULT!='judge-text' for x in c)
    for sec,es in (tables(o) if sy and FAULT!='judge-tables' else {}).items():
        for l in map(words,es):
            for n in held(l): code.setdefault(n,[]).append(sec+' '+l)
    def reach(n):
        s,t={},[n]
        while t:
            x=t.pop()
            if x in s or x not in code: continue
            s[x]=code[x];t+=[m for l in code[x] for m in held(l)]
        return s
    return {n:(nm[n],reach(nm[n])) for n,a in sy.items() if a[2]==2}
def shims():
    K={};twice=0
    for f in sorted(glob.glob(D+'/kernel.*.shim.c')):
        cc(f,f[:-2]+'.o')
        for n,x in fns(f[:-2]+'.o').items():
            if n.startswith('c2r_'):
                if n in K: print('   twice in the crate:',n);twice+=1
                K[n]=x
    bad=twice;tot=0
    for a in sorted(glob.glob(f'{D}/*.{A}.o')):
        u=os.path.basename(a)[:-len(A)-3];sh=lambda v:f'{PA if v==A else PB}/{u}.shim.c'
        if not os.path.exists(sh(A)): continue
        r=[]
        for v in (A,B):
            o=f'{D}/{u}.{v}.o';n={x for x in und(o) if re.match(r'c2r_(asm|stmt|imm)_',x)};s=f'{D}/{u}.{v}.shim';used(sh(v),s+'.c',n);cc(s+'.c',s+'.o');f=fns(s+'.o')
            r.append(({canon(x):(f.get(x) or (K.get(x) if v==B else None) or 'MISSING') for x in n},{x for x in n if x in K and v==B},{x for x in f if x in K}))
        (x,_,_),(y,k,tw)=r;d=[n for n in sorted(set(x)|set(y)) if x.get(n)!=y.get(n) or x.get(n)=='MISSING'];bad+=len(d)+len(tw);tot+=len(x)
        print('  ',u,'entries',len(x),len(y),"the crate's",len(k),'| the same' if not d and not tw else '| DIFFER %s %s'%(d,tw))
    print('   shim entries',tot,'faults',bad);return int(bool(bad) or not tot)

if __name__=='__main__': sys.exit({'code':code,'differ':differ,'shims':shims}[MODE]())
