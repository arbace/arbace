#!/usr/bin/env python3
"""pipe-search.py: the pipes of shell scripts whose reader may leave before the writer has done.

  python3 -I pipe-search.py [--all] [--tsv] PATH...       PATH: a script (read whatever its name is) or a folder (searched for scripts)
  python3 -I pipe-search.py --self-test control.txt       the search over its own controls

In `WRITER | grep -q X`, grep leaves at the first match. A writer that still writes then dies by SIGPIPE, and under `set -o pipefail` the
pipe's status is 141 though X is there. It comes now and then, the oftener the more the writer writes. Behind a `!` the killed writer
turns "it is there" into "it is not".

The search reads the scripts with a parser of its own (commands, functions, $( ), <( ), >( ), here-documents, the text of `bash -c '..'`),
follows `.` and `source` for functions and options, and says for each pipe where its status goes. It runs nothing and writes nothing.
README.md says what the columns mean and what the search does not see.

Standard library only. Status: 0 all read, 1 a script could not be read or a control failed, 2 wrong use."""
import bisect,collections,os,re,signal,sys
class P:
    def __init__(s,t,line=1): s.t=t; s.i=0; s.n=len(t); s.line0=line; s.here=[]; s.docs=[]; s.nl=[k for k,c in enumerate(t) if c=='\n']
    def ln(s,i): return s.line0+bisect.bisect_left(s.nl,i)
    def err(s,m): raise SyntaxError(f'line {s.ln(s.i)}: {m}: {s.t[s.i:s.i+60]!r}')
    def ws(s):
        while s.i<s.n:
            c=s.t[s.i]
            if c in ' \t\r': s.i+=1
            elif c=='\\' and s.t[s.i:s.i+2]=='\\\n': s.i+=2
            elif c=='#':
                while s.i<s.n and s.t[s.i]!='\n': s.i+=1
            else: return
    def newline(s):
        s.i+=1
        for d,strip,quoted in s.here:
            b0=s.i
            while s.i<s.n:
                j=s.t.find('\n',s.i); j=s.n if j<0 else j; l=s.t[s.i:j]; s.i=min(j+1,s.n)
                if (l.lstrip('\t') if strip else l)==d: break
            s.docs.append((s.ln(b0),s.t[b0:s.i],quoted))
        s.here=[]
    def nls(s):
        while True:
            s.ws()
            if s.i<s.n and s.t[s.i]=='\n': s.newline()
            else: return
    def dq(s,subs):
        s.i+=1
        while s.i<s.n:
            c=s.t[s.i]
            if c=='\\': s.i+=2
            elif c=='"': s.i+=1; return
            elif c=='$': s.dollar(subs,True)
            elif c=='`': s.bt(subs)
            else: s.i+=1
        s.err('open "')
    def bt(s,subs):
        a=s.i+1; s.i+=1
        while s.i<s.n and s.t[s.i]!='`': s.i+=2 if s.t[s.i]=='\\' else 1
        q=P(re.sub(r'\\([`$\\])',r'\1',s.t[a:s.i]),s.ln(a)); s.i+=1; subs.append(('cmd',q.lst()))
    def sub(s):
        l=s.lst(); s.nls()
        if s.t[s.i:s.i+1]!=')': s.err('expected )')
        s.i+=1; return l
    def arith(s,subs,end):
        d=0
        while s.i<s.n:
            if d==0 and s.t.startswith(end,s.i): s.i+=len(end); return
            c=s.t[s.i]
            if c=='(' : d+=1; s.i+=1
            elif c==')': d-=1; s.i+=1
            elif c=='$': s.dollar(subs,True)
            elif c=='"': s.dq(subs)
            elif c=='`': s.bt(subs)
            else: s.i+=1
        s.err('open ((')
    def dollar(s,subs,q=False):
        t=s.t; i=s.i
        if t.startswith('$((',i):
            m=len(subs)
            try: s.i+=3; s.arith(subs,'))'); return
            except SyntaxError: s.i=i; del subs[m:]
        if t.startswith('$(',i): s.i+=2; subs.append(('cmd',s.sub()))
        elif t.startswith("$'",i) and not q:
            s.i+=2
            while t[s.i]!="'": s.i+=2 if t[s.i]=='\\' else 1
            s.i+=1
        elif t.startswith('${',i):
            s.i+=2
            while s.i<s.n:
                c=t[s.i]
                if c=='}': s.i+=1; return
                if c=='\\': s.i+=2
                elif c=='"': s.dq(subs)
                elif c=="'" and not q: s.i=t.index("'",s.i+1)+1
                elif c=='$': s.dollar(subs,q)
                elif c=='`': s.bt(subs)
                else: s.i+=1
        else: s.i+=1
    def word(s):
        a=s.i; subs=[]; t=s.t
        while s.i<s.n:
            c=t[s.i]
            if c in ' \t\n;': break
            if c=='\\': s.i+=2; continue
            if c=="'": s.i=t.index("'",s.i+1)+1; continue
            if c=='"': s.dq(subs); continue
            if c=='$': s.dollar(subs); continue
            if c=='`': s.bt(subs); continue
            if c in '<>':
                if t[s.i:s.i+2] in('<(','>('): k_='out' if t[s.i]=='>' else 'proc'; s.i+=2; subs.append((k_,s.sub())); continue
                if s.i>a and not re.fullmatch(r'\d+|\{\w+\}|&',t[a:s.i]): break
                if t.startswith('<<<',s.i): s.i+=3; s.ws(); a2=s.word(); subs+=a2[2]; break
                if t.startswith('<<',s.i):
                    s.i+=2; strip=t[s.i]=='-'; s.i+=strip; s.ws(); b=s.i
                    while t[s.i] not in ' \t\n;|&<>)': s.i+=1
                    d=re.sub(r"['\"\\]",'',t[b:s.i]); s.here.append((d,strip,d!=t[b:s.i])); break
                s.i+=1
                while t[s.i] in '>&|<' and t[s.i:s.i+2] not in('<(','>('): s.i+=1
                s.ws(); a2=s.word()
                if a2: subs+=a2[2]
                break
            if c=='&':
                if s.i==a and t.startswith('&>',s.i): s.i+=1; continue
                break
            if c in '|)': break
            if c=='(':
                if re.search(r'(^|\s)[A-Za-z_]\w*(\[[^]]*\])?\+?=$',t[a:s.i]):
                    s.i+=1
                    while True:
                        s.nls()
                        if t[s.i]==')': s.i+=1; break
                        w=s.word()
                        if w is None: s.i+=1
                        else: subs+=[('arr' if k=='cmd' else k,l) for k,l in w[2]]
                    continue
                if s.i>a and t[s.i-1] in '@?*+!':
                    s.i+=1; d=1
                    while d: d+=(t[s.i]=='(')-(t[s.i]==')'); s.i+=1
                    continue
                break
            s.i+=1
        return (t[a:s.i],a,subs) if s.i>a else None
    END={'then','do','done','fi','elif','else','esac','}'}
    PW=re.compile(r"[^\s;|&()<>'\"$`\\]+(?=[\s;|&()<>]|$)")
    def peekw(s): m=s.PW.match(s.t,s.i); return m.group() if m else ''
    def lst(s):
        out=[]
        while True:
            s.nls()
            if s.i>=s.n: return out
            if s.t[s.i]==')' or s.t[s.i:s.i+2] in(';;',';&') or s.peekw() in s.END: return out
            if s.t[s.i]==';': s.i+=1; continue
            ao=s.andor(); out.append(ao); s.ws()
            if s.i<s.n and s.t[s.i]=='&': ao['bg']=1; s.i+=1
            elif s.i<s.n and s.t[s.i]==';' and s.t[s.i:s.i+2] not in(';;',';&'): s.i+=1
    def andor(s):
        r=dict(p=[s.pipe()],o=[])
        while True:
            s.ws()
            if s.t[s.i:s.i+2] in('&&','||'): r['o'].append(s.t[s.i:s.i+2]); s.i+=2; s.nls(); r['p'].append(s.pipe())
            else: return r
    def pipe(s):
        s.ws(); a=s.i; neg=False
        while s.peekw() in('!','time'): neg^=s.peekw()=='!'; s.i+=len(s.peekw()); s.ws()
        r=dict(neg=neg,c=[s.cmd()])
        while True:
            s.ws()
            if s.t[s.i:s.i+1]=='|' and s.t[s.i:s.i+2]!='||': s.i+=2 if s.t[s.i:s.i+2]=='|&' else 1; s.nls(); r['c'].append(s.cmd())
            else: r['txt']=s.t[a:s.i]; r['ln']=s.ln(a); return r
    def need(s,w):
        s.nls()
        while s.t[s.i:s.i+1]==';': s.i+=1; s.nls()
        if s.peekw()!=w: s.err('expected '+w)
        s.i+=len(w)
    def redirs(s,c):
        while True:
            s.ws()
            if s.i<s.n and re.compile(r'\d*[<>]|&>').match(s.t,s.i): c['subs']+=s.word()[2]
            else: return
    def arg(s,c):
        x=s.word()
        if x is None: s.err('word')
        c['subs']+=[('arg',l) if k=='cmd' else (k,l) for k,l in x[2]]
    def cmd(s):
        s.ws(); a=s.i; w=s.peekw(); c=dict(k='simple',ln=s.ln(a),subs=[],w=[]); t=s.t
        if t.startswith('((',a):
            try: s.i+=2; s.arith(c['subs'],'))'); c['k']='arith'; s.redirs(c); c['txt']=t[a:s.i]; return c
            except SyntaxError: s.i=a; c['subs']=[]
        if t[a:a+1]=='(': s.i+=1; c['k']='group'; c['body']=s.sub(); s.redirs(c)
        elif w=='{': s.i+=1; c['k']='group'; c['body']=s.lst(); s.need('}'); s.redirs(c)
        elif w=='coproc':
            s.i+=6; s.ws(); m=re.compile(r'[A-Z_]+(?=\s*[{(])').match(t,s.i)
            if m: s.i=m.end()
            return s.cmd()
        elif w=='[[':
            c['k']='test'; s.i+=2
            while True:
                s.nls()
                if t.startswith(']]',s.i): s.i+=2; break
                while s.i<s.n and t[s.i] not in ' \t\n':
                    ch=t[s.i]
                    if ch=='\\': s.i+=2
                    elif ch=="'": s.i=t.index("'",s.i+1)+1
                    elif ch=='"': s.dq(c['subs'])
                    elif ch=='$': s.dollar(c['subs'])
                    elif ch=='`': s.bt(c['subs'])
                    else: s.i+=1
            s.redirs(c)
        elif w=='if':
            c['k']='if'; c['conds']=[]; c['bodies']=[]; s.i+=2; c['conds'].append(s.lst()); s.need('then'); c['bodies'].append(s.lst())
            while True:
                s.nls(); v=s.peekw()
                if v=='elif': s.i+=4; c['conds'].append(s.lst()); s.need('then'); c['bodies'].append(s.lst())
                elif v=='else': s.i+=4; c['bodies'].append(s.lst())
                else: s.need('fi'); break
            s.redirs(c)
        elif w in('while','until'):
            c['k']='loop'; c['until']=w=='until'; s.i+=5; c['conds']=[s.lst()]; s.need('do'); c['bodies']=[s.lst()]; s.need('done'); s.redirs(c)
        elif w in('for','select'):
            c['k']='for'; s.i+=len(w); s.ws()
            if t.startswith('((',s.i): s.i+=2; s.arith(c['subs'],'))'); s.ws()
            while True:
                s.ws()
                if t[s.i]=='\n': s.newline(); break
                if t[s.i]==';': s.i+=1; break
                if s.peekw()=='do': break
                s.arg(c)
            s.nls(); c['conds']=[]; b=s.peekw()=='{'                  # for x in a; { echo; }: bash takes it too
            s.need('{' if b else 'do'); c['bodies']=[s.lst()]; s.need('}' if b else 'done'); s.redirs(c)
        elif w=='case':
            c['k']='case'; s.i+=4; s.ws(); s.arg(c); s.need('in'); c['conds']=[]; c['bodies']=[]
            while True:
                s.nls()
                if s.peekw()=='esac': s.i+=4; break
                if t[s.i]=='(': s.i+=1
                while True:
                    s.ws()
                    if t[s.i]==')': s.i+=1; break
                    if t[s.i] in '|\n': s.i+=1; continue
                    if s.word() is None: s.err('case pattern')
                c['bodies'].append(s.lst()); s.nls()
                for e in(';;&',';;',';&'):
                    if t.startswith(e,s.i): s.i+=len(e); break
            s.redirs(c)
        else:
            m=re.compile(r'(?:function\s+)?([\w:.@/+-]+)\s*\(\s*\)').match(t,a) or re.compile(r'function\s+([\w:.@/+-]+)').match(t,a)
            if m: s.i=m.end(); s.nls(); c['k']='func'; c['name']=m.group(1); c['body']=s.cmd()
            else:
                while True:
                    s.ws(); x=s.word() if s.i<s.n else None
                    if x is None:
                        if s.i<s.n and t[s.i] in '<>(': s.err('redir or (')
                        break
                    c['w'].append(x[0]); c['subs']+=x[2]
                if not c['w']: s.err('empty command')
        c['txt']=t[a:s.i]; return c
ASG=re.compile(r'[A-Za-z_]\w*(\[[^]]*\])?\+?=')
REDIR=re.compile(r'\d*[<>]|&>')
SHELL=re.compile(r'#!\s*\S*(/|\benv\s+(-S\s+)?(\S+=\S+\s+)*|busybox\s+)(ba|da|a|k|mk)?sh\b')
GREP=('grep','egrep','fgrep','zgrep'); AWK=('awk','gawk','mawk','nawk')
def unq(x): return re.sub(r'\\(.)',r'\1',re.sub(r"[\"']",'',x))
def head_(c):
    """a simple command's words without redirections, assignments and the commands that only start another"""
    w=[x for x in c['w'] if not REDIR.match(x)]
    while w and ASG.match(w[0]): w=w[1:]
    while w and w[0].split('/')[-1] in('command','busybox','exec','env','nice','builtin','timeout','nohup','setsid','stdbuf','taskset','sudo'):
        h=w[0].split('/')[-1]; w=w[1:]
        while w and (ASG.match(w[0]) or w[0].startswith('-')): w=w[2:] if h in('nice','timeout') and w[0] in('-n','-s','-k') else w[1:]
        if h in('timeout','taskset'): w=w[1:]
    return w
class Scope:
    """what a script sees while its pipes are judged: the functions that leave a pipe early"""
    def __init__(s,fun=None): s.fun=fun or {}
def fileargs(h,w):
    """the words of a reader's command that are files: a reader with one reads no pipe"""
    if any(re.match(r'\d*<',x) for x in w): return ['<']
    v=[x for x in w[1:] if not re.match(r'\d*[<>]|&>',x)]; r=[]; i=0; pat=h in('grep','egrep','fgrep','zgrep','sed','awk','gawk','mawk')
    while i<len(v):
        x=v[i]
        if x=='--': r+=v[i+1:]; break
        if x=='-': i+=1; continue
        if x.startswith('-') and len(x)>1:
            if h in('grep','egrep','fgrep','zgrep') and re.match(r'-[A-Za-z]*[ef]$',x): pat=False; i+=2; continue
            if h in('grep','egrep','fgrep','zgrep') and re.match(r'-[A-Za-z]*[mABC]$',x): i+=2; continue
            if h=='sed' and re.match(r'-[A-Za-z]*[ef]$',x): pat=False; i+=2; continue
            if h in('awk','gawk','mawk') and x in('-F','-v'): i+=2; continue
            if h in('awk','gawk','mawk') and x=='-f': pat=False; i+=2; continue
            if h=='head' and re.match(r'-[nc]$',x): i+=2; continue
            i+=1; continue
        r.append(x); i+=1
    r=r[1:] if pat else r
    return [x for x in r if x!='-' and not (h in('awk','gawk','mawk') and ASG.match(x))]
OWN=('cmp','diff','sort -c','loop:fails')               # they leave early only with a failure of their own, and the pipe has that status
def grep_early(w):
    got=''; i=0
    while i<len(w) and w[i]!='--':
        x=w[i]; i+=1
        if x[:2]=='--':
            if x in('--quiet','--silent'): return 'grep -q'
            if x[:11]=='--max-count': got='grep -m'
            if x[:12]=='--files-with': got=got or 'grep -l'
        elif x[:1]=='-':
            for k,c in enumerate(x[1:]):
                if c=='q': return 'grep -q'
                if c in 'lL': got=got or 'grep -l'
                if c=='m': got='grep -m'
                if c in 'efmABCdD': i+=k==len(x)-2; break        # its argument: the rest of the word, or the next one
    return got
def early(c,S,seen=()):
    """how the reader c leaves its input before the end; '' when it reads all or reads none of it"""
    if c['k'] in('group','if','case','for'):
        got=''
        for l in [c['body']] if c['k']=='group' else c['conds']+c['bodies']:
            for ao in l:
                for p in ao['p']:
                    if drains(p['c'][0]): return ''      # behind an early one too: { head -c N > F; cat > G; }
                    e=early(p['c'][0],S,seen)
                    if e and not e.startswith('no-stdin') and e not in OWN: got=got or c['k']+':'+e
        return got
    if c['k']=='loop': return leaves(c['conds']+c['bodies'],0)
    if c['k']!='simple' or any(re.match(r'0?<',x) for x in c['w']): return ''
    w=head_(c)
    if not w: return ''
    h=w[0].split('/')[-1].strip('"\''); a=' '.join(w[1:])
    if (h in GREP or h in AWK or h in('head','sed')) and fileargs(h,w): return ''
    if h in GREP:
        return grep_early(w[1:])
    if h=='head': return '' if re.search(r'(-n|-c|--lines=|--bytes=) ?-',a) else 'head'
    if h=='sed': return 'sed q' if re.search(r'(^|[;{\s\'"/\d$}])[qQ]\s*\d*($|[;}\'"\s])',a) else ''
    if h in AWK:
        z=re.sub(r'"(\\.|[^"\\])*"','""',a)
        return 'awk exit' if re.search(r'\bexit\b',re.sub(r'\bEND *\{.*','',z,flags=re.S)) else ''
    if h=='sort': return 'sort -c' if any(re.match(r'-[a-zA-Z]*[cC]|--check',x) for x in w[1:]) else ''
    if h=='mapfile' or h=='readarray': return h+' -n' if '-n' in w else ''
    if h=='read': return '' if '-d' in w and unq(w[w.index('-d')+1])=='' else 'read'
    if h in('cmp','diff'): return h
    if h=='dd': return 'dd count' if re.search(r'\bcount=',a) else ''
    if h in('od','xxd','hexdump') and re.search(r'-[a-zA-Z]*[Nln] ?\d',a): return h+' N'
    if h in('true',':','false','test','[','echo','printf'): return 'no-stdin:'+h
    if h in('bash','sh') and '-c' in w and re.search(r'\b(head|grep -q|exit|read)\b',a): return 'sh -c'
    if h in S.fun and h not in seen: return 'function '+h+': '+S.fun[h]
    return ''
def leaves(ls,d):
    """how a loop behind a pipe leaves it before its end: with status 0 (break, exit 0) or with its own failure"""
    r=''
    for l in ls:
        for ao in l:
            for p in ao['p']:
                for c in p['c'] if len(p['c'])==1 else []:
                    if c['k']=='simple':
                        w=head_(c); h=w[0] if w else ''
                        if h=='break' and (int(w[1]) if len(w)>1 and w[1].isdigit() else 1)>d: return 'loop:break'
                        if h in('exit','return'):
                            if len(w)>1 and w[1]=='0' : return 'loop:'+h+' 0'
                            r='loop:fails' if len(w)>1 and w[1].isdigit() else 'loop:'+h+' ?'
                    elif c['k']=='group' and c['txt'][:1]=='{': r=leaves([c['body']],d) or r
                    elif c['k'] in('if','case'): r=leaves(c['conds']+c['bodies'],d) or r
                    elif c['k'] in('loop','for'): r=leaves(c['conds']+c['bodies'],d+1) or r
                    if r and not r.startswith('loop:f') : return r
    return r
def drains(c):
    if c['k']=='loop': return not leaves(c['conds']+c['bodies'],0)
    if c['k']!='simple': return False
    w=head_(c)
    return bool(w) and w[0] in('cat','sort','tr','cut','wc','tac','uniq','sha256sum','xargs','tee','tail','paste') and not any(re.match(r'0?<',x) for x in c['w'])
def fun_early(c,S):
    e=early(c['body'],S,(c['name'],))
    return re.sub(r'^(group|if|case|for):','',e) if e and not e.startswith('no-stdin') else ''
def commands(l,fn='',sub=False):
    """every command below a list, with the function it stands in and whether a subshell runs it"""
    for ao in l:
        for p in ao['p']:
            for c in p['c']:
                u=sub or len(p['c'])>1; yield c,fn,u
                g=c['name'] if c['k']=='func' else fn
                if c['k']=='func': yield from commands([dict(p=[dict(c=[c['body']])])],g,u)
                elif c['k']=='group': yield from commands(c['body'],g,u or c['txt'][:1]=='(')
                for x in c.get('conds',[])+c.get('bodies',[]): yield from commands(x,g,u)
                for _,x in c.get('subs',[]): yield from commands(x,g,True)
def options(l):
    """errexit (e) and pipefail (p) as the lists' own shell sets them; what a subshell sets is its own"""
    o=set()
    for c,_,sub in commands(l):
        w=[unq(x) for x in c['w'] if not REDIR.match(x)] if c['k']=='simple' and not sub else []
        if w[:1]==['set']:
            for i,x in enumerate(w[1:]):
                if x=='--': break
                if x[:1]=='-' and 'e' in x[1:]: o.add('e')
                if re.match(r'-[a-z]*o$',x) and i+2<len(w): o|={'errexit':{'e'},'pipefail':{'p'}}.get(w[i+2],set())
        elif w[:1]==['shopt'] and 'o' in ''.join(x for x in w[1:] if x[:1]=='-') and 's' in ''.join(x for x in w[1:] if x[:1]=='-'):
            o|={k for n,k in(('errexit','e'),('pipefail','p')) if n in w}
    return ''.join(sorted(o))
# --- where a pipe's status goes
def brief(x,n=70): return re.sub(r'\s+',' ',x)[:n]
def text(l): return brief(l[0]['p'][0]['txt']) if l else ''
def walk(l,ctx,out,fn,S,loc=''):
    for i,ao in enumerate(l):
        last=i==len(l)-1; nxt='' if last else l[i+1]['p'][0]['txt']
        if last: c=ctx
        elif re.search(r'(cmd|arg|arr|proc|out) lost|^inner|^x=',ctx): c='inner'
        else: c='statement'
        if ao.get('bg'): c='background'
        elif re.search(r'\$\?|PIPESTATUS',nxt): c='asked by the next '+('PIPESTATUS' if 'PIPESTATUS' in nxt else '$?')
        for j,p in enumerate(ao['p']):
            pc='andor '+' '.join(ao['o'][j:])+' {'+brief(ao['p'][j+1]['txt'])+'}' if j<len(ao['o']) else c
            wpipe(p,('NOT ' if p['neg'] else '')+pc,out,fn,S,loc)
def wpipe(p,pc,out,fn,S,loc):
    n=len(p['c'])
    def hit(c,e,k): out.append(dict(line=p['ln'],at=c['ln'],fn=fn,ctx=pc,reader=e,pipe=p['txt'],one=k>0 and one_line(p['c'][k-1]),loc=loc))
    for k,c in enumerate(p['c']):
        if k:
            e=early(c,S)
            if e: hit(c,e,k)
        for kd,l in c.get('subs',[]):
            if kd=='out' and l:
                e=early(l[0]['p'][0]['c'][0],S)
                if e: hit(c,'>( '+e,0)
        cc=pc if n==1 else 'stage of ['+pc+']'; K=c['k']
        for kd,l in c['subs']:
            asg=K=='simple' and kd=='cmd' and all(ASG.match(x) or REDIR.match(x) for x in c['w'])
            walk(l,'x=$() '+cc if asg else kd+' lost',out,fn,S,loc+options(l))
        if K=='group': walk(c['body'],cc,out,fn,S,loc+options(c['body']) if c['txt'][:1]=='(' else loc)
        elif K=='func': walk([dict(p=[dict(neg=False,c=[c['body']],txt=c['body'].get('txt',''),ln=c['ln'])],o=[])],'function-last',out,c['name'],S,loc)
        elif K in('if','loop','for','case'):
            for i,x in enumerate(c['conds']): walk(x,('if {' if K=='if' else 'until {' if c.get('until') else 'while {')+text(c['bodies'][i])+'}',out,fn,S,loc)
            for x in c['bodies']: walk(x,cc if K in('if','case') else 'loop-last '+cc,out,fn,S,loc)
def one_line(c):
    """a writer that writes one line at most: a reader by lines can decide only when the line's end is there, and that is the last write"""
    if c['k']!='simple': return False
    w=[unq(x) for x in head_(c)]; h=w[0].split('/')[-1] if w else ''; a=' '.join(w[1:])
    if h in('tail','head'): return bool(re.match(r'(-n ?1|-1)( |$)',a)) and len(fileargs('head',w))<2
    if h=='sed': return bool(re.match(r'-n (1p|\$p)( |$)',a))
    if h in('echo','printf'): return not re.search(r'[$`]|\\n.',a)
    return h in('date','uname','basename','dirname','pwd','id','nproc') or h=='wc' and len([x for x in w[1:] if x[:1]!='-'])<2
# --- the scripts and the options in force
class Script:
    def __init__(s,name,t):
        s.name=name; s.t=t; s.bad=''; s.tree=[]; s.docs=[]; s.srcs=[]; s.blind=0
        try:
            p=P(t); s.tree=p.lst(); p.nls(); s.docs=p.docs
            if p.i<p.n: p.err('stopped')
        except (SyntaxError,ValueError,IndexError,TypeError) as e: s.bad=f'{type(e).__name__}: {e}'
        s.own=options(s.tree)+('e' if re.match(r'#!.*sh\s+-[a-z]*e',t) else ''); s.cmds=list(commands(s.tree)); s.funs=[c for c,*_ in s.cmds if c['k']=='func']
        for c,*_ in s.cmds:
            w=head_(c) if c['k']=='simple' else []
            if len(w)>1 and w[0] in('.','source'):
                m=re.search(r'(?:^|[/)}])([^$/(){}]+(?:/[^$/(){}]+)*)$',unq(w[1])); g=m.group(1) if m else ''
                if g and not g.startswith('/dev/'): s.srcs.append(g)
                else: s.blind+=1
READ={}
def script(f,t):
    if (f,t) not in READ: READ[f,t]=Script(f,t)
    return READ[f,t]
def resolve(name,frm,by):
    """the files a `. PATH` can mean: the longest known end of PATH, the script's own folder first"""
    c=by.get(name.split('/')[-1],()); parts=[x for x in name.split('/') if x not in('.','..')]
    for k in range(len(parts)):
        e='/'.join(parts[k:]); m=[f for f in c if f==e or f.endswith('/'+e)]
        if m: near=[f for f in m if os.path.dirname(f)==os.path.dirname(frm)]; return near or m
    return []
def closure(f,E,seen=None):
    seen=seen if seen is not None else set(); todo=[f]
    while todo:
        x=todo.pop()
        if x not in seen: seen.add(x); todo+=E.get(x,())
    return seen
KILLED=[(r'NOT if','takes the branch'),(r'NOT andor &&','runs what follows &&'),(r'NOT andor \|\|','skips what follows ||'),
        (r'if ','skips the branch'),(r'while |NOT until ','leaves the loop'),(r'until |NOT while ','runs the loop again'),(r'andor && .*\|\|','skips &&, runs ||'),(r'andor &&','skips what follows &&'),
        (r'andor \|\|','runs what follows ||'),(r'NOT asked by','is seen as 0'),(r'asked by','is seen as 141'),(r'stage of','sets the outer pipe\'s status'),(r'.*function-last','is the function\'s status')]
ORDER=['takes the branch','is seen as 0','skips what follows ||','runs what follows &&','skips the branch','skips &&, runs ||','skips what follows &&','leaves the loop','runs the loop again']
def judge(h,st,asleep):
    """(sort, what a killed writer does); sort 'look' is for a reader's eyes, the others can't go wrong, each for its reason"""
    c=h['ctx']; r=h['reader']; f=''
    if r in OWN: s="the reader's own failure"
    elif '?' not in st and 'p' not in st: s='no pipefail'
    elif ' lost' in c or re.match(r'(NOT )?(x=\$\(\) )?inner',c) or 'background' in c: s='status lost'
    elif re.search(r'\|\| \{(true|:)\}',c): s='|| true'
    elif h['one']: s='one line'
    elif asleep: s='asleep'
    else:
        b=re.sub(r'^(NOT )?x=\$\(\) ',r'\1',c); f=next((t for p,t in KILLED if re.match(p,b)),'')
        if not f:
            if '?' not in st and 'e' not in st: s='statement without errexit'; return s,''
            f='ends the script'
        s='look'
    return s,f
def unquote(x):
    """the text a word of quoted parts stands for: 'a'"b"\\c"""
    def part(m):
        y=m.group()
        return y[1:-1] if y[0]=="'" else re.sub(r'\\([$`"\\])',r'\1',y[1:-1]) if y[0]=='"' else y[1:]
    return re.sub(r"'[^']*'|\"(?:\\.|[^\"\\])*\"|\\.",part,x,flags=re.S)
def unit(sc,t,line,S,name,opt):
    if name:
        p=P(t,line); l=p.lst(); p.nls()
        if p.i<p.n: p.err('stopped')
    else: l=sc.tree
    out=[]; walk(l,'script-end',out,'',S); more='' if not name else options(l)+('e' if re.match(r'#!.*sh\s+-[a-z]*e',t) else '')
    return [dict(h,file=sc.name+name,opt=''.join(sorted(set(opt+more+h['loc'])))) for h in out]
def search(texts):
    """texts: {name: text}. Returns (places, unread, sources not followed)"""
    sys.setrecursionlimit(20000); sc={f:script(f,t) for f,t in texts.items()}; by=collections.defaultdict(list)
    for f in sc: by[f.split('/')[-1]].append(f)
    E={f:{g for x in s.srcs for g in resolve(x,f,by)}-{f} for f,s in sc.items()}; B=collections.defaultdict(set)
    for f in E:
        for g in E[f]: B[g].add(f)
    down={f:closure(f,E) for f in sc}; own={f:''.join(sorted(set(''.join(sc[g].own for g in down[f])))) for f in sc}; opt={}
    for f,s in sc.items():
        up=closure(f,B); o=''.join(sorted(set(''.join(own[g] for g in up))))
        opt[f]=o or ('' if s.t.startswith('#!') or len(up)>1 else '?')
    sees={f:set().union(*(down[g] for g in closure(f,B))) for f in sc}; none=Scope(); FU={}
    plain={g:[(c['name'],fun_early(c,none),{head_(x)[0] for x,*_ in commands([dict(p=[dict(c=[c['body']])])]) if x['k']=='simple' and head_(x)},c) for c in s.funs] for g,s in sc.items()}
    for f in sc:
        FU[f]={n:e for g in sees[f] for n,e,_,_ in plain[g] if e}
        for _ in range(3 if FU[f] else 0):               # a function whose reader is a function
            for g in sees[f]:
                for n,e,calls,c in plain[g]:
                    if not e and n not in FU[f] and not calls.isdisjoint(FU[f]):
                        x=fun_early(c,Scope(FU[f]))
                        if x: FU[f][n]=x
    awake=live(sc,E,B); res=[]
    bad=[(f,s.bad) for f,s in sc.items() if s.bad]
    for f,s in sc.items():
        S=Scope(FU[f])
        if not s.bad: res+=unit(s,s.t,1,S,'',opt[f])
        for ln,b,quoted in s.docs:                       # a here-document that is a script itself
            body=b[:b.rstrip('\n').rfind('\n')+1]; body=body if quoted else re.sub(r'\\([$`\\])',r'\1',body)
            if SHELL.match(body) or 'pipefail' in body:
                try: res+=unit(s,body,ln,S,'#here-document','')
                except (SyntaxError,ValueError,IndexError,TypeError) as e: bad.append((f'{f}:{ln} here-document',str(e)))
        for c,*_ in s.cmds:                               # bash -c 'TEXT': a shell of its own, with the options its words and text give it
            if c['k']!='simple' or '-c' not in ' '.join(c['w']): continue
            w=c['w']; k=next((i for i,x in enumerate(w) if x.split('/')[-1].strip('"\'') in('bash','sh','ash','dash')),None)
            if k is None: continue
            j=next((i for i in range(k+1,len(w)) if re.match(r'-[a-z]*c$',w[i])),None)
            if j is None or j+1>=len(w): continue
            x=unquote(w[j+1]); y=' '.join(w[k+1:j+1]); o=('e' if re.search(r'(^| )-[a-z]*e',y) else '')+('p' if 'pipefail' in y else '')
            try: res+=unit(s,x,c['ln'],S,'#bash -c',o)
            except (SyntaxError,ValueError,IndexError,TypeError) as e: bad.append((f"{f}:{c['ln']} bash -c",str(e)))
    for h in res:
        f=h['file'].split('#')[0]; h['sort'],h['killed']=judge(h,h['opt'],'#' not in h['file'] and h['fn'] and (f,h['fn']) not in awake)
    return res,bad,sum(s.blind for s in sc.values())
def live(sc,E,B):
    """the functions that some script's own shell can reach by name; the others run only in a child of `bash -c`, without pipefail, or never"""
    calls=collections.defaultdict(set); ok=set()
    for f,s in sc.items():
        for c,fn,_ in s.cmds:
            if c['k']!='simple': continue
            w=c['w']; h=unq(w[0])
            if h in('export','declare','typeset'): continue
            sh=next((i for i,x in enumerate(w) if x.split('/')[-1].strip('"\'') in('bash','sh','ash')),None)
            for i,x in enumerate(w):
                if sh is not None and i>sh and re.match(r'-[a-z]*c$',w[i-1]): continue
                calls[(f,fn)].update(re.findall(r'[\w:.@/+-]+',x) if h in('trap','eval') else [unq(x)])
    defs={f:collections.defaultdict(set) for f in sc}
    for f,s in sc.items():
        for c in s.funs: defs[f][c['name']].add((f,c['name']))
    for r,s in sc.items():
        if B.get(r) and not s.t.startswith('#!'): continue       # a library: reached from those that source it
        fs=closure(r,E); D=collections.defaultdict(set)
        for g in fs:
            for n,x in defs[g].items(): D[n]|=x
        todo=[(g,'') for g in fs]; seen=set(todo)
        while todo:
            for n in calls.get(todo.pop(),()):
                for d in D.get(n,()):
                    if d not in seen: seen.add(d); todo.append(d)
        ok|=seen
    return ok
# --- the files
def read(f):
    with open(f,'rb') as h: b=h.read()
    return None if b'\0' in b[:4096] else b.decode('utf-8','surrogateescape')
def collect(paths):
    T={}; rest={}
    for p in paths:
        if not os.path.isdir(p):
            t=read(p)
            if t is None: raise ValueError(p+': not a text')
            T[p]=t; continue
        for d,ds,fs in os.walk(p):
            ds[:]=sorted(x for x in ds if x!='.git')
            for x in sorted(fs):
                f=os.path.join(d,x)
                if os.path.islink(f) or not os.path.isfile(f): continue
                if re.search(r'\.(sh|bash|ash|dash|ksh)$',x): t=read(f); T.update({f:t} if t is not None else {}); continue
                rest.setdefault(x,[]).append(f)
                try:
                    with open(f,'rb') as h: l=h.read(160)
                except OSError: continue
                if l[:2]==b'#!' and SHELL.match(l.decode('latin-1').split('\n')[0]): T[f]=read(f) or ''
    todo=list(T)                                         # a script without a name or first line that says so: another one sources it
    while todo and rest:
        f=todo.pop(); s=script(f,T[f])
        for x in s.srcs:
            for g in resolve(x,f,rest):
                if g not in T:
                    t=read(g)
                    if t is not None: T[g]=t; todo.append(g)
    return T
def flat(x): return re.sub(r'[ \t]*\\?\n\s*',' ',str(x)).replace('\t',' ').encode('utf-8','replace').decode()
def report(res,bad,blind,n,every,tsv):
    c=collections.Counter(h['sort'] for h in res); rows=[h for h in res if every or h['sort']=='look']
    rows.sort(key=lambda h:(h['sort']!='look',ORDER.index(h['killed']) if h['killed'] in ORDER else 9,h['file'],h['line']))
    if tsv: print('place\tsort\ta killed writer\treader\toptions\tfunction\tthe status goes to\tpipe')
    for h in rows:
        v=[f"{h['file']}:{h['line']}",h['sort'],h['killed'] or '-',h['reader'],h['opt'] or '-',h['fn'] or '-',h['ctx'],h['pipe']]
        if tsv: print('\t'.join(map(flat,v)))
        else: print(f"{v[0]}  [{v[2] if v[1]=='look' else v[1]}]  {v[3]}  options {v[4]}\n    {flat(h['pipe'])[:200]}\n    -> {flat(h['ctx'])}")
    sys.stdout.flush()
    for f,e in bad: print('not read:',f,e,file=sys.stderr)
    neg=sum(h['sort']=='one line' and 'NOT' in h['ctx'] for h in res)
    print(f"{n} scripts, {len(res)} pipes with a reader that may leave early: {c['look']} to look at; "+', '.join(f'{k} {v}' for k,v in c.most_common() if k!='look'),file=sys.stderr)
    if neg: print(f"{neg} of the one-line writers stand behind a `!`: no race there, but a writer that fails passes (--all shows them)",file=sys.stderr)
    if blind: print(f"{blind} times `.` or `source` with a name in a variable: not followed",file=sys.stderr)
    print(f"{len(bad)} not read",file=sys.stderr)
# --- the controls
def self_test(path):
    n=bad=0
    def say(ok,what):
        nonlocal n,bad
        n+=1; bad+=not ok; print('ok  ' if ok else 'FAIL',what)
    t=read(path); marks=[(i+1,l.strip()[2:].strip()) for i,l in enumerate(t.split('\n')) if l.strip().startswith('#=')]
    res,un,_=search({'control.sh':t}); say(not un,'control.sh is read'+(f': {un}' if un else ''))
    for k,(ln,m) in enumerate(marks):
        end=marks[k+1][0] if k+1<len(marks) else 10**9; name,_,want=m.partition(':')
        got=sorted(f"{h['reader']} / {h['killed'] or h['sort']}" for h in res if ln<h['line']<end); want=sorted(x.strip() for x in want.split(';') if x.strip()!='none')
        say(got==want,f'{name.strip()}: {"; ".join(want) or "none"}'+('' if got==want else f'  GOT {got}'))
    say(len(marks)>40,f'{len(marks)} controls in the file')
    W='w | grep -q x || no\n'
    for what,files,want in [
        ('pipefail of its own',{'a.sh':'#!/bin/bash\nset -o pipefail\n'+W},'look'),
        ('none',{'a.sh':'#!/bin/bash\nset -e\n'+W},'no pipefail'),
        ('pipefail in a comment only',{'a.sh':'#!/bin/bash\n# no pipefail\n'+W},'no pipefail'),
        ('switched off only',{'a.sh':'#!/bin/bash\nset +o pipefail\n'+W},'no pipefail'),
        ('from a library it sources',{'a.sh':'#!/bin/bash\n. "$(dirname "$0")/lib.bash"\n'+W,'lib.bash':'set -uo pipefail\n'},'look'),
        ('from the script that sources it',{'b.sh':'#!/bin/bash\nset -o pipefail\nsource "$root/lib/a.sh"\n','lib/a.sh':W},'look'),
        ('from a library of the script that sources it',{'b.sh':'#!/bin/bash\n. ./o.sh; . ./a.sh\n','o.sh':'set -o pipefail\n','a.sh':W},'look'),
        ('a library that nobody here sources',{'a.sh':W},'look'),
        ('its function called',{'a.sh':'#!/bin/bash\nset -o pipefail\nf() { w | grep -q x || no; }\nf\n'},'look'),
        ('its function called by a trap',{'a.sh':"#!/bin/bash\nset -o pipefail\nf() { w | grep -q x || no; }\ntrap 'f; g' EXIT\n"},'look'),
        ('its function only in bash -c',{'a.sh':"#!/bin/bash\nset -o pipefail\nf() { w | grep -q x || no; }\nexport -f f\nbash -c 'f'\n"},'asleep'),
        ("a function of the library behind the pipe",{'a.sh':'#!/bin/bash\nset -o pipefail\n. ./l.sh\nw | q || no\n','l.sh':'q() { grep -q x; }\n'},'look')]:
        r,u,_=search(files); g=[h['sort'] for h in r]; say(g==[want] and not u,f'options, {what}: {want}'+('' if g==[want] else f'  GOT {g} {u}'))
    r,u,_=search({'a.sh':'#!/bin/bash\nif x; then echo "open\n'}); say(bool(u),'a script that ends in the middle is told as not read')
    print(f'pipe-search self-test: {n} checks, {bad} failed'); return 1 if bad else 0
def main(a):
    signal.signal(signal.SIGPIPE,signal.SIG_DFL)          # `pipe-search.py .. | head` ends quietly
    if len(a)==2 and a[0]=='--self-test': return self_test(a[1])
    o={x for x in a if x.startswith('--')}; ps=[x for x in a if not x.startswith('--')]
    if not ps or o-{'--all','--tsv'}: print(__doc__,file=sys.stderr); return 2
    try: T=collect(ps)
    except (OSError,ValueError) as e: print('pipe-search:',e,file=sys.stderr); return 2
    if not T: print('pipe-search: no shell script there',file=sys.stderr); return 2
    r,b,bl=search(T); report(r,b,bl,len(T),'--all' in o,'--tsv' in o); return 1 if b else 0
if __name__=='__main__': sys.exit(main(sys.argv[1:]))
