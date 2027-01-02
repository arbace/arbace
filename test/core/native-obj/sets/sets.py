# sets.py: C functions in which a known value stands in an object, something may write the object, and a test asks it; each compared with gcc's at -O0 and
# -O2. Arbace's own; no import but the standard library's; no randomness. The oracle tier's alone: bin/core-kernel native-obj-sets runs it (README.md).
import argparse, os, re, shlex, subprocess, sys

# what a machine's assembler wants said its own way: everything else is plain C
ASMS = {
 'arm64': {
  'store_m': '__asm__ volatile("str %w1,%0":"=m"(*{p}):"r"(n));',
  'store_p': '__asm__ volatile("str %w1,[%0]"::"r"({p}),"r"(n):"memory");',
  'move': '__asm__("mov %w0,%w1":"=r"(k):"r"(n));',
  'goto_move': '__asm__ goto("cbz %w1,%l[o]\\n mov %w0,%w1":"+r"(k):"r"(n)::o);',
  'two_out': '{long j_;__asm__("mov %w0,%w2\\n mov %1,#1":"=&r"(k),"=r"(j_):"r"(n));}',
  'add': '__asm__("add %w0,%w0,%w1":"+r"(k):"r"(n));',
  'goto_skip': '__asm__ goto("cbnz %w0,%l[L_]"::"r"(m)::L_);',
  'to_float': '__asm__("scvtf %s0,%w1":"=w"(d):"r"(n));'},
 'amd64': {
  'store_m': '__asm__ volatile("movl %1,%0":"=m"(*{p}):"r"(n));',
  'store_p': '__asm__ volatile("movl %1,(%0)"::"r"({p}),"r"(n):"memory");',
  'move': '__asm__("movl %1,%0":"=r"(k):"r"(n));',
  'goto_move': '__asm__ goto("testl %1,%1\\n jz %l[o]\\n movl %1,%0":"+r"(k):"r"(n):"cc":o);',
  'two_out': '{long j_;__asm__("movl %2,%0\\n movq $1,%1":"=&r"(k),"=r"(j_):"r"(n));}',
  'add': '__asm__("addl %1,%0":"+r"(k):"r"(n):"cc");',
  'goto_skip': '__asm__ goto("testl %0,%0\\n jnz %l[L_]"::"r"(m):"cc":L_);',
  'to_float': '__asm__("cvtsi2ssl %1,%0":"=x"(d):"r"(n));'}}

# `sample`: the same statements by a macro each, which each machine's assembler reads its own way, so that one text serves both
NAMES = {'store_m': 'STORE_M({p});', 'store_p': 'STORE_P({p});', 'move': 'MOVE();', 'goto_move': 'GOTO_MOVE();', 'two_out': 'TWO_OUT();', 'add': 'ADD();', 'goto_skip': 'GOTO_SKIP();', 'to_float': 'TO_FLOAT();'}


def macros():
    """The macros of NAMES for each machine."""
    each = lambda arch: '\n'.join('#define %s %s' % (NAMES[k][:-1].replace('{p}', 'p'), v[:-1].replace('{p}', 'p') if v[-1] == ';' else v) for k, v in ASMS[arch].items())
    return '#ifdef __aarch64__\n' + each('arm64') + '\n#else\n' + each('amd64') + '\n#endif\n'


def store_test(ASM):
    """Set 1, `store`: PLACE = 0 or 1; a WRITER; a TEST. Gives (what stands before the functions, the other unit's text, [(name, label, text)], arguments)."""
    S = '''struct S{int a;long b;unsigned char c;int v[3];int bf:5;struct{int z;}in;}; union U{int i;unsigned char b[4];short h[2];}; void w(int);'''
    A = []
    glob='''int g; static int s; int ga[4]; static int sa[4]; struct S gs; static struct S ss; long gl; unsigned char gc; _Bool gb; int*gp=&g; int*sp=&s; static int*ssp=&s; double gd; float gf; union U gu; static union U su; int**gpp=&gp; struct S*gsp=&gs; volatile int gv; int*np; static int*snp;'''
    A.append(S)
    A.append('extern int e; extern int ea[4]; extern struct S es; extern int ext(int); extern void set(int,int*); extern void none(void); extern int cst(int) __attribute__((const)); extern int pur(int) __attribute__((pure)); extern int*esc;'); A.append(glob)
    A.append('void w(int x){g=x;s=x;ga[1]=x;sa[1]=x;gs.a=x;gs.v[1]=x;gs.in.z=x;gs.bf=x;gs.c=x;ss.a=x;ss.v[1]=x;ss.in.z=x;ss.bf=x;gl=x;gc=x;gb=x;gd=x;gf=x;gu.i=x;su.i=x;np=x?&g:0;snp=x?&s:0;extern void w2(int);w2(x);if(esc)*esc=x;} static void ws(int x){s=x;ss.a=x;sa[1]=x;g=x;gs.a=x;ga[1]=x;ss.v[1]=x;gs.v[1]=x;su.i=x;gu.i=x;snp=x?&s:0;np=x?&g:0;ss.bf=x;gs.bf=x;gl=x;gc=x;gb=x;gd=x;gf=x;ss.in.z=x;gs.in.z=x;gs.c=x;}')
    # the places: (lvalue, what is declared before, whether w() writes it, its address or None)
    P=[('g','',1,'&g'),('s','',1,'&s'),('e','',1,'&e'),('ga[1]','',1,'&ga[1]'),('sa[1]','',1,'&sa[1]'),('ea[1]','',1,'&ea[1]'),('gs.a','',1,'&gs.a'),('ss.a','',1,'&ss.a'),('es.a','',1,'&es.a'),('gs.v[1]','',1,'&gs.v[1]'),('ss.v[1]','',1,'&ss.v[1]'),('gs.in.z','',1,'&gs.in.z'),('ss.in.z','',1,'&ss.in.z'),('gs.bf','',1,None),('ss.bf','',1,None),('gs.c','',1,None),('gl','',1,None),('gc','',1,None),('gb','',1,None),('gd','',1,None),('gf','',1,None),('gu.i','',1,'&gu.i'),('su.b[0]','',1,None),('*gp','',1,'gp'),('*ssp','',1,'ssp'),('gsp->a','',1,'&gsp->a'),('**gpp','',1,'*gpp'),('np','',1,None),('snp','',1,None),
     ('l','int l=0;esc=&l;',1,'&l'),('la[1]','int la[3]={0};esc=la+1;',1,'&la[1]'),('ls.a','struct S ls={0};esc=&ls.a;',1,'&ls.a'),('ls.v[k&1]','struct S ls={0};esc=&ls.v[1];',1,'&ls.v[1]'),('*lp','int l=0;int*lp=&l;esc=lp;',1,'lp'),('lu.i','union U lu={0};esc=&lu.i;',1,'&lu.i'),('st','static int st;esc=&st;',1,'&st'),('lb','int lb=0;int*q=&lb;',0,'q'),('l0','int l0=0;',0,'&l0'),('pr','',0,'&pr')]
    # the tests
    def T(lv): return [('if',f'if({lv})r=1;else r=2;'),('not',f'if(!{lv})r=1;else r=2;'),('tern',f'r={lv}?7:8;'),('and',f'r=({lv}&&k)+2*({lv}||!k);'),('sw',f'switch((long){lv}){{case 0:r=3;break;case 1:r=4;break;default:r=5;}}') ,('loop',f'for(r=0;{lv}&&r<3;)r++;'),('cmp',f'if({lv}==0)r=9;if({lv}!=0)r+=20;'),('only',f'if({lv})r=1;')]
    # the writers: (name, text, 1 by w(), 2 by the static ws(), 3 by the address)
    B=[('call','w(n);',1),('calls','ws(n);',2),('ext','ext(n);',1),('ptr','*{p}=n;',3),('set','set(n,{p});',3),('comma','r=(w(n),5);',1),('arg','r=ext((w(n),n));',1),('vla','int v_[(w(n),2)];v_[0]=1;',1),('stex','({w(n);1;});',1),('asmm','__asm__("":"+m"({lv}):"r"(n));'+ASM['store_m'],3),('asmc',ASM['store_p'],3),('for','for(int i=0;i<k;i++){if(i)w(n);}',1),('cond','if(k)w(n);',1),('condp','if(k>1)*{p}=n;',3),('memc','__builtin_memcpy({p},&n,4);',3),('mems','__builtin_memset({p},n,4);',3),('none','none();',1),('fp','{void(*volatile f)(int)=w;f(n);}',1),('atom','__atomic_store_n({p},n,5);',3),('xchg','__atomic_exchange_n({p},n,5);',3),('goto','again:;if(n&&!k--)goto out;if(k>0){w(n);}out:;',1),('retn','r=cst(n)+pur(n);',1),('incr','++*{p};--*{p};*{p}+=n;',3)]
    INT={'np','snp'}
    def scalar(lv): return lv not in ('gd','gf','np','snp')
    fs = []; n = 0
    for (lv, pre, hasw, p) in P:
        for bn, b, need in B:
            if need == 3 and not p or need in (1, 2) and not hasw: continue
            if need == 2 and (lv.startswith('e') or 'l' in lv.split('[')[0].split('.')[0].replace('gl', '') or lv == 'st'): continue
            if '{lv}' in b and (not scalar(lv) or lv in ('gs.bf', 'ss.bf')): b = b.split(';', 1)[1]
            for val in ('0', '1'):
                if lv in INT and val == '1': continue
                for i, (tn, t) in enumerate(T(lv)):
                    if i and (i - 1 + n) % 7 not in (0, 3) or lv in INT and tn == 'sw': continue   # `if` always, two or so of the others in turn
                    f = f'f{n}_{tn}'; bb = b.replace('{p}', p or '').replace('{lv}', lv)
                    fs.append((f, f'{lv} = {val}; {bn}; {tn}', f'int {f}(int pr,int n,int k){{int r=0;esc=0;{pre}{lv}={val};{bb}{t}esc=0;return r;}}'))
                n += 1
    # single shapes; `rec` is x31's own helper
    X=['int x0(int pr,int n,int m){int k=0;int(*p)[(k=n)]=0;if(k)return 1;return 2;}','int x1(int pr,int n,int m){int k=0;int z=sizeof(int[(k=n)+1]);if(k)return 1+z;return 2;}','int x2(int pr,int n,int m){int k=1;int a[(k=n)+1];if(k)return 1;return 2;}','int x3(int pr,int n,int m){int k=0;typedef int T[(k=n)+1];if(k)return 1;return 2;}',
    'int x4(int pr,int n,int m){int k=0;for(int i=0;i<2;i++){if(k)return 5+i;k=n;}return 2;}','int x5(int pr,int n,int m){g=0;for(int i=0;i<3;i++){if(g)return 5+i;ext(n);}return 2;}','int x6(int pr,int n,int m){g=0;do{if(g)return 3;w(n);}while(m-->0);return g?4:5;}','int x7(int pr,int n,int m){g=0;while(!g){if(m--<0)return 9;ext(n);}return 1;}',
    'int x8(int pr,int n,int m){extern int g;g=0;w(n);{extern int g;if(g)return 1;}return 2;}','int x9(int pr,int n,int m){int k=0;k=({w(n);n;});if(k)return 1;return 2;}','int x10(int pr,int n,int m){int k=0;(void)(m&&(k=n));if(k)return 1;return 2;}','int x11(int pr,int n,int m){int k=0;(void)(m?(k=n):0);if(k)return 1;return 2;}','int x12(int pr,int n,int m){int k=0;(void)sizeof(k=n);if(k)return 1;return 2;}',
    'int x13(int pr,int n,int m){int k=0;(void)_Generic((k=n),int:0);if(k)return 1;return 2;}','int x14(int pr,int n,int m){int k=0;switch(m){case 1:k=n;case 2:if(k)return 1;}return 2;}','int x15(int pr,int n,int m){int k=0;goto a;b:if(k)return 1;return 2;a:k=n;goto b;}','int x16(int pr,int n,int m){void*t[]={&&a,&&b};int k=0;goto*t[m&1];a:k=n;b:if(k)return 1;return 2;}',
    'int x17(int pr,int n,int m){int k=0;'+ASM['move']+'if(k)return 1;return 2;}','int x18(int pr,int n,int m){int k=0;'+ASM['goto_move']+'if(k)return 1;return 2;o:return k?3:4;}','int x19(int pr,int n,int m){pr=0;ext(n);if(pr)return 1;pr=n;if(pr)return 2;return 3;}','int x20(int pr,int n,int m){struct S a={0},b={n};a=b;if(a.a)return 1;return 2;}','int x21(int pr,int n,int m){gs.a=0;struct S b={n};gs=b;if(gs.a)return 1;return 2;}',
    'int x22(int pr,int n,int m){gu.i=0;gu.b[1]=n;if(gu.i)return 1;return 2;}','int x23(int pr,int n,int m){int k=0;((char*)&k)[1]=n;if(k)return 1;return 2;}','int x24(int pr,int n,int m){ga[0]=ga[1]=0;ga[m&1]=n;if(ga[1])return 1;return 2;}','int x25(int pr,int n,int m){int a[2]={0,0};a[m&1]=n;if(a[1])return 1;return a[0]?3:2;}','int x26(int pr,int n,int m){int k=0;__builtin_add_overflow(n,1,&k);if(k>1)return 1;return 2;}','int x27(int pr,int n,int m){static int once;if(once)return 1;once=n;w(n);if(once)return 3;return 4;}',
    'int x28(int pr,int n,int m){int k=0,j=0;(k=n)&&(j=k);if(j)return 1;return k?2:3;}','int x29(int pr,int n,int m){int k=0;int j=k++ +n;if(k)j+=100;if(!k)j+=200;return j;}','int x30(int pr,int n,int m){double q=0;q+=n;if(q)return 1;return 2;}','static int rec(int n){if(n)s=n;return s;}','int x31(int pr,int n,int m){s=0;rec(n);if(s)return 1;return 2;}','int x32(int pr,int n,int m){g=0;int r=n&&ext(n);if(g)return 1+r;return 2;}','int x33(int pr,int n,int m){int k=0;extern int two(int*,int*);if(two(&k,&n)&&k)return 1;return k?2:3;}',
    'int x34(int pr,int n,int m){g=0;if(m)w(n);else none();if(g)return 1;return 2;}','int x35(int pr,int n,int m){g=1;w(0);if(g)return 1;return 2;}','int x36(int pr,int n,int m){g=n;if(g){w(0);if(g)return 1;return 2;}return 3;}','int x37(int pr,int n,int m){if(g==0){w(n);if(g==0)return 1;return 2;}return 3;}','int x38(int pr,int n,int m){int*q=&g;g=0;*q=n;if(g)return 1;return 2;}','int x39(int pr,int n,int m){e=0;gp=&e;*gp=n;gp=&g;if(e)return 1;return 2;}']
    for i, l in enumerate([l for l in X if not l.startswith('static')]):
        fs.append((f'x{i}', 'shape ' + l.split('{', 1)[1][:60], ('static int rec(int n){if(n)s=n;return s;}' if 'rec(' in l else '') + l))
    other = S + 'int e;int ea[4];struct S es;int*esc;void w(int);void w2(int x){e=x;ea[1]=x;es.a=x;} int ext(int x){w(x);return x;} void set(int x,int*p){*p=x;} void none(void){} int cst(int x){return x+1;} int pur(int x){return x+2;} int two(int*a,int*b){*a=*b;return 1;}'
    return '\n'.join(A), other, fs, 'three'


def known_value(ASM):
    """Set 2, `known`: a local is 0 or 1; a type, a declaration, an operand, a jump or an inlined callee writes it; a TEST. As store_test gives them."""
    H='struct S{int a;long b;int v[3];int bf:5;};'
    A=[H,'extern int ext(int);extern void w(int);extern int e;extern struct S es;int g;static int s;struct S gs;static struct S ss;extern int id(int);void sg(int x){g=x;s=x;gs.a=x;ss.a=x;ss.v[1]=x;}static int*esc;static void viaesc(int x){*esc=x;}static inline int inl(int*p,int x){*p=x;return x;}static inline __attribute__((always_inline)) int ai(int*p,int x){*p=x;return 0;}static inline __attribute__((always_inline)) int aig(int x){g=0;ext(x);if(g)return 1;return 2;}static inline __attribute__((always_inline)) int aik(int k,int x){int r=0;if(k)r=1;k=x;if(k)r+=2;return r;}static int once(int x){static int k=1;if(k){k=x;return 1;}return 2;}static const int cz=0;static int never;static int*np=&never;static int onlyread;']
    # the writers
    W=[('tyof','__typeof__(int[(k=n)+1]) z_;z_[0]=0;'),('cast','void*q_=(int(*)[(k=n)+1])0;'),('szof','int z_=sizeof(int[(k=n)+1]);'),('sztd','typedef int T_[(k=n)+1];T_ z_;z_[0]=1;'),('two','int a_[(k=n)+1],b_=k;r+=b_*100;'),('ptr2','int(*p_)[3][(k=n)+1]=0;'),('fnp','int(*p_)(int(*)[(1)])=0;k=n;'),('init','int b_=(k=n);'),('inits','struct S z_={.b=(k=n)};'),('cl','int*z_=(int[]){(k=n),2};'),('cls','struct S z_=(struct S){.v={[1]=(k=n)}};'),('idx','int a_[9];a_[(k=n)&7]=1;'),('ret','r+=id((k=n));'),('nest','{int j_=0;{{k=n;}}}'),('shadow','{int k=5;k=n+1;}k=n;'),('shadow2','int j_=k;{int k=7;(void)k;}k=n;'),('orr','(void)(m||(k=n));'),('andd','(void)(m&&(k=n));'),('tern','(void)(m?(k=n):(k=n+1));'),('ce','(void)__builtin_choose_expr(1,(k=n),0);'),('cp','(void)__builtin_constant_p((k=n));'),('exp','(void)__builtin_expect((k=n),0);'),('sw','switch((k=n)){default:;}'),('swc','switch(n){case 0:k=0;break;case 1:k=1;default:k+=2;}'),('wh','while((k=n)&&m-->0);'),('whb','while(m-->0){k=n;break;}'),('dw','do{k=n;}while(0);'),('fo','for(k=n;0;);'),('fo2','for(int i_=0;i_<m;k=n,i_++);'),('cont','for(int i_=0;i_<2;i_++){if(m)continue;k=n;}'),('gotof','if(m)goto L_;k=n;L_:;'),('gotob','{int i_=0;L_:if(i_++<1){k=n;goto L_;}}'),('cgoto','{void*t_[]={&&A_,&&B_};goto*t_[m&1];A_:k=n;B_:;}'),('asm1',ASM['move']),('asm2',ASM['two_out']),('asm3',ASM['add']),('asmg',ASM['goto_skip']+'k=n;L_:;'),('memb','((struct S*)&(struct S){0})->a=1;k=n;'),('addr','{int*p_=&k;*p_=n;}'),('addrx','{int*p_=&k;id(5);p_[0]=n;}'),('addrc','{char*p_=(char*)&k;p_[1]=n;}'),('inl','inl(&k,n);'),('ai','ai(&k,n);'),('out','{extern void set(int,int*);set(n,&k);}'),('ov','(void)__builtin_mul_overflow(n,3,&k);'),('inc','k++;k+=n;'),('dec','k-=n;'),('xor','k^=n;'),('com','(void)(k=5,k=n);'),('chain','int j_=k=n;r+=j_*10;'),('vfn','{__builtin_memcpy(&k,&n,sizeof k);}'),('st2','k=n;k=k;'),('cond2','if(m)k=n;else k=n+1;'),('case','switch(m){case 0:if(0){case 1:k=n;}default:;}'),('deadl','if(0){L_:k=n;goto M_;}if(m)goto L_;M_:;'),('nested','({({k=n;});});'),('stex','r+=({int k_=n;k=k_;k;});'),('bool','_Bool b_=(k=n);r+=b_*10;'),('narrow','{signed char c_=(k=n*256);r+=c_;}')]
    # the tests
    Ts=[('if','if(k)r+=1;else r+=2;'),('nt','if(!k)r+=1;else r+=2;'),('eq','r+=(k==0)+(k==1)*2;'),('sw','switch(k){case 0:r+=3;break;case 1:r+=4;break;default:r+=5;}'),('lp','for(int j_=0;k&&j_<2;j_++)r+=3;'),('an','r+=(k&&n)*2+(k||m);'),('tr','r+=k?7:8;'),('val','r+=k*7;')]
    P=[('int',''),('long',''),('_Bool',''),('short',''),('unsigned char',''),('unsigned','')]
    # single shapes
    Z=['g=0;sg(n);return g?1:2;','s=0;sg(n);return s?1:2;','s=0;ext(n);sg(n);return s?1:2;','ss.a=0;sg(n);return ss.a?1:2;','ss.v[1]=0;sg(n);if(ss.v[1])return 1;return 2;','int k=0;esc=&k;viaesc(n);if(k)return 1;return 2;','int k=0;esc=&k;k=0;viaesc(n);if(k)return 1;return 2;','struct S k={0};esc=&k.v[1];viaesc(n);if(k.v[1])return 1;return 2;','return aig(n);','return aik(0,n)*10+aik(1,n);','int a=once(n),b=once(m);return a*10+b;','return *np?1:never?2:cz?3:4;','*np=n;return never?1:2;','static int k;if(k)return 1;k=n;return k?2:3;','static int k=1;if(!k)return 1;k=n;return k?2:3;','gs.bf=0;ext(n);gs.bf=n;if(gs.bf)return 1;return 2;','struct S a={0};struct S*p=&a;p->a=n;if(a.a)return 1;return 2;','struct S a={0},b;b=a;a.a=n;b=a;if(b.a)return 1;return 2;','int a[3]={0};int*p=a+m%3;*p=n;if(a[0])return 1;if(a[1])return 2;return 3;','int a[3]={0};for(int i=0;i<3;i++)a[i]=n;if(a[2])return 1;return 2;','const int k=0;*(volatile int*)&g=n;if(k)return 1;return g?2:3;','volatile int k=0;k=n;if(k)return 1;return 2;','int k=0;int*volatile p=&k;*p=n;if(k)return 1;return 2;','int k=0,*p=&k,**q=&p;**q=n;if(k)return 1;return 2;','union{int i;char c[4];}u={0};u.c[0]=n;if(u.i)return 1;return 2;','n=0;ext(m);if(n)return 1;n=m;if(n)return 2;return 3;','extern int e;e=1;w(n);if(e)return 1;return 2;','es.a=1;w(n);if(es.a)return 1;return 2;','int k=0;while(1){if(k)return 1;if(m--<0)return 2;k=n;}','int k=1;while(k){k=n&&m-->0;if(!k)return 3;}return 2;','int k=0;for(;;){k+=n;if(k)break;if(m--<=0)return 5;}return k;','g=0;for(int i=0;i<3;i++){if(g)return i;g=n;}return 9;','int k=0;if(n){k=1;}if(k){k=0;m++;}if(k)return 1;return m;','int k=0,j=1;int t=k;k=j;j=t;if(m){t=k;k=j;j=t;}return k*2+j+n;','double d=0;d=n;if(d)return 1;return 2;','float d=0;'+ASM['to_float']+'if(d)return 1;return 2;','long k=0;__atomic_fetch_add(&k,n,5);if(k)return 1;return 2;','int k=0;int x=5;__atomic_compare_exchange_n(&k,&x,1,0,5,5);if(x)return 1;return 2+n;','int k=0;if(ai(&k,n)||k)return 1;return 2;','int k=0;int r=inl(&k,n)?k:5;return r*3+k;']
    fs = []; n = 0
    for wi, (wn, w) in enumerate(W):
        for v in (0, 1):
            for ti, (tn, t) in enumerate(Ts):
                if (ti + wi + v) % 3 and tn != 'if': continue
                ty = 'int' if '&k' in w or 'asm' in wn or ti == 0 else P[(wi + ti) % 6][0]
                fs.append((f'y{n}', f'k={v}; {wn}; {tn}; {ty}', f'int y{n}(int n,int m){{int r=0;{ty} k={v};{w}{t}return r;}}')); n += 1
                if ti == 0:
                    if 'typedef' not in w: fs.append((f'y{n}', f'in a loop, k={v}; {wn}', f'int y{n}(int n,int m){{int r=0;for(int o_=0;o_<2;o_++){{int k={v};{w}{t}n=!n;}}return r;}}'))
                    n += 1
    for z in Z: fs.append((f'y{n}', 'shape ' + z[:60], f'int y{n}(int n,int m){{{z}}}')); n += 1
    return '\n'.join(A), H + 'int e;struct S es;extern int g;extern struct S gs;int ext(int x){g=x;gs.a=x;e=x;es.a=x;return x;}void w(int x){ext(x);}void set(int x,int*p){*p=x;}int id(int x){return x;}', fs, 'two'


def where(ASM):
    """Set 3, `where`: a known value; a writer in every place of the grammar where something is evaluated; a test in every place that can follow it, the
    same place included. By combination: SHAPES x (place of the writer) x (place of the test) x (known 0, known 1)."""
    S = 'struct S{int a;long b;int v[3];int bf:5;};'
    head = S + '''int g; static int s; static int ea[4]={0,1,2,3}; extern int veil(int); extern int id(int); extern int set(int,int*); extern void out(int);
int sg(int x){g=x;out(x);return x;} static int ws(int x){s=x;out(x);return x;} static inline int inl(int*p,int x){*p=x;return x;}'''
    other = 'int e; void w(int x){e=x;} void out(int x){e=x;} int veil(int x){return x;} int id(int x){return x;} int set(int x,int*p){*p=x;return x;}'
    # A shape is a function's text with places in it: `#` a place for a statement; `«D»` one for an expression, D standing there when nothing else does;
    # `«D|»` one whose value is free, so that the writer or the object itself may be the value. m, 0 to 3, gives the loops' turns.
    SHAPES = [l.split(' :: ') for l in r'''
for :: for(«0»;«m-->0»;«0»){#}#
for2 :: for(«0»;(«1»)&&m-->0;«0»)#;#
fordecl :: for(int i_=(«0»),j_=(«3»);i_<m;i_++){#r+=j_;}#
forand :: for(int i_=0;i_<m&&(«1|»);i_++){#}#
foror :: for(int i_=0;(i_<m&&(«0|»)&&i_++<9)||i_++<m;){#}#
forempty :: for(int i_=0;«i_<m»;«0»,i_++);#
forbreak :: for(int i_=0;;i_++,(«0»)){#if(«i_>=m»)break;#}#
forcont :: for(int i_=0;i_<m;i_++,(«0»)){#if(«i_&1|»)continue;#}#
forse :: for(({#0;});({#m-->0;});({#0;})){#}#
foronce :: for(int i_=0;i_<1;i_++){#}#
fornone :: for(«0»;0;«0»){#}#
while :: while(«m-->0»){#}#
whileand :: while(m-->0&&(«1|»)){#}#
whileand2 :: while((«1|»)&&m-->0){#}#
whilese :: while(({#m-->0;})){#}#
while1 :: while(1){#if(«m--<=0»)break;#}#
whilebreak :: while(m-->0){#if(«m==1|»){#break;}#}#
whilecont :: while(m-->0){#if(«m==1|»){#continue;}#}#
whileif :: while(m-->0){if(«m&1|»){#}else{#}#}#
do :: do{#}while(«m-->0»);#
doand :: do{#}while(m-->0&&(«1|»));#
dose :: do{#}while(({#m-->0;}));#
docont :: do{#if(«m&1|»)continue;#}while(«m-->0»);#
do0 :: do{#if(«m&1|»)break;#}while(0);#
if :: if(«m&1|»){#}else{#}#
if1 :: if(«m&1|»)#r+=5;#
ifnot :: if(!(«m&1|»)){#}else{#}#
ifse :: if(({#m&1;})){#}else{#}#
elseif :: if(«m==0|»){#}else if(«m==1|»){#}else if(«m==2»){#}else{#}#
elseand :: if(m==0){#}else if((«m&1|»)&&(«m&2|»)){#}else{#}#
elsese :: if(m==0){#}else if(({#m&1;})){#}else{#}#
ifand :: if((«m&1|»)&&(«m&2|»)){#}else{#}#
ifor :: if((«m&1|»)||(«m&2|»)){#}else{#}#
ifandor :: if(((«m&1|»)&&(«m&2|»))||(«m==0|»)){#}else{#}#
iforand :: if(((«m&1|»)||(«m==2|»))&&(«m!=1|»)){#}#
ifcomma :: if((«0»),(«m&1|»)){#}else{#}#
iftern :: if((«m&1|»)?(«m&2|»):(«1|»)){#}else{#}#
ifret :: if(«m==1|»){#return 1000+r*31+t;}#
if0 :: if(0){#}else{#}#
if1c :: if(1){#}else{#}#
switch :: switch(«m|»){case 0:#case 1:#break;case 2:#default:#}#
switchse :: switch(({#m;})){case 0:#break;case 1:#default:#break;case 3:#}#
switchnone :: switch(«m|»){case 7:#}#
switchin :: switch(m){case 0:if(0){case 1:#}#break;case 2:for(;m-->0;){#case 3:#}default:#}#
switchdo :: switch(m){case 0:do{#case 1:#case 2:#}while(«m-->0»);}#
switchloop :: for(int i_=0;i_<m;i_++){switch(«i_|»){case 0:#continue;case 1:#break;default:#}#}#
switchrange :: switch(«m|»){case 0 ... 1:#break;case 2 ... 9:#}#
and :: r+=(«m&1|»)&&(«m&2|»);#
or :: r+=(«m&1|»)||(«m&2|»);#
and3 :: r+=(«m&1|»)&&(«m&2|»)&&(«1|»);#
andvoid :: («m&1|»)&&(«0»);#
and0 :: r+=0&&(«1»);#r+=1||(«1»);#
tern :: r+=(«m&1|»)?(«1|»):(«2|»);#
ternvoid :: («m&1|»)?(void)(«0»):(void)(«0»);#
ternomit :: r+=(«m&1|»)?:(«2|»);#
ternnest :: r+=(«m&1|»)?(«m&2|»)?(«1|»):(«2|»):(«3|»);#
comma :: r+=((«0»),(«0»),(«3|»));#
stex :: r+=({#int q_=(«2|»);#q_;});#
stexin :: r+=({int k_=1;({#k_;})+0;});#
return :: #return («3|»),r*31+t;
returnse :: #return ({#r*31+t;});
returnif :: if(m&1)return («0»),({#r*31+t;});#
returntern :: #return («m&1|»)?(({#1;}),r*31+t):(({#2;}),r*31+t+7);
decl :: int a_=(«3|»),b_=(«4|»);r+=a_+b_*10;#
declse :: int a_=({#3;}),b_=({#a_;});r+=a_+b_*10;#
declstatic :: static int c_=3;int b_=(«4|»);r+=c_+b_;#
array :: int a_[((«3»)&3)+1],b_=(«1|»);a_[0]=b_;r+=a_[0]+(int)sizeof a_;#
array2 :: int a_[2][((«3»)&3)+1];int(*p_)[((«3»)&3)+1]=0;a_[1][0]=1;(void)p_;#
typedef :: typedef int T_[((«3»)&3)+1];#T_ z_;z_[0]=1;r+=z_[0];#
desig :: struct S z_={.b=(«3|»)};r+=z_.b;#
desigarr :: int z_[4]={[2]=(«3|»)};r+=z_[2]+z_[0];#
literal :: r+=((struct S){.a=(«3|»)}).a;#int*z_=(int[]){1,(«3|»)};r+=z_[1];#
index :: r+=ea[(«2»)&3];#ea[(«0»)&0]=0;#
arg :: r+=id((«3|»));#(void)id(({#3;}));#
callee :: r+=((«0»),id)(3);#
assign :: int x_;x_=(«3|»);#r+=x_;x_+=(«2|»);#r+=x_;
cast :: signed char c_=(signed char)(«300|»);r+=c_;(void)(«0»);#
unary :: r+=-(«3|»);r+=~(«3|»);#
compare :: r+=(«3|»)<2;r+=0!=(«3|»);#
sizeof :: r+=(int)sizeof(«0»);r+=(int)sizeof(int[((«1»)&3)+1]);#
typeof :: __typeof__(«0») y_=1;r+=y_;__typeof__(int[((«1»)&3)+1]) z_;z_[0]=1;r+=z_[0];#
const :: (void)__builtin_constant_p((«n»));r+=__builtin_choose_expr(1,(«3|»),(«4|»));#
expect :: if(__builtin_expect(!!(«m&1|»),0)){#}else{#}#
asmin :: {int j_;__asm__("":"=r"(j_):"0"((int)(«3|»)));r+=j_;}#
asmmem :: {int j_[2]={1,2};__asm__("":"+m"(j_[(«1»)&1]));r+=j_[1];}#
nested :: for(int i_=0;i_<m;i_++){#for(int j_=0;j_<2;j_++){#if(«j_==1|»)continue;#}#if(«i_==1|»)break;#}#
nestedwhile :: int j_=2;while(«m-->0»){#while(«j_-->0»){#}#}#
goback :: {int i_=0;L_:#if(i_++<m){#goto L_;}#}#
gomid :: {int i_=0;goto M_;L_:#M_:#if((«i_++<m»))goto L_;#}#
gofwd :: if(«m&1|»)goto L_;#L_:#
goout :: for(int i_=0;i_<3;i_++){#if(i_==m)goto L_;#}#L_:#
goin :: if(m&1)goto L_;if(«m&2|»){#L_:#}#
goloop :: if(m==1)goto L_;for(;«m-->0»;«0»){#L_:#}#
gose :: r+=({#if(m&1)goto L_;#1;});#L_:#
gocomp :: {static void*const T_[]={&&A_,&&B_,&&C_};goto*T_[(«m»)&1];A_:#B_:#C_:#}#
line :: ######
block :: {#{#}#}#
main1 :: int q_=m;for(«0»;q_--;){#}#
main2 :: if((«m&1|»)&&({#1;}))r+=8;#
main3 :: if(m==2)r+=9;else if((«m&1|»)&&({#1;}))r+=8;#
main4 :: switch((«m|»)+({0;})){case 0:#break;default:#}#
'''.strip().split('\n')]
    K = '\1'
    # the writers: name, object, what is declared, the expression (its value the object's new one). The first stands in every combination, the others in turn.
    W = [('asg', 'k', '', '(k=n)'), ('call', 'g', '', 'sg(n)'), ('ptr', 'k', 'int*p=&k;', '(*p=n)'), ('inc', 'k', '', '(k++,k)'), ('cadd', 'k', '', '(k+=n)'), ('scall', 's', '', 'ws(n)'),
         ('cxor', 'k', '', '(k^=n)'), ('out', 'k', '', 'set(n,&k)'), ('cmul', 'k', '', '(k*=n)'), ('two', 'k', 'int j=9;', '(j=n,k=j)'), ('elem', 'la[1]', 'int la[3]={0};', '(la[1]=n)'),
         ('memb', 'ls.v[1]', 'struct S ls={0};', '(ls.v[1]=n)'), ('ifw', 'k', '', '(n&&(k=n),k)'), ('long', 'l', 'long l;', '(int)(l=n)'), ('inl', 'k', '', 'inl(&k,n)'), ('dec', 'k', '', '(--k)'),
         ('bool', 'b', '_Bool b;', '(b=n)'), ('asm', 'k', '', '({__asm__("":"=r"(k):"0"(n));k;})'), ('bits', 'ls.bf', 'struct S ls={0};', '(ls.bf=n)'), ('init', 'k', '', '({int q=(k=n);q;})')]
    # the tests: name, statement, expression (\2 the place's own expression). As the writers: the first always.
    T = [('if', 'if(\1)t=t*3+1;else t=t*3+2;', None), ('tern', 't=t*3+(\1?1:2);', '(t=t*3+(\1?1:2),\2)'), ('not', 'if(!\1)t=t*3+1;', None), ('and', '(void)(\1&&(t=t*3+1));', '((void)(\1&&(t=t*3+1)),\2)'),
         ('eq', 't=t*3+(\1==1);', '(t=t*3+(\1==1),\2)'), ('sw', 'switch(\1){case 0:t=t*3+1;break;case 1:t=t*3+2;break;default:t=t*3;}', None), ('or', '(void)(\1||(t=t*3+1));', '((void)(\1||(t=t*3+1)),\2)'),
         ('loop', 'while(\1){t=t*3+1;break;}', None), ('val', 't=t*3+\1;', '(t=t*3+\1,\2)'), ('and2', 'if(\1&&m!=1)t=t*3+1;else t=t*3+2;', None)]
    place = re.compile('#|«([^«»|]*)(\\|?)»')
    fs = []; n = 0
    for name, text in SHAPES:
        ps = list(place.finditer(text))
        def fill(i, w, t, free):
            """The text of place i: w the writer's expression or None, t a test or None, free: the writer (or the object) is the value itself."""
            q = ps[i]
            if q.group() == '#': return (w + ';' if w else '') + (t[1] if t else '')
            d = q.group(1)
            if t and t[0] == 'own': d = K
            elif t: d = (t[2] or '({' + t[1].replace('\\', '\\\\') + '\2;})').replace('\2', d)
            if w: d = f'{w},{d}' if t or not (free and q.group(2)) else w
            return d
        for i in range(len(ps)):
            for j in range(len(ps)):
                for v in (0, 1):
                    n += 1; own = ps[j].group(2) == '|'
                    for turn in (0, 1):
                        wr = W[0] if not turn else W[1 + n % (len(W) - 1)]; t = T[0] if not turn else ('own', '', '') if own and n % 2 else T[1 + n // 2 % (len(T) - 1)]
                        ob = wr[1]; free = (n // 2 + turn) % 2 == 0; veil = turn and n % 3 == 0; got = []; at = 0
                        for x, q in enumerate(ps):
                            got += [text[at:q.start()], fill(x, wr[3] if x == i else None, t if x == j else None, free)]; at = q.end()
                        body = ''.join(got) + text[at:]
                        known = f'{ob}=veil({v});if({ob}!={v})return 77;' if veil else f'{ob}={v};'
                        f = f'w{len(fs)}'
                        fs.append((f, f'{ob} = {v}{" by a test" if veil else ""}; {name}: {wr[0]} in place {i}, {t[0]} in place {j}',
                                   f'int {f}(int n,int m){{int r=0;unsigned t=0;{"int k;" if ob == "k" else ""}{wr[2]}{known}{body.replace(K, ob)}return r*31+t;}}'))
    # the shapes the set was made after, as they were written
    for z in ['int k=0,r=0,g=m;for(k=n;g--;){if(k)r+=5;else r+=1;}return r;', 'int k=0,r=0;if((k=n)&&({if(k)r=7;else r=9;1;}))r++;return r;',
              'int k=0,r=0;if(m==1)r=3;else if((k=n)&&({if(k)r=7;else r=9;1;}))r++;return r;', 'int k=0,r=0;switch((k=n)+({0;})){case 0:r=1;break;default:if(k)r=2;else r=3;}return r;',
              'int k=0,r=0;switch((k=n,({if(k)r=7;else r=9;m;}))){case 0:r+=20;default:r++;}return r;']:
        fs.append((f'w{len(fs)}', 'as found: ' + z, f'int w{len(fs)}(int n,int m){{{z}}}'))
    return head, other, fs, 'four'


def held(ASM):
    """Set 4, `held`: a declared object takes its value from a place; then the place is changed; the object is tested, and must have the old value.
    PLACE x EXPR (PLACE) x POSITION of the declaration; for each a const int, the place set to 0 and `if`, and one of the others of each in turn."""
    S = 'struct S{int a;long b;int v[3];int bf:5;};'
    head = S + '''int g; static int s; struct S gs; extern int id(int); extern int set(int,int*); extern void out(int);
int sg(int x){g=x;out(x);return x;} static int ws(int x){s=x;out(x);return x;} void sgs(int x){gs.a=x;gs.v[1]=x;}'''
    other = 'int e; void w(int x){e=x;} void out(int x){e=x;} int id(int x){return x;} int set(int x,int*p){*p=x;return x;}'
    # name, what is declared, as it is written, as it is read, a writer of its own, whether it is an int with an address
    P = [('k', 'int k;', 'k', 'k', 'k^=1;', 1), ('n', '', 'n', 'n', 'n+=m;', 1), ('g', '', 'g', 'g', 'sg(m);', 1), ('s', '', 's', 's', 'ws(m);', 1), ('gs.a', '', 'gs.a', 'gs.a', 'sgs(m);', 1),
         ('ls.a', 'struct S ls={0};', 'ls.a', 'ls.a', 'ls=gs;', 1), ('ls.bf', 'struct S ls={0};', 'ls.bf', 'ls.bf', 'ls.bf+=m;', 0), ('la[1]', 'int la[3]={0};', 'la[1]', 'la[1]', '__builtin_memset(la,0,sizeof la);', 1),
         ('la[m&1]', 'int la[3]={0};const int h=m&1;', 'la[h]', 'la[h]', 'la[1]=m;', 1), ('*p', 'int k,*p=&k;', '(*p)', '(*p)', 'k=m;', 1), ('l', 'long l;', 'l', 'l', 'l=(long)m<<32;', 0),
         ('c', 'signed char c;', 'c', 'c', 'c=(signed char)(m*128);', 0), ('b', '_Bool b;', 'b', 'b', 'b=!b;', 0), ('d', 'double d;', 'd', '(int)d', 'd=d*0.5+m;', 0)]
    E = ['R', 'R+1', '!R', 'R&1', '(signed char)R', 'R?3:0', 'R+m', 'R*2-2', 'R==1', 'R?n:5', '(R,R)', '({R;})', 'R<2&&m', 'id(R)']
    Q = ['int', 'volatile int', 'register int', 'const long', 'const _Bool', 'const unsigned char', 'const volatile int', 'const short', '__auto_type']
    # D the declaration of q, V what q takes, Y q's type, C the change, T the test of q, U a test of the place, W the place as written
    O = [l.split(' :: ') for l in '''
block :: D C T U
inner :: {D{C}T}U
forhead :: for(Y q=V;;){C T break;}U
forturns :: for(Y q=V;m-->0;){T C}U
body :: for(int i_=0;i_<m;i_++){D C T}U
body2 :: while(m-->0){D T C T}U
stex :: r+=({D C T q;});U
case :: switch(m){case 0:{D C T break;}case 1:C default:{D T C T}}U
chain :: int a_=V;Y q=a_;C a_=m;T U
chain2 :: Y a_=V;Y q=a_;C T U
chain3 :: int a_,b_;a_=V;b_=a_;C a_=0;Y q=b_;b_=1;T U
declarators :: Y q=V,z_=(W=0,5);T C T r+=z_;
branch :: if(m&1){D C T}else{D T C T}U
back :: {int i_=0;L_:;{D C T}if(i_++<m)goto L_;}U
ifchange :: D if(m&1){C}T U
loopchange :: D for(int i_=0;i_<m;i_++){C T}T U
array :: const int q_[2]={V,1};C T_ U
member :: const struct S z_={.a=V};C T_ U
literal :: const int*q_=(const int[]){V,1};C T_ U
staticconst :: static const int y_=1;D C if(y_&&q)t=t*3+1;T U
assigned :: int q;q=V;C T U
pointer :: const int*z_=&W;C T_ U
returned :: D C if(q)return 7;U T
twice :: D C {Y q_=V;C T T_ }U
'''.strip().split('\n')]
    T = [('if', 'if(X)t=t*3+1;else t=t*3+2;'), ('tern', 't=t*3+(X?1:2);'), ('not', 'if(!X)t=t*3+1;'), ('and', 'if(X&&m!=1)t=t*3+1;'), ('eq', 't=t*3+(X==1);'), ('or', '(void)(X||(t=t*3+1));'),
         ('sw', 'switch((int)X){case 0:t=t*3+1;break;case 1:t=t*3+2;break;default:t=t*3;}'), ('val', 't=t*3+X;'), ('gt', 'if(X>0)t=t*3+1;else t=t*3+2;'), ('loop', 'while(X){t=t*3+1;break;}')]
    fs = []; n = 0
    for pn, decl, w, rd, own, adr in P:
        for on, text in O:
            if on == 'pointer' and not adr: continue
            for e in E if on != 'pointer' else ['R'] * 4:
                n += 1
                for turn in (0, 1):
                    C = [f'{w}=0;', own, f'{w}=1;', f'{w}=m;', f'{w}++;', f'if(m)={w};'.replace(f'=' + w, f'{w}=0', 1), f'{w}=!{rd};'][0 if not turn else 1 + n % 6]
                    if adr and turn and n % 5 == 0: C = f'set(m,&{w});'
                    y = 'const int' if not turn else Q[n % len(Q)]; tn, t = T[0 if not turn else 1 + n // 2 % (len(T) - 1)]
                    v = e.replace('R', rd); src = 'n' if not turn or n % 3 else str(n // 3 % 2)
                    if y == '__auto_type' and on == 'declarators': y = 'int'
                    z = {'array': 'q_[0]', 'literal': 'q_[0]', 'member': 'z_.a', 'pointer': '(*z_)', 'twice': 'q_'}.get(on, 'q')
                    m = {'D': f'{y} q={v};', 'V': v if on != 'array' and on != 'literal' or ',' not in v else f'({v})', 'Y': y, 'C': C, 'T': t.replace('X', 'q'), 'T_': t.replace('X', z), 'U': f'if({rd})t=t*3+1;', 'W': w}
                    body = re.sub(r'(?<![A-Za-z_])(T_|[DVYCTUW])(?![A-Za-z_])', lambda x: m[x.group(1)], text)
                    f = f'h{len(fs)}'
                    fs.append((f, f'{pn} = {src}; {on}: {y} = {v}; then {C} {tn}',
                               f'int {f}(int n,int m){{int r=0;unsigned t=0;{decl}{"" if w == "n" and src == "n" else f"{w}={src};"}{body}return r*31+t;}}'))
    for z in ['const int m_=n;n=0;if(m_)return 1;return 2;', 'int a,b;a=n;b=a;n=0;if(b)return 1;return 2;']:
        fs.append((f'h{len(fs)}', 'as found: ' + z, f'int h{len(fs)}(int n,int m){{{z}}}'))
    return head, other, fs, 'four'


EDGES = [0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 15, 16, 31, 32, -1, -2, -5, -16, -17, 0x7e, 0x7f, 0x80, 0x81, 0xfe, 0xff, 0x100, -128, -129, 0x7ffe, 0x7fff, 0x8000, 0x8001, 0xffff, 0x10000, -0x8000, -0x8001,
         0x7ffffffe, 0x7fffffff, 0x80000000, 0x80000001, 0xfffffffe, 0xffffffff, 0x100000000, -0x7fffffff, -0x80000000, -0x80000001, 0x7fffffffff, 0x8000000000, 0xffffffffff, 2**63 - 2, 2**63 - 1, -2**63, -2**63 + 1]


def edges(ASM, part='edges'):
    """Set 5, `edges`: comparisons with constants at the types' edges; the arguments are EDGES, each with three second arguments. (`guarded` below shares its types and places.)"""
    B = lambda n, s: (-(1 << n - 1), (1 << n - 1) - 1) if s else (0, (1 << n) - 1)
    # name, C's type, bits, signed, the bit-field's width or None
    Y = [('signed char', 8, 1, 0), ('unsigned char', 8, 0, 0), ('char', 8, 0, 0), ('short', 16, 1, 0), ('unsigned short', 16, 0, 0), ('int', 32, 1, 0), ('unsigned', 32, 0, 0), ('long', 64, 1, 0),
         ('unsigned long', 64, 0, 0), ('_Bool', 1, 0, 0), ('int', 5, 1, 5), ('unsigned', 5, 0, 5), ('unsigned', 31, 0, 31), ('long', 40, 1, 40), ('unsigned long', 40, 0, 40), ('enum U', 32, 0, 0), ('enum N', 32, 1, 0)]
    fl = {(t, w): f'f{i}' for i, (t, _, _, w) in enumerate(Y)}
    head = 'enum U{U0,U5=5,U9=9};enum N{N1=-1,N5=5};struct F{' + ''.join(f'{t} {fl[t, w]}{f":{w}" if w else ""};' for t, _, _, w in Y) + '};struct F gf;' + ''.join(f'{t} g{i};' for i, (t, _, _, w) in enumerate(Y) if not w)
    other = 'void w(int x){(void)x;}'
    O = ['<', '<=', '>', '>=', '==', '!=']
    def con(v, k=0):
        """v as C writes it; k: its spelling, 0 plain, 1 with u, 2 with l."""
        s = str(v) if abs(v) < 100 else hex(v)
        if v == -2**63: return '(-0x7fffffffffffffffl-1)'
        if v == -2**31: s = '(-0x7fffffff-1)'
        elif v < 0: s = f'({s})'
        elif k: s += 'ul' if v >= 2**63 else ' ul'[k].strip()
        return s
    def name(i): t, n, s, w = Y[i]; return t + (f':{w}' if w else '')
    def fun(i, body, j=None, label='', kind=None):
        """x of type i (and y of type j) in one of five kinds of places, in turn."""
        t, n, s, w = Y[i]; k = kind if kind is not None else len(fs) % (5 if part == 'edges' else 7); f = ('c' if part == 'edges' else 'd') + str(len(fs))
        if j is not None: body = f'{Y[j][0]} y=({Y[j][0]})b;' + body if not Y[j][3] else f'struct F o={{0}};o.{fl[Y[j][0], Y[j][3]]}=b;' + re.sub(r'\by\b', f'o.{fl[Y[j][0], Y[j][3]]}', body)
        at = lambda x: re.sub(r'\bx\b', x, body)
        if k in (5, 6): fs.append((f, f'{name(i)} x, an inlined function\'s: {label or body}', f'static inline __attribute__((always_inline)) int {f}_({t} x,long b){{{body}}} int {f}(long a,long b){{' + (f'struct F q={{0}};q.{fl[t, w]}=a;return {f}_(q.{fl[t, w]},b);}}' if w else f'return {f}_(({t})a,b);}}'))); return
        if w: fd = fl[t, w]; txt = f'struct F q={{0}};q.{fd}=a;' + at(f'q.{fd}') if k % 2 else f'gf.{fd}=a;' + at(f'gf.{fd}')
        elif k == 0: txt = f'{t} x=({t})a;' + body
        elif k == 2: txt = f'g{i}=({t})a;' + at(f'g{i}')
        elif k == 3: txt = f'{t} v=({t})a,*p=&v;' + at('(*p)')
        elif k == 4: txt = f'gf.{fl[t, w]}=({t})a;' + at(f'gf.{fl[t, w]}')
        else: fs.append((f, f'{name(i)} x, a parameter{f", {name(j)} y" if j is not None else ""}: {label or body}', f'static __attribute__((noinline)) int {f}_({t} x,long b){{{body}}} int {f}(long a,long b){{return {f}_(({t})a,b);}}')); return
        fs.append((f, f'{name(i)} x{f", {name(j)} y" if j is not None else ""}: {label or body}', f'int {f}(long a,long b){{{txt}}}'))
    F1 = ['if(@)return 1;return 2;', 'return @;', 'return @?3:4;', 'if(!(@))return 1;return 2;', 'while(@)return 1;return 2;', 'int r=@;return r+1;', 'if((@)&&b!=77)return 1;return 2;', 'int r=5;if(@)r=6;return r;']
    fs = []; lists = []
    if part == 'guarded':
        # Set 6: a guard on x; in its arm, its else, behind an early return a test on a conversion of x; and the other way round. Each type x each operator of
        # the guard x each conversion; the test's operator, the form and the constants in turn.
        T2 = [('sc', 'signed char', 8, 1), ('uc', 'unsigned char', 8, 0), ('ss', 'short', 16, 1), ('us', 'unsigned short', 16, 0), ('si', 'int', 32, 1), ('ui', 'unsigned', 32, 0), ('sl', 'long', 64, 1), ('ul', 'unsigned long', 64, 0), ('bo', '_Bool', 1, 0)]
        inl = 'static inline __attribute__((always_inline)) '
        head += ''.join(f'{inl}{t} cv_{a}({t} y){{return y;}}{inl}int gt_{a}({t} y,long c){{return y>c;}}{inl}int lt_{a}({t} y,long c){{return c>y;}}{inl}int in_{a}({t} y,{t} l,{t} h){{if(y<l)return 0;if(y>h)return 0;return 1;}}' for a, t, _, _ in T2) + 'extern int hit(int);'
        other += 'int hit(int x){return x+10;}'
        # @ the guard, % the test
        F3 = ['if(@){if(%)return 1;return 2;}return 3;', 'if(@){if(%)return 1;return 2;}else{if(%)return 3;return 4;}', 'if(!(@))return 5;if(%)return 1;return 2;', 'if(@)return 5;if(%)return 1;return 2;',
              'if(%){if(@)return 1;return 2;}if(@)return 3;return 4;', 'if(%)return 5;if(@)return 1;return 2;', 'if(@&&%)return 1;return 2;', 'if((%)||(@))return 1;return 2;', 'return (@)?(%)?1:2:(%)?3:4;',
              'while(@){if(%)return 1;return 2;}return %;', 'if(@){if(%){if(@)return 1;return 2;}return 3;}return 4;', 'int r=0;if(@){if(!(%))r=hit(1);r+=2;}return r;', 'int r=0;if(%){if(!(@))r=hit(1);r+=2;}return r;',
              'int r=1;if(@){r=2;if(%)r=3;}if(%)r+=4;return r;', 'if(!(%))return 5;if(@)return 1;return 2;']
        for i, (t, n, s, w) in enumerate(Y):
            lo, hi = B(n, s); wide = 'ul' if n > 32 else 'u'; un = '' if n < 31 or n > 31 and not s else wide
            V = [(f'({u})x', m, z) for a, u, m, z in T2] + [(f'cv_{a}(x)', m, z) for a, u, m, z in T2] + [(f'({{{u} y=x;y;}})', m, z) for a, u, m, z in T2]
            V += [(e, 32, 1) for e in ([f'x+1{un}', f'x+5{un}', f'x-1{un}', f'x-5{un}', f'x*2{un or wide}'] + ([f'-(x+0{un})'] if un else ['-x']) + ['~x', '!x', 'x&7', 'x&0x80', 'x&1', 'x>>1', 'x>>3', '(x|1)', '(x^1)', 'x%5', 'x/2', f'(signed char)(x+1{un})', f'(int)(x-5{un})'])]
            V += [('gt_' + a, m, z) for a, _, m, z in T2] + [('lt_' + a, m, z) for a, _, m, z in T2] + [('in_' + a, m, z) for a, _, m, z in T2]
            G = [5, 0, lo, hi, 0x7f, 5, -1, 1, 0xff, 0x80, hi - 1, lo + 1, 0x7fffffff, 6, 0x80000000, 0xffffffff]
            for a, o1 in enumerate(O):
                for vi, (v, m, z) in enumerate(V):
                    if (vi + a + i) % 4: continue   # a quarter of it
                    l2, h2 = B(m, z)
                    for q in [(a + vi + i) % 3]:   # range(3): three times as many
                        e = a * 7 + vi * 5 + q * 3 + i; c1 = G[(e + e // 16) % 16]; c2 = [0, c1, 0xff, h2, c1 + 1, 1, l2, c1 - 1, -1, 5, 0x7f, h2 + 1, 0x80][(e * 4 + e // 13 + q) % 13]; o2 = O[(a + vi + q * 2 + e // 7) % 6]
                        cap = min(max(c2, l2), h2); c2 = c2 if -2**63 <= c2 < 2**64 else cap; c3 = con(c2, [0, 1, 0, 0, 2][e % 5])
                        if v[:3] in ('gt_', 'lt_'): te = f'{v}(x,{con(min(c2, 2**63 - 1))})' + ('' if q else '==0')
                        elif v[:3] == 'in_': te = f'{v}(x,{con(l2 if q else min(1, cap))},{con(cap)})'
                        else: te = f'{v}{o2}{c3}' if e % 3 else f'{c3}{o2}{v}'
                        gu = f'x{o1}{con(c1, [0, 0, 1][e % 3])}'; fun(i, F3[(e + vi + a) % len(F3)].replace('@', gu).replace('%', te) if '%' not in te else F3[(e + vi + a) % len(F3)].replace('@', gu).replace('%', '\0').replace('\0', te))
        # Where the mistake would show: what is known of x, taken to hold of its conversion too (or the other way round, or a constant's own signedness
        # forgotten), decides the test, and C's answer differs for one of the arguments. Worked out here by C's rules; spread over types, conversions, operators.
        cut = lambda v, m, z: int(v != 0) if m == 1 else (v % (1 << m)) - ((1 << m) if z and v % (1 << m) >= 1 << m - 1 else 0)
        op = {'<': lambda p, q: p < q, '<=': lambda p, q: p <= q, '>': lambda p, q: p > q, '>=': lambda p, q: p >= q, '==': lambda p, q: p == q, '!=': lambda p, q: p != q}
        kt = lambda c, u: (32, 0) if u and c < 2**32 else (32, 1) if -2**31 <= c < 2**31 else (32, 0) if 0 <= c < 2**32 else (64, 1) if c < 2**63 else (64, 0)
        def cmp(v, m, z, o, c, u):
            # v of m bits, signed or not, against the constant c (u: written with u), as C does it
            a = (m, z) if m >= 32 else (32, 1); b = kt(c, u); t = (a[0], int(a[1] and b[1])) if a[0] == b[0] else max(a, b); return op[o](cut(v, *t), cut(c, *t))
        got = {}
        for i, (t, n, s, w) in enumerate(Y):
            lo, hi = B(n, s); xs = sorted({cut(v, n, s) for v in EDGES} | {lo, lo + 1, hi, hi - 1})
            for a2, u2, m, z in T2:
                if (m, z) == (n, s): continue
                pairs = [(v, cut(v, m, z)) for v in xs]
                for turned in (0, 1):   # 0: the guard on x, the test on its conversion; 1: turned round
                    gm, gz, am, az = (m, z, n, s) if turned else (n, s, m, z)
                    for o1 in O:
                        for c1 in (5, 0, 1, 0x7f, 0x80, 0xfe, hi - 1, -1, 0x7ffffffe, 0x80000000):
                            g = [cmp(p[turned], gm, gz, o1, c1, 0) for p in pairs]
                            for arm in (True, False):
                                ins = [p for p, q in zip(pairs, g) if q == arm]
                                for o2 in O if ins else ():
                                    for c2, u in ((0, 0), (c1, 0), (c1 - 1, 0), (c1 + 1, 0), (0xff, 1), (-1, 0)):
                                        said = {op[o2](p[turned], c2) for p in ins}
                                        if len(said) == 1 and any(cmp(p[1 - turned], am, az, o2, c2, u) not in said for p in ins): got.setdefault((i, a2, turned, o1, arm), []).append((c1, o2, c2, u, u2))
        for q, ((i, a2, turned, o1, arm), l) in enumerate(sorted(got.items())):
            for z in range(2):   # range(3): half as many again
                c1, o2, c2, u, u2 = l[(q * 7 + z * (len(l) // 3 + 1)) % len(l)]; v = [f'({u2})x', f'cv_{a2}(x)', f'({u2})x', f'({{{u2} y=x;y;}})'][(q + z) % 4]; g, te = (v, 'x') if turned else ('x', v)
                gu = f'{g}{o1}{con(c1)}'; te = f'{te}{o2}{con(c2, u)}'
                f3 = (['if(@){if(%)return 1;return 2;}return 3;', 'if(!(@))return 3;if(%)return 1;return 2;', 'int r=0;if(@){if(!(%))r=hit(1);r+=2;}return r;', 'return (@)?(%)?1:2:3;'] if arm else
                      ['if(@)return 3;if(%)return 1;return 2;', 'if(@)return 3;else{if(%)return 1;return 2;}', 'int r=0;if(!(@)){if(!(%))r=hit(1);r+=2;}return r;', 'return (@)?3:(%)?1:2;'])[(q + z * 3) % 4]
                fun(i, f3.replace('@', gu).replace('%', te), kind=(0, 5, 1)[(q // 4 + z) % 3])
        for z in ['unsigned u=a;if(u>5){if((int)u>0)return 1;return 2;}return 3;', 'unsigned u=a;if(u>5){if((int)u==-2)return 1;return 2;}return 3;',
 'unsigned u=a;if(u<=5)return 3;if((int)u>0)return 1;return 2;', 'signed char c=a;if(c>255u){if(c>=0)return 1;return 2;}return 3;']:
            fs.append((f'd{len(fs)}', 'as found: ' + z, f'int d{len(fs)}(long a,long b){{{z}}}'))
        fs.append((f'd{len(fs)}', 'as found: (signed char) a > 255u, inlined, an assertion in its arm', inl + f'int as_(unsigned char a,long b){{int r=0;if((signed char)a>255u){{if(!(a>127))r=hit(1);r+=2;}}return r;}}int d{len(fs)}(long a,long b){{return as_(a,b);}}'))
        return head, other, fs, 'edges'
    # one test: each type, each constant, each operator, the sides in turn
    for i, (t, n, s, w) in enumerate(Y):
        lo, hi = B(n, s); L = [0, 1, 5, -1, lo, lo + 1, hi, hi - 1, lo - 1, hi + 1, 0x7f, 0x80, 0xff, 0x7fffffff, 0x80000000, 0xffffffff, 0x100000000, -128, -0x80000000, 2**63 - 1, 2**63, 2**64 - 1, -2**63]
        L = [v for q, v in enumerate(L) if -2**63 <= v < 2**64 and v not in L[:q]]; lists.append(L)
        for ci, c in enumerate(L):
            for oi, o in enumerate(O):
                cc = con(c, [0, 1, 0, 2, 0][(ci + oi + i) % 5]); fun(i, F1[(ci + oi + len(fs) // 6) % len(F1)].replace('@', f'x{o}{cc}' if (ci + oi) % 2 else f'{cc}{o}x'))
    # two tests: each type, each two operators, five of the forms in turn; the second constant beside the first or another of the list
    F2 = ['if(@){if(%)return 1;return 2;}if(%)return 3;return 4;', 'if(!(@))return 5;if(%)return 1;return 2;', 'if(@&&%)return 1;return 2;', 'if(@||%)return 1;return 2;', 'return (@)+2*(%);',
          'if(@)return %;return 2+(%);', 'while(@){if(%)return 1;return 2;}return %?3:4;', 'if((@)&&!(%))return 1;if((%)||!(@))return 2;return 3;', 'if(@)x=C;if(%)return 1;return 2;', 'if(@){if((unsigned)x$)return 1;return 2;}return (int)x$?3:4;',
          'if(@){if((unsigned char)x$)return 1;return 2;}return (long)x$?3:4;', 'return (@)?(%)?1:2:(%)?3:4;', 'for(int i=0;i<2;i++){if(@){if(%)return 1+i*8;}else if(%)return 2+i*8;x=D;}return 3;']
    for i, (t, n, s, w) in enumerate(Y):
        L = lists[i]; lo, hi = B(n, s)
        for a, o1 in enumerate(O):
            for b, o2 in enumerate(O):
                for q in range(5):
                    z = len(fs); c1 = L[(z * 7 + a) % len(L)] if q % 2 else [0, 1, 5, lo, hi, 5][(a + b + q) % 6]; c2 = [c1, c1 + 1, c1 - 1, c1 + 5, L[(z * 5 + b) % len(L)]][(z + q) % 5]
                    if not -2**63 <= c2 < 2**64: c2 = c1
                    m = {'@': f'x{o1}{con(c1)}', '%': f'x{o2}{con(c2)}' if z % 3 else f'{con(c2)}{o2}x', 'C': con(min(max(c2, lo), hi)), 'D': con(min(max(c1, lo), hi)), '$': o2 + con(c2)}
                    fun(i, re.sub('[@%$]|\\b[CD]\\b', lambda x: m[x.group()], F2[(a * 6 + b + q * 5 + i) % len(F2)]))
    # a difference below a bound, and other arithmetic before the test; where the type is signed and as wide as int, in unsigned
    for i, (t, n, s, w) in enumerate(Y):
        nar = n < 32 or not s; p = 'u' if n == 31 else ''   # x:31 is an int in arithmetic, and x+1 would overflow it
        for k in (1, 5, 0x7f, 0xff):
            for l in (1, 3, 0x80):
                for u in ([f'x-{k}<{l}', f'x+{k}{p}>{l}'] if nar else []) + [f'(unsigned)x-{k}u<{l}', f'(unsigned long)x-{k}<={l}', f'(unsigned char)(x-{k}l)<{l}' if n < 64 else f'(unsigned char)((unsigned)x-{k})<{l}']:
                    fun(i, F1[len(fs) % 5].replace('@', u))
        for u in ('x/2<5', 'x%8<3', '(x>>1)>=3', '(x&7)>5', '(x&0x80)>0', '~x<0', '(x|1)>0', '!x<1', '(signed char)x<0', '(short)x>5', '(int)x<0', '(unsigned)x>5', '(long)x>=0', '(_Bool)x>0', '(int)x>5u', 'x==(unsigned char)x', 'x==(signed char)x', 'x==(int)x'):
            fun(i, F1[len(fs) % 5].replace('@', u))
    # switch with ranges
    for i, (t, n, s, w) in enumerate(Y):
        lo, hi = B(n, s)
        if n == 1: C = [['0', '1'], ['0 ... 1'], ['1']]
        else: C = [['0 ... 5', '6 ... 9'], ['1', '2 ... 4', f'{con(hi - 1)} ... {con(hi)}'], [f'{con(lo)} ... {con(lo + 1)}', '5'], [f'{con(lo)} ... 5', f'8 ... {con(hi)}'], [f'6 ... {con(hi)}'], [f'{con(lo)} ... 4', '6'], [con(hi), con(lo), '3', '5', '7', '9', '11', '13']]
        for q in range(2 * len(C)):
            sw = ''.join(f'case {c}:return {z + 1};' for z, c in enumerate(C[q // 2])); fun(i, f'switch(x){{{sw}default:return 20;}}' if q % 2 else f'if(x>5){{switch(x){{{sw}default:return 20;}}}}switch(x){{{sw.replace("return ", "return 30+")}default:return 40;}}')
    # two objects: each two types, two operators in turn
    for i in range(len(Y)):
        for j in range(len(Y)):
            a = (i + j) % 6; b = (i * 2 + j + 3) % 6
            fun(i, F1[len(fs) % 5].replace('@', f'x{O[a]}y'), j); fun(i, f'if(x{O[a]}y){{if(x{O[b]}y)return 1;return 2;}}if(y{O[b]}x)return 3;return 4;', j)
    for z in ['unsigned u=a;if(u>5)return 1;return 2;', 'unsigned u=a;if(u>5&&u<10)return 1;return 2;', 'unsigned u=a;if(u>5){if(u<3)return 1;return 2;}return 3;']:
        fs.append((f'c{len(fs)}', 'as found: ' + z, f'int c{len(fs)}(long a,long b){{{z}}}'))
    return head, other, fs, 'edges'


def shadow(ASM):
    """Set 7, `shadow`: two objects of one name, k, one inside the other's scope, with a value handed between them in j; what is held of the one asked of the other: its constant, its
    bound in bits, a guard, its address, that it is written, its type, its place across a call. OUTER x SHAPE x INNER'S VALUE; the inner's type and the questions in turn."""
    inl = 'static inline __attribute__((always_inline)) '
    # (HOLD: an assertion that only the walk finds dead; a function that holds one is copied into its caller, and what is held of the argument is asked there)
    head = '#ifdef ASK_\nextern void held_(void) __attribute__((error("held")));\n#define HOLD {int q_=1;q_=0;if(q_)held_();}\n#else\n#define HOLD\n#endif\nextern int k; int g; extern int hit(int); extern int id(int); extern void out(int); extern int set(int,int*);\n' + ''.join(inl + x + '\n' for x in [
        'int wide(int a){int r=0;if(a>255){r=1;HOLD if(a>100000)r+=hit(1);}return r;}', 'int small(int a){int r=0;if(a<2)r=5;else{r=1;HOLD if(a>100000)r+=hit(1);}return r;}',
        'int bits(int a){HOLD return a&~255?1:a&~1?2:3;}', 'int wide_k(int k){int r=0;if(k>255){r=1;HOLD if(k>100000)r+=hit(1);}return r;}', 'int own_k(int a){int k=a;HOLD if(k>255)return 1;return k&~7?2:3;}',
        'int two_k(int k){int r;HOLD {int j=k;int k=1;if(j>1)k=j;r=k>255?1:k>1?2:3;}return r*4+(k>255?1:k>1?2:3);}', 'int set_k(int k,int v){HOLD int j=k;k=v;if(k>255)return 1+(j>255);return 3+(j>255);}',
        'long long_k(long k){HOLD if(k>0xffffffffl)return 1;if(k>255)return 2;return 3;}', 'int char_k(signed char k){HOLD if(k<0)return 1;if(k>5)return 2;return 3;}'])
    other = 'int e; int k; void w(int x){e=x;} void out(int x){e=x;} int id(int x){return x;} int hit(int x){return x+10;} int set(int x,int*p){*p=x;return x;}'
    # the outer object, and whether it may be written
    U = [('int k=300;', 1), ('int k=1;', 1), ('const int k=300;', 0), ('int k=n?300:1;', 1), ('signed char k=n?-3:5;', 1), ('unsigned long k=(1ul<<40)+n;', 1), ('int k=n;', 1), ('int k=300,*p=&k;*p=n+300;', 1), ('_Bool k=n;', 1), ('static int k;k=n*200;', 1),
         ('register int k=m;', 1), ('int k=1;if(n)k|=300;', 1)]
    # how the inner one stands: Y its type, V its value, Q questions of the k in sight, O a write of the k in sight, C a call
    H = [l.split(' :: ') for l in '''
block :: {Y k=V;Q}Q
written :: {Y k=1;if(n)k=V;Q}Q
ored :: {int k=1;if(n)k|=V;Q}Q
later :: {Y k;k=V;Q}Q
call :: {Y k=V;C Q}C Q
twice :: {Y k=V;Q}{Y k=1;Q}Q
deep :: {Y k=V;{int j=k;int k=1;if(m)k=j;Q}Q}Q
after :: {Y k=V;Q O Q}Q
outerset :: O{Y k=V;Q}O Q
loop :: for(int i_=0;i_<m;i_++){Q Y k=V;Q}Q
loopset :: for(int i_=0;i_<m;i_++){Y k=1;if(i_)k=V;Q O}Q
forhead :: for(Y k=V;;){Q break;}Q
forbody :: for(int k=0;k<2;k++){Q{Y k=V;Q}}Q
stex :: r+=({Y k=V;Q id(1);});Q
stexinit :: {Y k=({int z_=V;z_+0;});Q}Q
stexshadow :: {long z_=({int k=1;if(m)k=V;Q k;});Q r+=z_&7;}Q
typeof :: {__typeof__(k) k=V;Q}Q
typeof2 :: {__typeof__(k) z_=k,k=V;Q r+=z_&3;}Q
typeof3 :: {__typeof__(({Y k=V;k;})) k=1;Q}Q
sizeof :: {Y k=sizeof k;Q}Q
second :: {Y z_=k,k=V;Q r+=z_&3;}Q
static :: {static int k=1;k=V;Q}Q
staticconst :: {static const int k=2;Q}Q
extern :: {extern int k;k=V;Q}Q
label :: if(m)goto k;r++;k:Q
tag :: {struct k{int k;}z_={V};Q r+=z_.k&7;}Q
member :: {struct{Y k;int j;}z_={.k=V};z_.j=k;Q r+=(z_.k==z_.j);}Q
enumconst :: {enum{k=2};Q}Q
typedef :: {typedef signed char k;k z_=V;r+=z_&7;}Q
branch :: if(m&1){Y k=V;Q}else{Y k=1;Q}Q
case :: switch(m){case 0:{Y k=V;Q}case 1:Q break;default:{Y k=1;Q O Q}}Q
vla :: {int z_[(k&7)+1];int k=sizeof z_;Q}Q
array :: {int z_[2]={V,1};int*k=z_;r+=k[0]&7;r+=k[1];}Q
pointer :: {Y k=V;Y*z_=&k;C if(*z_>1)r++;Q}Q
addressed :: {int k=1;set(V,&k);Q}Q
back :: {int i_=0;L_:;{Y k=V;Q}if(i_++<m)goto L_;}Q
'''.strip().split('\n')]
    Y = ['int', 'signed char', 'unsigned long', 'unsigned char', 'int', 'short', '_Bool', 'unsigned', 'const int', 'long']
    V = ['j', '1', 'n?j:1', '300', 'n', 'j&1', '(m?300:j)']
    A = ['t=t*7+wide(k);', 't=t*7+small(k);', 'if(k==300)t=t*7+1;else t=t*7+2;', 't=t*7+bits(k);', 't=t*7+wide_k(k);', 'if(k>1){t=t*7+1;if(k>255)t=t*7+3;}', 't=t*7+own_k(k);', 't=t*7+two_k(k);', 't=t*7+set_k(k,V);', 'if(!k)t=t*7+1;else t=t*7+2;',
         't=t*7+(int)(k&7);', 't=t*7+long_k(k);', 't=t*7+char_k(k);', 't=t*7+wide_k(1)+wide_k(k);', 'switch((int)k){case 1:t=t*7+1;break;case 300:t=t*7+2;break;default:t=t*7+3;}', 't=t*7+sizeof k;', 't=t*7+(k<0);', 'if(k<=255)t=t*7+1;else if(k==300)t=t*7+2;']
    W = ['k=j;', 'k=1;', 'k|=300;', 'k=n;', 'k++;', 'k&=1;']; W2 = [x for x in W if x != 'k++;']
    fs = []; n = 0
    for ui, (u, writes) in enumerate(U):
        for hi, (hn, h) in enumerate(H):
            for vi, v in enumerate(V):
                n += 1
                for turn in (0, 1):
                    y = Y[0] if not turn else Y[1 + n % (len(Y) - 1)]; c = [0]
                    if y == 'const int' and re.search(r'\bO\b|k;k=V|k=1;if', h): y = 'short'
                    def one(x):
                        x = x.group(); z = c[0]
                        if x == 'Q': c[0] += 1; return (A[0] + A[1] if not turn and not z % 2 else A[(n * 5 + z * 7 + turn * 3) % len(A)] + (A[(n + z) % 6] if turn else '')).replace('V', v)
                        if x == 'O': c[0] += 1; q = W2 if u.startswith('signed') or y in ('signed char', '_Bool') else W; return q[(n + z) % len(q)] if writes or hn in ('after', 'loopset', 'case') and z else ''
                        return {'Y': y, 'V': v, 'C': f'out((int)j);' if n % 2 else 'g=id(n);'}[x]
                    if not writes and hn in ('loopset',): pass
                    f = f's{len(fs)}'; fs.append((f, f'{u} {hn}: {y} k, {v}', f'int {f}(int n,int m){{int r=0;unsigned t=0;{u}{"long" if "long" in u or turn and n % 2 else "int"} j=k;{re.sub(chr(92) + "b[QOYVC]" + chr(92) + "b", one, h)}return r*31+t;}}'))
    # the shapes the set was made after, in this set's words
    for z in ['int k=300;int j=k;{int k=1;if(n)k=j;return wide(k)*10+small(k);}', 'int k=300;int j=k;{int k=1;if(n)k|=j;return wide(k);}', 'int a=n?300:1;{int r=a;int a=0;if(n>1)a=r;return wide(a);}', 'int k=1;if(n)k=k|300;if(n>2)k=k^7;return wide(k);']:
        fs.append((f's{len(fs)}', 'as found: ' + z, f'int s{len(fs)}(int n,int m){{{z}}}'))
    return head, other, fs, 'four'


SETS = {'store': store_test, 'known': known_value, 'where': where, 'held': held, 'edges': edges, 'guarded': lambda ASM: edges(ASM, 'guarded'), 'shadow': shadow}
# how a set's functions are called: their parameters' types, and what the table's loop does with T[i].f
HOW = {'two': ('int,int', 'for(int n=0;n<3;n++)for(int k=0;k<3;k++)printf(" %d",T[i].f(n,k));'), 'three': ('int,int,int', 'for(int n=0;n<3;n++)for(int k=0;k<3;k++){w(0);printf(" %d",T[i].f(3,n,k));}'),
       'four': ('int,int', 'for(int n=0;n<3;n++)for(int k=0;k<4;k++)printf(" %d",T[i].f(n,k));'),
       'edges': ('long,long', 'for(int n=0;n<N;n++){long a=E[n];printf(" %d",T[i].f(a,a));printf(" %d",T[i].f(a,(long)((unsigned long)a+1)));printf(" %d",T[i].f(a,E[(n*7+3)%N]));}')}


def second(n):
    """The arguments of `edges`' n-th answer, as the table's loop gives them."""
    a = EDGES[n // 3]; return a, [a, (a + 1 + 2**63) % 2**64 - 2**63, EDGES[(n // 3 * 7 + 3) % len(EDGES)]][n % 3]
# (char is unsigned on both machines, as the judge's fixtures have it: `edges` and `guarded` reckon with that)
OPTS = '-std=gnu11 -funsigned-char -fno-strict-aliasing'
# --ask-walk: what stands first in every function, so that native-obj goes through it with what is known (it does so only where a call that its declaration makes
# an error is left without that, or where a condition asks __builtin_constant_p of a parameter). Neither changes an answer; without optimization gcc keeps the call, so -O0 has none
ASK = {'call': ('extern void bad_(void) __attribute__((error("asked")));\n#ifdef ASK_\n#define WALK_(p) {int q_=1;q_=0;if(q_)bad_();}\n#else\n#define WALK_(p)\n#endif', ' -DASK_'),
       'constant': ('#define WALK_(p) if(__builtin_constant_p(p))return 99;', '')}

# --ask-tests KIND: what c2r's own judge of a compile-time assertion (arbace.kernel.c2r.sites) holds of each `if`'s condition and of each `?:` on a name: bad_ has GNU's attribute `error` where TOLD_ is
# defined, else it is a call like another, and gcc's assembly says whether it kept it. `imm`: the number itself, as an asm statement's immediate where it is known; its answers are run.
# `is` and `isnt` ask what gcc's knowledge has no part in, whether the test may be true, or false, at all; there bad_ says so in the answers, so that a call left out that is made is seen by the run.
TESTS = {'true': '__builtin_constant_p(tq_)&&tq_', 'false': '__builtin_constant_p(tq_)&&!tq_', 'known': '__builtin_constant_p(tq_)', 'unknown': '!__builtin_constant_p(tq_)', 'is': '(__builtin_constant_p(tq_)|1)&&tq_', 'isnt': '(__builtin_constant_p(tq_)|1)&&!tq_', 'imm': None}


def tests(kind, arch):
    if kind == 'imm': return '#define TEST_(e...) ({int tq_=!!(e),ta_;if(__builtin_constant_p(tq_))__asm__("%s":"=r"(ta_):"i"(tq_));else ta_=tq_;ta_;})' % ('mov %w0,%1' if arch == 'arm64' else 'movl %1,%0')
    return '#ifdef TOLD_\nextern void bad_(void) __attribute__((error("asked")));\n#else\nextern void bad_(void);\n#endif\n#define TEST_(e...) ({int tq_=!!(e);if(%s)bad_();tq_;})' % TESTS[kind]


def asked(t):
    """The text T of a function with TEST_( ) round each `if`'s condition and round a name that `?:` asks."""
    out, i = '', 0
    for m in re.finditer(r'\bif\(', t):
        if m.start() < i: continue   # (one inside another's condition stays)
        d, j = 1, m.end()
        while d: d += {'(': 1, ')': -1}.get(t[j], 0); j += 1
        out += t[i:m.end()] + 'TEST_(' + t[m.end():j - 1] + '))'; i = j
    return re.sub(r'\br=(\w+)\?', r'r=TEST_(\1)?', out + t[i:])


def asking(fs):
    """The set's functions with WALK_(a parameter) before their first statement; one whose head isn't found ends the program."""
    out = []
    for f, label, t in fs:
        t, k = re.subn(r'\b(int %s\(([^()]*)\)\{)' % f, lambda m: '%sWALK_(%s)' % (m[1], 'n' if re.search(r'\bn\b', m[2]) else re.search(r'(\w+)\s*(,|$)', m[2])[1]), t)
        if k != 1: sys.exit(f'--ask-walk: {k} heads of {f}')
        out.append((f, label, t))
    return out


def write(o):
    """The units: PART.c (the functions), PART.main.c (the table that calls them); other.c beside; the parts' names."""
    head, other, fs, how = SETS[o.set](ASMS[o.arch]); total = len(fs)
    if o.ask_walk: head += '\n' + ASK[o.ask_walk][0]; fs = asking(fs)
    if o.names:
        want = {l.split()[1] for l in open(o.names, encoding='utf-8') if l.strip() and l[0] != '#' and l.split()[0] == o.set}; fs = [x for x in fs if x[0] in want]
    if o.ask_tests: head += '\n' + tests(o.ask_tests, o.arch); fs = [(f, label, asked(t)) for f, label, t in fs]; fs = [x for x in fs if 'TEST_(' in x[2]]
    if o.limit: fs = fs[::max(1, len(fs) // o.limit)][:o.limit]
    os.makedirs(o.work, exist_ok=True); put = lambda n, t: open(os.path.join(o.work, n), 'w', encoding='utf-8').write(t + '\n'); parts = []
    put('other.c', other); q = -(-len(fs) // o.parts) if o.parts else {'store': 877, 'known': 110, 'where': 600, 'held': 600, 'edges': 1100, 'guarded': 1100, 'shadow': 600}[o.set]
    for i in range(0, len(fs), q):
        nm = f'{o.set}{i // q}'; own = fs[i:i + q]; ps, loop = HOW[how]
        put(nm + '.c', head + '\n' + '\n'.join(t for _, _, t in own))
        table = 'enum{N=%d};static const long E[N]={%s};' % (len(EDGES), ','.join(str(v) + 'l' if v > -2**63 else '(-0x7fffffffffffffffl-1)' for v in EDGES)) if how == 'edges' else ''
        put(nm + '.main.c', table + 'extern int printf(const char*,...);extern int fflush(void*);void w(int);' + '\n'.join(f'int {f}({ps});' for f, _, _ in own) + f'\nstatic const struct{{const char*n;int(*f)({ps});}}T[]={{'
            + ','.join(f'{{"{f}",{f}}}' for f, _, _ in own) + '};' + ('extern int atoi(const char*);int main(int c_,char**v_){for(unsigned i=c_>1?atoi(v_[1]):0;' if o.road == 'rust' else 'int main(void){for(unsigned i=0;') + 'i<sizeof T/sizeof*T;i++){printf("%s:",T[i].n);fflush(0);' + loop + 'printf("\\n");}}')
        parts.append((nm, own))
    print(f'{o.set}: {len(fs)} functions of {total} in {len(parts)} parts, for {o.arch}, in {o.work}'); return parts


# the other side of a sample: no library; `put` and the start are test/core/native-link's. A function that ends the program has its name printed
SAY = '''extern long put(const char *s, long n);
static char line_[4096]; static int len_;
static void say_(const char *s) { while (*s) line_[len_++] = *s++; }
static void num_(int v) { char d[12]; int m = 0; unsigned u = v; if (v < 0) u = -u; do d[m++] = '0' + u % 10; while (u /= 10); line_[len_++] = ' '; if (v < 0) line_[len_++] = '-'; while (m) line_[len_++] = d[--m]; }
'''


def sample(o):
    """SET.c and SET.main.c in o.work of the functions that the file o.names lists (SET NAME ..., a line each), of every set it names; one text for both machines."""
    want = {}
    for l in open(o.names, encoding='utf-8'):
        if l.strip() and l[0] != '#': want.setdefault(l.split()[0], []).append(l.split()[1])
    os.makedirs(o.work, exist_ok=True); put = lambda n, t: open(os.path.join(o.work, n), 'w', encoding='utf-8').write(t + '\n')
    for name, names in want.items():
        head, other, fs, how = SETS[name](NAMES); own = [x for x in fs if x[0] in names]; ps, loop = HOW[how]
        if len(own) != len(names): sys.exit(f'{name}: of {len(names)} names {len(own)} are functions of the set: {sorted(set(names) - {f for f, _, _ in fs})}')
        text = '\n'.join(f'/* {f}: {label.replace("*/", "* /").replace("/*", "/ *")} */\n{t}' for f, label, t in own)
        if any('\n' in t for _, _, t in own): sys.exit(f'{name}: a function of more than a line')   # (native-sets cuts one out by its lines)
        put(name + '.c', f'/* Written by sets.py sample: {len(own)} functions of the set `{name}` (README.md). */\n' + (macros() if re.search('|'.join(v.split('(')[0] + r'\(' for v in NAMES.values()), text) else '') + head + '\n' + text)
        table = 'enum{N=%d};static const long E[N]={%s};\n' % (len(EDGES), ','.join(str(v) + 'l' if v > -2**63 else '(-0x7fffffffffffffffl-1)' for v in EDGES)) if how == 'edges' else ''
        put(name + '.main.c', f'/* Written by sets.py sample: the other side of {name}.c. */\n' + other + '\n' + SAY + table + '\n'.join(f'int {f}({ps});' for f, _, _ in own) + f'\nstatic const struct{{const char*n;int(*f)({ps});}}T[]={{'
            + ''.join(f'\n{{"{f}",{f}}},' for f, _, _ in own) + '\n};\nint run(long*sp){for(unsigned i=0;i<sizeof T/sizeof*T;i++){say_(T[i].n);say_(":");put(line_,len_);len_=0;' + loop.replace('printf(" %d",', 'num_(') + 'say_("\\n");put(line_,len_);len_=0;}return 0;}')
    print('sample: ' + ', '.join(f'{len(v)} of {k}' for k, v in want.items()))


def sh(cmd, **k): return subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, **k)


def held(asm):
    """The functions of gcc's assembly that call bad_."""
    f, out = None, set()
    for l in asm.split('\n'):
        m = re.match(r'([a-z]+\d+\w*):', l)
        if m: f = m[1]
        elif re.search(r'\b(bl|b|call|jmp)\s+bad_\b', l): out.add(f)
    return out


def rust(o):
    """The functions by c2r (arbace.kernel.c2r's object units): its Rust, of the machine --rust-arch, as C (rs2c.py) and so by gcc without rustc, beside gcc's two levels on this machine. A function that c2r leaves in C
    isn't asked. With --ask-tests TRUE.. the calls of bad_ besides: one that c2r leaves out and gcc -O2 keeps is an assertion c2r lets pass and gcc doesn't."""
    import importlib.util
    spec = importlib.util.spec_from_file_location('rs2c', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'rs2c.py')); rs2c = importlib.util.module_from_spec(spec); spec.loader.exec_module(rs2c)
    parts = write(o); at = lambda *n: os.path.abspath(os.path.join(o.work, *n)); asks = ' -DASK_' if o.set == 'shadow' or o.ask_walk == 'call' else ''; cc = shlex.split(o.cc) + OPTS.split() + ['-w']; tell = o.ask_tests not in ('', 'imm')
    here, work, o.arch, o.work = o.arch, o.work, o.rust_arch, at('ours'); ours = write(o); o.arch, o.work = here, work; bad = asked = left = lets = 0; fail = False; rows = {}
    def gcc(*a):
        r = sh(cc + list(a))
        if r.returncode: sys.exit('the C compiler: ' + ' '.join(a) + '\n' + r.stdout[:2000])
    if tell: open(at('other.c'), 'a').write('extern int printf(const char*,...);void bad_(void){printf(" !");}\n' if o.ask_tests in ('is', 'isnt') else 'void bad_(void){}\n')
    gcc('-O2', '-c', at('other.c'), '-o', at('other.o'))
    todo = parts if o.do == 'run' else []; turn = 0
    for nm, _ in todo:
        if os.path.exists(at('rs', nm + '.rs')): os.remove(at('rs', nm + '.rs'))
    while todo and turn < 6:   # (a function that c2r refuses for good, an assertion that always fails, keeps its unit from being printed: the unit once more without it)
        with open(at('list'), 'w') as l:
            for nm, _ in todo: l.write('\t'.join([nm, at('ours', nm + '.c'), ('--target=aarch64-linux-gnu -mgeneral-regs-only ' if o.rust_arch == 'arm64' else '') + OPTS + asks + (' -DTOLD_' if tell else '')]) + '\n')
        r = sh(shlex.split(o.wrap) + [os.path.join(o.root, 'bin/core-kernel'), 'c2r-objects', at('list'), at('rs')], cwd=o.root, env={**os.environ, 'C2R_LEAVE': '1'}); open(at('ours.log'), 'a' if turn else 'w').write(r.stdout); again = []; turn += 1
        for l in open(at('rs', 'objects.tsv')): x = l.rstrip('\n').split('\t'); rows[x[0]] = x
        for nm, own in todo:
            if os.path.exists(at('rs', nm + '.rs')) or rows.get(nm, ['', ''])[1] != 'partial': continue
            no = {l.split('\t')[0] for l in open(at('rs', nm + '.fns.tsv')) if l.split('\t')[1:2] == ['refused'] or 'an assertion in the C shim' in l}; t = open(at('ours', nm + '.c')).read(); n = 0
            for f, label, x in dict(ours)[nm]:
                if (f in no or f + '_' in no) and x + '\n' in t: t = t.replace(x + '\n', '', 1); n += 1
            if n: open(at('ours', nm + '.c'), 'w').write(t); again.append((nm, own)); print(f'  {nm}: without {n} that c2r refuses')
        todo = again
    if o.do != 'run':
        for l in open(at('rs', 'objects.tsv')): x = l.rstrip('\n').split('\t'); rows[x[0]] = x
    for nm, own in parts:
        x = rows.get(nm, [nm, 'no row']); names = {f for f, _, _ in own}
        if not os.path.exists(at('rs', nm + '.rs')): print(f'  {nm} is not printed: {" ".join(x[1:2])} {x[12] if len(x) > 12 else ""} {x[13][:300] if len(x) > 13 else ""}'); fail = True; continue
        text = open(at('rs', nm + '.rs')).read()
        if o.plant:   # one function's Rust that answers otherwise
            f = own[len(own) // 2][0]; k = text.find(f' fn {f}('); k = text.find('{', text.find('-> i32', k)); text = text[:k + 1] + ' if true { return 12345; } ' + text[k + 1:]; print('planted in', f)
        c, out = rs2c.unit(text); open(at(nm + '.r.c'), 'w').write(c); mine = set(re.findall(r'\bfn (\w+)\(', re.sub(r'(?s)unsafe extern "C" \{.*?\n\}', '', text))) & names
        gone = {n for n, _ in out}; mine -= gone
        for n, w in out: print(f'  {nm} {n}: rs2c: {w}'); fail = True
        # (the C shim: what stays in C, which the Rust may call. Where this machine's assembler doesn't take it, a function that names a function or an object of it isn't asked)
        shim, extra = at('rs', nm + '.shim.c'), []
        if os.path.exists(shim):
            open(at(nm + '.shim.c'), 'w').write(re.sub(r'__attribute__\(\((?:__)?(?:error|warning)(?:__)?\("[^"]*"\)\)\)', '', open(shim).read())); r = sh(cc + ['-O2', '-c', at(nm + '.shim.c'), '-o', at(nm + '.shim.o')])
            if r.returncode == 0: extra = [at(nm + '.shim.o')]
            else:
                out = sorted(set(re.findall(r'\bc2r_asm_\w+', c))); held_ = sorted(set(re.findall(r'\bstatic (?:mut )?(c2r_obj_\w+)', ''.join(re.findall(r'(?s)unsafe extern "C" \{.*?\n\}', text)))))
                extra = [at(nm + '.none.c')]; open(extra[0], 'w').write(''.join(f'int {n}(){{return -77777;}}\n' for n in out) + ''.join(f'__attribute__((aligned(64))) char {n}[65536];\n' for n in held_))
                mine -= {f for f, b in re.findall(r'(?s)\bfn (\w+)\([^\n]*\{\n(.*?)\n\}', text) if 'c2r_asm_' in b or any(n in b for n in held_)}
        rest = names - mine; left += len(rest)
        open(at(nm + '.stub.c'), 'w').write(''.join(f'__attribute__((weak)) int {n}(){{return -77777;}}\n' for n in sorted(rest)))
        r = sh(shlex.split(o.cc) + ['-std=gnu11', '-w', '-fwrapv', '-fno-strict-aliasing', '-fno-builtin', '-O1', '-c', at(nm + '.r.c'), '-o', at(nm + '.o')])
        if r.returncode: print(nm, "'s text is no C:", r.stdout[:800]); fail = True; continue
        for k in ('O0', 'O2'): gcc('-' + k, *(asks.split() if k == 'O2' else []), at(nm + '.c'), at(nm + '.main.c'), at('other.o'), '-static', '-no-pie', '-o', at(f'{nm}.{k}'))
        r = sh(cc + ['-O1', '-static', '-no-pie', at(nm + '.main.c'), at(nm + '.stub.c'), *extra, at(nm + '.o'), at('other.o'), '-o', at(nm + '.ours')])
        if r.returncode: print(nm, "isn't linked with our text:", r.stdout[-600:]); fail = True; continue
        said = {}
        for k in ('O0', 'O2', 'ours'):
            said[k] = {}; first = 0
            while first < len(own):   # (a function that ends the program, a trap where c2r left a call out, is named, and the program goes on behind it)
                try: r = subprocess.run([at(f'{nm}.{k}'), str(first)], stdout=subprocess.PIPE, text=True, timeout=o.timeout)
                except subprocess.TimeoutExpired as x: r = subprocess.CompletedProcess([], f'no end in {o.timeout} s', x.stdout.decode() if isinstance(x.stdout, bytes) else x.stdout or '')
                got = [l.split(':', 1) for l in r.stdout.split('\n') if ':' in l]; said[k].update(got); first += len(got)
                if r.returncode and got: said[k][got[-1][0]] += f' ended with {r.returncode}'
                elif r.returncode or not got: print(nm, k, 'ended with', r.returncode, 'after', first, 'of', len(own), 'functions'); fail = True; break
        kept = set()
        if tell: gcc('-O2', *asks.split(), '-S', at(nm + '.c'), '-o', at(nm + '.s')); kept = held(open(at(nm + '.s')).read())
        bodies = dict(re.findall(r'(?s)\bfn (\w+)\([^\n]*\{\n(.*?)\n\}', text)) if tell else {}
        for f, label, _ in own:
            if f not in mine: continue
            a, b, c = (said[k].get(f) for k in ('O0', 'O2', 'ours'))
            if a != b: print('  gcc against itself:', f, label, '| O0', a, '| O2', b); fail = True; continue
            asked += 1
            if a != c: bad += 1; print(f'  WRONG {nm} {f}: {label} | gcc{a} | ours{c}')
            if tell:
                # (a call that stands in the Rust is rustc's to find dead, and the link's to refuse: nothing is let pass)
                stands = 'bad_()' in bodies.get(f, 'bad_()')
                if f in kept and not stands and o.ask_tests not in ('is', 'isnt'): lets += 1; print(f'  LET PASS {nm} {f}: {label} | {o.ask_tests}: gcc -O2 keeps the call, c2r leaves it out')
    print(f'{o.set}, Rust of {o.rust_arch}{", " + o.ask_tests if o.ask_tests else ""}: {asked} asked, {bad} wrong' + (f', {lets} let pass' if tell else '') + f', {left} left in C' + (', and something failed' if fail else '')); return 1 if bad or lets or fail or not asked else 0


def run(o):
    parts = write(o); at = lambda n: os.path.abspath(os.path.join(o.work, n)); asks = ASK[o.ask_walk][1] if o.ask_walk else ' -DASK_' if o.set == 'shadow' else ''; cc = shlex.split(o.cc) + OPTS.split() + ['-w']; bad = asked = 0; fail = False
    def gcc(*a):
        r = sh(cc + list(a))
        if r.returncode: sys.exit('the C compiler: ' + ' '.join(a) + '\n' + r.stdout[:2000])
    gcc('-O2', '-c', at('other.c'), '-o', at('other.o'))
    if o.plant:   # gcc in our place, one function of each part answering otherwise: it must be found
        for nm, own in parts:
            t = open(at(nm + '.c')).read(); f = own[len(own) // 2][0]; t = re.sub(r'\b%s\(' % f, f + '_was(', t) + 'int %s(%s){return 1+%s_was(%s);}\n' % ((f, 'long a,long b', f, 'a,b') if o.set in ('edges', 'guarded') else (f, 'int a,int b,int c', f, 'a,b,c') if o.set == 'store' else (f, 'int a,int b', f, 'a,b'))
            open(at(nm + '.planted.c'), 'w').write(t); gcc('-O2', *asks.split(), '-c', at(nm + '.planted.c'), '-o', at(nm + '.o')); print('planted in', f)
    elif o.do == 'run':
        with open(at('list'), 'w') as l:
            for nm, _ in parts:
                if os.path.exists(at(nm + '.o')): os.remove(at(nm + '.o'))
                l.write('\t'.join([nm, at(nm + '.c'), ('--target=aarch64-linux-gnu ' if o.arch == 'arm64' else '') + OPTS + asks, ('--hosted ' + o.ours).strip()]) + '\n')
        r = sh(shlex.split(o.wrap) + [os.path.join(o.root, 'bin/core-kernel'), 'native-obj', at('list'), at('')], cwd=o.root); open(at('ours.log'), 'w').write(r.stdout)
        for l in r.stdout.split('\n'):
            if re.search(r'\t(ok|refused|error)\t', l): print('  ' + l[:300])
        if r.returncode: print('  native-obj ended with', r.returncode, '-', at('ours.log'))
    for nm, own in parts:
        said = {}
        for k in ('O0', 'O2'): gcc('-' + k, *(asks.split() if k == 'O2' else []), at(nm + '.c'), at(nm + '.main.c'), at('other.o'), '-static', '-no-pie', '-o', at(f'{nm}.{k}'))
        if not os.path.exists(at(nm + '.o')): print(nm, 'has no object of ours'); fail = True; continue
        r = sh(cc + ['-O1', '-static', '-no-pie', at(nm + '.main.c'), at(nm + '.o'), at('other.o'), '-o', at(nm + '.ours')])
        if r.returncode: print(nm, "isn't linked with our object:", r.stdout[-600:]); fail = True; continue
        for k in ('O0', 'O2', 'ours'):
            try: r = subprocess.run([at(f'{nm}.{k}')], stdout=subprocess.PIPE, text=True, timeout=o.timeout)
            except subprocess.TimeoutExpired as x: r = subprocess.CompletedProcess([], f'no end in {o.timeout} s', x.stdout.decode() if isinstance(x.stdout, bytes) else x.stdout or '')
            said[k] = dict(l.split(':', 1) for l in r.stdout.split('\n') if ':' in l)
            if r.returncode or len(said[k]) != len(own): print(nm, k, 'ended with', r.returncode, 'after', len(said[k]), 'of', len(own), 'functions'); fail = True
        for f, label, _ in own:
            a, b, c = (said[k].get(f) for k in ('O0', 'O2', 'ours'))
            if a != b: print('  gcc against itself:', f, label, '| O0', a, '| O2', b); fail = True; continue
            asked += 1
            if a == c: continue
            bad += 1
            if o.set in ('edges', 'guarded') and c:
                d = [(q, x, y) for q, (x, y) in enumerate(zip(a.split(), c.split())) if x != y]
                print(f'  WRONG {nm} {f}: {label} |', '; '.join('a %d, b %d: gcc %s, ours %s' % (*second(q), x, y) for q, x, y in d[:3]), f'| {len(d)} of {len(a.split())}')
            else: print(f'  WRONG {nm} {f}: {label} | gcc{a} | ours{c}')
    print(f'{o.set}: {asked} asked, {bad} wrong' + (', and something failed' if fail else '')); return 1 if bad or fail or not asked else 0


a = argparse.ArgumentParser(); a.add_argument('do', choices=['write', 'run', 'compare', 'sample']); a.add_argument('--set', choices=list(SETS), default='store'); a.add_argument('--arch', choices=list(ASMS), default='arm64')
a.add_argument('--work', required=True, help='a directory for all that is made'); a.add_argument('--root', default='.', help='the checkout whose bin/core-kernel is asked'); a.add_argument('--cc', default='gcc')
a.add_argument('--parts', type=int, default=0, help='units; 0: by the size the set wants'); a.add_argument('--limit', type=int, default=0, help='so many functions, spread over the set'); a.add_argument('--ours', default='', help="native-obj's options beside --hosted")
a.add_argument('--names', default='', help='a file of lines SET FUNCTION ..: these functions alone (failed.tsv; for sample: sample/names)'); a.add_argument('--wrap', default='', help='a command that the build is run under'); a.add_argument('--timeout', type=int, default=20, help="seconds a program of a part may run"); a.add_argument('--ask-walk', choices=list(ASK), default='', help='begin every function with what makes native-obj go through it with what is known: a call that must not be left, or __builtin_constant_p of a parameter'); a.add_argument('--road', choices=['native', 'rust'], default='native', help="native: native-obj's object; rust: c2r's Rust, as C (rs2c.py)"); a.add_argument('--rust-arch', choices=list(ASMS), default='amd64', help="the machine whose Rust is asked")
a.add_argument('--ask-tests', choices=list(TESTS), default='', help="ask what the translator's judge of assertions holds of each test"); a.add_argument('--plant', action='store_true', help='no native-obj: gcc in its place with one wrong function in each part')
o = a.parse_args(); o.root = os.path.abspath(o.root)
if o.do == 'write': write(o)
elif o.do == 'sample': sample(o)
else: sys.exit(rust(o) if o.road == 'rust' else run(o))
