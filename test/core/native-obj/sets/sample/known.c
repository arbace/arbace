/* Written by sets.py sample: 40 functions of the set `known` (README.md). */
#ifdef __aarch64__
#define STORE_M(p) __asm__ volatile("str %w1,%0":"=m"(*p):"r"(n))
#define STORE_P(p) __asm__ volatile("str %w1,[%0]"::"r"(p),"r"(n):"memory")
#define MOVE() __asm__("mov %w0,%w1":"=r"(k):"r"(n))
#define GOTO_MOVE() __asm__ goto("cbz %w1,%l[o]\n mov %w0,%w1":"+r"(k):"r"(n)::o)
#define TWO_OUT() {long j_;__asm__("mov %w0,%w2\n mov %1,#1":"=&r"(k),"=r"(j_):"r"(n));}
#define ADD() __asm__("add %w0,%w0,%w1":"+r"(k):"r"(n))
#define GOTO_SKIP() __asm__ goto("cbnz %w0,%l[L_]"::"r"(m)::L_)
#define TO_FLOAT() __asm__("scvtf %s0,%w1":"=w"(d):"r"(n))
#else
#define STORE_M(p) __asm__ volatile("movl %1,%0":"=m"(*p):"r"(n))
#define STORE_P(p) __asm__ volatile("movl %1,(%0)"::"r"(p),"r"(n):"memory")
#define MOVE() __asm__("movl %1,%0":"=r"(k):"r"(n))
#define GOTO_MOVE() __asm__ goto("testl %1,%1\n jz %l[o]\n movl %1,%0":"+r"(k):"r"(n):"cc":o)
#define TWO_OUT() {long j_;__asm__("movl %2,%0\n movq $1,%1":"=&r"(k),"=r"(j_):"r"(n));}
#define ADD() __asm__("addl %1,%0":"+r"(k):"r"(n):"cc")
#define GOTO_SKIP() __asm__ goto("testl %0,%0\n jnz %l[L_]"::"r"(m):"cc":L_)
#define TO_FLOAT() __asm__("cvtsi2ssl %1,%0":"=x"(d):"r"(n))
#endif
struct S{int a;long b;int v[3];int bf:5;};
extern int ext(int);extern void w(int);extern int e;extern struct S es;int g;static int s;struct S gs;static struct S ss;extern int id(int);void sg(int x){g=x;s=x;gs.a=x;ss.a=x;ss.v[1]=x;}static int*esc;static void viaesc(int x){*esc=x;}static inline int inl(int*p,int x){*p=x;return x;}static inline __attribute__((always_inline)) int ai(int*p,int x){*p=x;return 0;}static inline __attribute__((always_inline)) int aig(int x){g=0;ext(x);if(g)return 1;return 2;}static inline __attribute__((always_inline)) int aik(int k,int x){int r=0;if(k)r=1;k=x;if(k)r+=2;return r;}static int once(int x){static int k=1;if(k){k=x;return 1;}return 2;}static const int cz=0;static int never;static int*np=&never;static int onlyread;
/* y8: k=0; cast; if; int */
int y8(int n,int m){int r=0;int k=0;void*q_=(int(*)[(k=n)+1])0;if(k)r+=1;else r+=2;return r;}
/* y24: k=1; szof; sw; unsigned */
int y24(int n,int m){int r=0;unsigned k=1;int z_=sizeof(int[(k=n)+1]);switch(k){case 0:r+=3;break;case 1:r+=4;break;default:r+=5;}return r;}
/* y43: k=0; ptr2; if; int */
int y43(int n,int m){int r=0;int k=0;int(*p_)[3][(k=n)+1]=0;if(k)r+=1;else r+=2;return r;}
/* y44: in a loop, k=0; ptr2 */
int y44(int n,int m){int r=0;for(int o_=0;o_<2;o_++){int k=0;int(*p_)[3][(k=n)+1]=0;if(k)r+=1;else r+=2;n=!n;}return r;}
/* y60: k=0; init; if; int */
int y60(int n,int m){int r=0;int k=0;int b_=(k=n);if(k)r+=1;else r+=2;return r;}
/* y76: k=1; inits; sw; unsigned */
int y76(int n,int m){int r=0;unsigned k=1;struct S z_={.b=(k=n)};switch(k){case 0:r+=3;break;case 1:r+=4;break;default:r+=5;}return r;}
/* y93: k=1; cls; lp; _Bool */
int y93(int n,int m){int r=0;_Bool k=1;struct S z_=(struct S){.v={[1]=(k=n)}};for(int j_=0;k&&j_<2;j_++)r+=3;return r;}
/* y109: in a loop, k=1; ret */
int y109(int n,int m){int r=0;for(int o_=0;o_<2;o_++){int k=1;r+=id((k=n));if(k)r+=1;else r+=2;n=!n;}return r;}
/* y126: k=1; shadow; if; int */
int y126(int n,int m){int r=0;int k=1;{int k=5;k=n+1;}k=n;if(k)r+=1;else r+=2;return r;}
/* y142: k=1; orr; if; int */
int y142(int n,int m){int r=0;int k=1;(void)(m||(k=n));if(k)r+=1;else r+=2;return r;}
/* y159: k=0; tern; tr; int */
int y159(int n,int m){int r=0;int k=0;(void)(m?(k=n):(k=n+1));r+=k?7:8;return r;}
/* y175: k=0; cp; nt; short */
int y175(int n,int m){int r=0;short k=0;(void)__builtin_constant_p((k=n));if(!k)r+=1;else r+=2;return r;}
/* y191: in a loop, k=0; sw */
int y191(int n,int m){int r=0;for(int o_=0;o_<2;o_++){int k=0;switch((k=n)){default:;}if(k)r+=1;else r+=2;n=!n;}return r;}
/* y208: k=0; wh; if; int */
int y208(int n,int m){int r=0;int k=0;while((k=n)&&m-->0);if(k)r+=1;else r+=2;return r;}
/* y224: k=1; whb; val; _Bool */
int y224(int n,int m){int r=0;_Bool k=1;while(m-->0){k=n;break;}r+=k*7;return r;}
/* y241: k=1; fo; an; _Bool */
int y241(int n,int m){int r=0;_Bool k=1;for(k=n;0;);r+=(k&&n)*2+(k||m);return r;}
/* y257: in a loop, k=1; cont */
int y257(int n,int m){int r=0;for(int o_=0;o_<2;o_++){int k=1;for(int i_=0;i_<2;i_++){if(m)continue;k=n;}if(k)r+=1;else r+=2;n=!n;}return r;}
/* y274: k=1; gotob; nt; _Bool */
int y274(int n,int m){int r=0;_Bool k=1;{int i_=0;L_:if(i_++<1){k=n;goto L_;}}if(!k)r+=1;else r+=2;return r;}
/* y290: k=1; asm1; if; int */
int y290(int n,int m){int r=0;int k=1;MOVE();if(k)r+=1;else r+=2;return r;}
/* y291: in a loop, k=1; asm1 */
int y291(int n,int m){int r=0;for(int o_=0;o_<2;o_++){int k=1;MOVE();if(k)r+=1;else r+=2;n=!n;}return r;}
/* y298: k=1; asm2; if; int */
int y298(int n,int m){int r=0;int k=1;TWO_OUT();if(k)r+=1;else r+=2;return r;}
/* y307: k=0; asm3; val; int */
int y307(int n,int m){int r=0;int k=0;ADD();r+=k*7;return r;}
/* y309: in a loop, k=1; asm3 */
int y309(int n,int m){int r=0;for(int o_=0;o_<2;o_++){int k=1;ADD();if(k)r+=1;else r+=2;n=!n;}return r;}
/* y316: k=1; asmg; if; int */
int y316(int n,int m){int r=0;int k=1;GOTO_SKIP();k=n;L_:;if(k)r+=1;else r+=2;return r;}
/* y327: k=1; memb; lp; unsigned */
int y327(int n,int m){int r=0;unsigned k=1;((struct S*)&(struct S){0})->a=1;k=n;for(int j_=0;k&&j_<2;j_++)r+=3;return r;}
/* y343: in a loop, k=1; addrx */
int y343(int n,int m){int r=0;for(int o_=0;o_<2;o_++){int k=1;{int*p_=&k;id(5);p_[0]=n;}if(k)r+=1;else r+=2;n=!n;}return r;}
/* y360: k=1; inl; if; int */
int y360(int n,int m){int r=0;int k=1;inl(&k,n);if(k)r+=1;else r+=2;return r;}
/* y376: k=1; out; if; int */
int y376(int n,int m){int r=0;int k=1;{extern void set(int,int*);set(n,&k);}if(k)r+=1;else r+=2;return r;}
/* y392: k=0; inc; sw; int */
int y392(int n,int m){int r=0;int k=0;k++;k+=n;switch(k){case 0:r+=3;break;case 1:r+=4;break;default:r+=5;}return r;}
/* y409: k=0; xor; nt; int */
int y409(int n,int m){int r=0;int k=0;k^=n;if(!k)r+=1;else r+=2;return r;}
/* y425: in a loop, k=0; chain */
int y425(int n,int m){int r=0;for(int o_=0;o_<2;o_++){int k=0;int j_=k=n;r+=j_*10;if(k)r+=1;else r+=2;n=!n;}return r;}
/* y442: k=0; st2; if; int */
int y442(int n,int m){int r=0;int k=0;k=n;k=k;if(k)r+=1;else r+=2;return r;}
/* y458: k=1; cond2; val; unsigned */
int y458(int n,int m){int r=0;unsigned k=1;if(m)k=n;else k=n+1;r+=k*7;return r;}
/* y475: k=1; deadl; an; unsigned */
int y475(int n,int m){int r=0;unsigned k=1;if(0){L_:k=n;goto M_;}if(m)goto L_;M_:;r+=(k&&n)*2+(k||m);return r;}
/* y491: in a loop, k=1; stex */
int y491(int n,int m){int r=0;for(int o_=0;o_<2;o_++){int k=1;r+=({int k_=n;k=k_;k;});if(k)r+=1;else r+=2;n=!n;}return r;}
/* y507: in a loop, k=1; narrow */
int y507(int n,int m){int r=0;for(int o_=0;o_<2;o_++){int k=1;{signed char c_=(k=n*256);r+=c_;}if(k)r+=1;else r+=2;n=!n;}return r;}
/* y519: shape return aig(n); */
int y519(int n,int m){return aig(n);}
/* y525: shape static int k=1;if(!k)return 1;k=n;return k?2:3; */
int y525(int n,int m){static int k=1;if(!k)return 1;k=n;return k?2:3;}
/* y541: shape int k=0;for(;;){k+=n;if(k)break;if(m--<=0)return 5;}return k */
int y541(int n,int m){int k=0;for(;;){k+=n;if(k)break;if(m--<=0)return 5;}return k;}
/* y546: shape float d=0;TO_FLOAT();if(d)return 1;return 2; */
int y546(int n,int m){float d=0;TO_FLOAT();if(d)return 1;return 2;}
