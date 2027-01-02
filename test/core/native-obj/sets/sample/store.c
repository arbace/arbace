/* Written by sets.py sample: 40 functions of the set `store` (README.md). */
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
struct S{int a;long b;unsigned char c;int v[3];int bf:5;struct{int z;}in;}; union U{int i;unsigned char b[4];short h[2];}; void w(int);
extern int e; extern int ea[4]; extern struct S es; extern int ext(int); extern void set(int,int*); extern void none(void); extern int cst(int) __attribute__((const)); extern int pur(int) __attribute__((pure)); extern int*esc;
int g; static int s; int ga[4]; static int sa[4]; struct S gs; static struct S ss; long gl; unsigned char gc; _Bool gb; int*gp=&g; int*sp=&s; static int*ssp=&s; double gd; float gf; union U gu; static union U su; int**gpp=&gp; struct S*gsp=&gs; volatile int gv; int*np; static int*snp;
void w(int x){g=x;s=x;ga[1]=x;sa[1]=x;gs.a=x;gs.v[1]=x;gs.in.z=x;gs.bf=x;gs.c=x;ss.a=x;ss.v[1]=x;ss.in.z=x;ss.bf=x;gl=x;gc=x;gb=x;gd=x;gf=x;gu.i=x;su.i=x;np=x?&g:0;snp=x?&s:0;extern void w2(int);w2(x);if(esc)*esc=x;} static void ws(int x){s=x;ss.a=x;sa[1]=x;g=x;gs.a=x;ga[1]=x;ss.v[1]=x;gs.v[1]=x;su.i=x;gu.i=x;snp=x?&s:0;np=x?&g:0;ss.bf=x;gs.bf=x;gl=x;gc=x;gb=x;gd=x;gf=x;ss.in.z=x;gs.in.z=x;gs.c=x;}
/* f0_if: g = 0; call; if */
int f0_if(int pr,int n,int k){int r=0;esc=0;g=0;w(n);if(g)r=1;else r=2;esc=0;return r;}
/* f0_sw: g = 0; call; sw */
int f0_sw(int pr,int n,int k){int r=0;esc=0;g=0;w(n);switch((long)g){case 0:r=3;break;case 1:r=4;break;default:r=5;}esc=0;return r;}
/* f1_if: g = 1; call; if */
int f1_if(int pr,int n,int k){int r=0;esc=0;g=1;w(n);if(g)r=1;else r=2;esc=0;return r;}
/* f4_if: g = 0; ext; if */
int f4_if(int pr,int n,int k){int r=0;esc=0;g=0;ext(n);if(g)r=1;else r=2;esc=0;return r;}
/* f4_sw: g = 0; ext; sw */
int f4_sw(int pr,int n,int k){int r=0;esc=0;g=0;ext(n);switch((long)g){case 0:r=3;break;case 1:r=4;break;default:r=5;}esc=0;return r;}
/* f5_if: g = 1; ext; if */
int f5_if(int pr,int n,int k){int r=0;esc=0;g=1;ext(n);if(g)r=1;else r=2;esc=0;return r;}
/* f10_if: g = 0; comma; if */
int f10_if(int pr,int n,int k){int r=0;esc=0;g=0;r=(w(n),5);if(g)r=1;else r=2;esc=0;return r;}
/* f11_if: g = 1; comma; if */
int f11_if(int pr,int n,int k){int r=0;esc=0;g=1;r=(w(n),5);if(g)r=1;else r=2;esc=0;return r;}
/* f11_sw: g = 1; comma; sw */
int f11_sw(int pr,int n,int k){int r=0;esc=0;g=1;r=(w(n),5);switch((long)g){case 0:r=3;break;case 1:r=4;break;default:r=5;}esc=0;return r;}
/* f14_if: g = 0; vla; if */
int f14_if(int pr,int n,int k){int r=0;esc=0;g=0;int v_[(w(n),2)];v_[0]=1;if(g)r=1;else r=2;esc=0;return r;}
/* f14_sw: g = 0; vla; sw */
int f14_sw(int pr,int n,int k){int r=0;esc=0;g=0;int v_[(w(n),2)];v_[0]=1;switch((long)g){case 0:r=3;break;case 1:r=4;break;default:r=5;}esc=0;return r;}
/* f15_if: g = 1; vla; if */
int f15_if(int pr,int n,int k){int r=0;esc=0;g=1;int v_[(w(n),2)];v_[0]=1;if(g)r=1;else r=2;esc=0;return r;}
/* f22_if: g = 0; for; if */
int f22_if(int pr,int n,int k){int r=0;esc=0;g=0;for(int i=0;i<k;i++){if(i)w(n);}if(g)r=1;else r=2;esc=0;return r;}
/* f23_if: g = 1; for; if */
int f23_if(int pr,int n,int k){int r=0;esc=0;g=1;for(int i=0;i<k;i++){if(i)w(n);}if(g)r=1;else r=2;esc=0;return r;}
/* f39_if: g = 1; xchg; if */
int f39_if(int pr,int n,int k){int r=0;esc=0;g=1;__atomic_exchange_n(&g,n,5);if(g)r=1;else r=2;esc=0;return r;}
/* f108_not: e = 0; asmm; not */
int f108_not(int pr,int n,int k){int r=0;esc=0;e=0;__asm__("":"+m"(e):"r"(n));STORE_M(&e);if(!e)r=1;else r=2;esc=0;return r;}
/* f177_cmp: ga[1] = 1; goto; cmp */
int f177_cmp(int pr,int n,int k){int r=0;esc=0;ga[1]=1;again:;if(n&&!k--)goto out;if(k>0){w(n);}out:;if(ga[1]==0)r=9;if(ga[1]!=0)r+=20;esc=0;return r;}
/* f247_if: ea[1] = 1; asmc; if */
int f247_if(int pr,int n,int k){int r=0;esc=0;ea[1]=1;STORE_P(&ea[1]);if(ea[1])r=1;else r=2;esc=0;return r;}
/* f316_and: gs.a = 0; incr; and */
int f316_and(int pr,int n,int k){int r=0;esc=0;gs.a=0;++*&gs.a;--*&gs.a;*&gs.a+=n;r=(gs.a&&k)+2*(gs.a||!k);esc=0;return r;}
/* f385_not: es.a = 1; for; not */
int f385_not(int pr,int n,int k){int r=0;esc=0;es.a=1;for(int i=0;i<k;i++){if(i)w(n);}if(!es.a)r=1;else r=2;esc=0;return r;}
/* f454_loop: ss.v[1] = 0; call; loop */
int f454_loop(int pr,int n,int k){int r=0;esc=0;ss.v[1]=0;w(n);for(r=0;ss.v[1]&&r<3;)r++;esc=0;return r;}
/* f524_if: gs.in.z = 0; cond; if */
int f524_if(int pr,int n,int k){int r=0;esc=0;gs.in.z=0;if(k)w(n);if(gs.in.z)r=1;else r=2;esc=0;return r;}
/* f593_and: gs.bf = 1; call; and */
int f593_and(int pr,int n,int k){int r=0;esc=0;gs.bf=1;w(n);r=(gs.bf&&k)+2*(gs.bf||!k);esc=0;return r;}
/* f662_only: gs.c = 0; none; only */
int f662_only(int pr,int n,int k){int r=0;esc=0;gs.c=0;none();if(gs.c)r=1;esc=0;return r;}
/* f732_if: gb = 0; vla; if */
int f732_if(int pr,int n,int k){int r=0;esc=0;gb=0;int v_[(w(n),2)];v_[0]=1;if(gb)r=1;else r=2;esc=0;return r;}
/* f801_if: gu.i = 1; call; if */
int f801_if(int pr,int n,int k){int r=0;esc=0;gu.i=1;w(n);if(gu.i)r=1;else r=2;esc=0;return r;}
/* f870_tern: su.b[0] = 0; retn; tern */
int f870_tern(int pr,int n,int k){int r=0;esc=0;su.b[0]=0;r=cst(n)+pur(n);r=su.b[0]?7:8;esc=0;return r;}
/* f890_if: *gp = 0; asmm; if */
int f890_if(int pr,int n,int k){int r=0;esc=0;*gp=0;__asm__("":"+m"(*gp):"r"(n));STORE_M(gp);if(*gp)r=1;else r=2;esc=0;return r;}
/* f892_if: *gp = 0; asmc; if */
int f892_if(int pr,int n,int k){int r=0;esc=0;*gp=0;STORE_P(gp);if(*gp)r=1;else r=2;esc=0;return r;}
/* f940_tern: *ssp = 0; for; tern */
int f940_tern(int pr,int n,int k){int r=0;esc=0;*ssp=0;for(int i=0;i<k;i++){if(i)w(n);}r=*ssp?7:8;esc=0;return r;}
/* f1009_only: gsp->a = 1; incr; only */
int f1009_only(int pr,int n,int k){int r=0;esc=0;gsp->a=1;++*&gsp->a;--*&gsp->a;*&gsp->a+=n;if(gsp->a)r=1;esc=0;return r;}
/* f1081_not: snp = 0; retn; not */
int f1081_not(int pr,int n,int k){int r=0;esc=0;snp=0;r=cst(n)+pur(n);if(!snp)r=1;else r=2;esc=0;return r;}
/* f1150_tern: la[1] = 0; condp; tern */
int f1150_tern(int pr,int n,int k){int r=0;esc=0;int la[3]={0};esc=la+1;la[1]=0;if(k>1)*&la[1]=n;r=la[1]?7:8;esc=0;return r;}
/* f1219_only: ls.v[k&1] = 1; ptr; only */
int f1219_only(int pr,int n,int k){int r=0;esc=0;struct S ls={0};esc=&ls.v[1];ls.v[k&1]=1;*&ls.v[1]=n;if(ls.v[k&1])r=1;esc=0;return r;}
/* f1289_if: *lp = 1; none; if */
int f1289_if(int pr,int n,int k){int r=0;esc=0;int l=0;int*lp=&l;esc=lp;*lp=1;none();if(*lp)r=1;else r=2;esc=0;return r;}
/* f1358_not: st = 0; vla; not */
int f1358_not(int pr,int n,int k){int r=0;esc=0;static int st;esc=&st;st=0;int v_[(w(n),2)];v_[0]=1;if(!st)r=1;else r=2;esc=0;return r;}
/* f1427_loop: l0 = 1; xchg; loop */
int f1427_loop(int pr,int n,int k){int r=0;esc=0;int l0=0;l0=1;__atomic_exchange_n(&l0,n,5);for(r=0;l0&&r<3;)r++;esc=0;return r;}
/* x0: shape int k=0;int(*p)[(k=n)]=0;if(k)return 1;return 2;} */
int x0(int pr,int n,int m){int k=0;int(*p)[(k=n)]=0;if(k)return 1;return 2;}
/* x15: shape int k=0;goto a;b:if(k)return 1;return 2;a:k=n;goto b;} */
int x15(int pr,int n,int m){int k=0;goto a;b:if(k)return 1;return 2;a:k=n;goto b;}
/* x18: shape int k=0;GOTO_MOVE();if(k)return 1;return 2;o:return k?3:4;} */
int x18(int pr,int n,int m){int k=0;GOTO_MOVE();if(k)return 1;return 2;o:return k?3:4;}
