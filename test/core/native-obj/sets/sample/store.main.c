/* Written by sets.py sample: the other side of store.c. */
struct S{int a;long b;unsigned char c;int v[3];int bf:5;struct{int z;}in;}; union U{int i;unsigned char b[4];short h[2];}; void w(int);int e;int ea[4];struct S es;int*esc;void w(int);void w2(int x){e=x;ea[1]=x;es.a=x;} int ext(int x){w(x);return x;} void set(int x,int*p){*p=x;} void none(void){} int cst(int x){return x+1;} int pur(int x){return x+2;} int two(int*a,int*b){*a=*b;return 1;}
extern long put(const char *s, long n);
static char line_[4096]; static int len_;
static void say_(const char *s) { while (*s) line_[len_++] = *s++; }
static void num_(int v) { char d[12]; int m = 0; unsigned u = v; if (v < 0) u = -u; do d[m++] = '0' + u % 10; while (u /= 10); line_[len_++] = ' '; if (v < 0) line_[len_++] = '-'; while (m) line_[len_++] = d[--m]; }
int f0_if(int,int,int);
int f0_sw(int,int,int);
int f1_if(int,int,int);
int f4_if(int,int,int);
int f4_sw(int,int,int);
int f5_if(int,int,int);
int f10_if(int,int,int);
int f11_if(int,int,int);
int f11_sw(int,int,int);
int f14_if(int,int,int);
int f14_sw(int,int,int);
int f15_if(int,int,int);
int f22_if(int,int,int);
int f23_if(int,int,int);
int f39_if(int,int,int);
int f108_not(int,int,int);
int f177_cmp(int,int,int);
int f247_if(int,int,int);
int f316_and(int,int,int);
int f385_not(int,int,int);
int f454_loop(int,int,int);
int f524_if(int,int,int);
int f593_and(int,int,int);
int f662_only(int,int,int);
int f732_if(int,int,int);
int f801_if(int,int,int);
int f870_tern(int,int,int);
int f890_if(int,int,int);
int f892_if(int,int,int);
int f940_tern(int,int,int);
int f1009_only(int,int,int);
int f1081_not(int,int,int);
int f1150_tern(int,int,int);
int f1219_only(int,int,int);
int f1289_if(int,int,int);
int f1358_not(int,int,int);
int f1427_loop(int,int,int);
int x0(int,int,int);
int x15(int,int,int);
int x18(int,int,int);
static const struct{const char*n;int(*f)(int,int,int);}T[]={
{"f0_if",f0_if},
{"f0_sw",f0_sw},
{"f1_if",f1_if},
{"f4_if",f4_if},
{"f4_sw",f4_sw},
{"f5_if",f5_if},
{"f10_if",f10_if},
{"f11_if",f11_if},
{"f11_sw",f11_sw},
{"f14_if",f14_if},
{"f14_sw",f14_sw},
{"f15_if",f15_if},
{"f22_if",f22_if},
{"f23_if",f23_if},
{"f39_if",f39_if},
{"f108_not",f108_not},
{"f177_cmp",f177_cmp},
{"f247_if",f247_if},
{"f316_and",f316_and},
{"f385_not",f385_not},
{"f454_loop",f454_loop},
{"f524_if",f524_if},
{"f593_and",f593_and},
{"f662_only",f662_only},
{"f732_if",f732_if},
{"f801_if",f801_if},
{"f870_tern",f870_tern},
{"f890_if",f890_if},
{"f892_if",f892_if},
{"f940_tern",f940_tern},
{"f1009_only",f1009_only},
{"f1081_not",f1081_not},
{"f1150_tern",f1150_tern},
{"f1219_only",f1219_only},
{"f1289_if",f1289_if},
{"f1358_not",f1358_not},
{"f1427_loop",f1427_loop},
{"x0",x0},
{"x15",x15},
{"x18",x18},
};
int run(long*sp){for(unsigned i=0;i<sizeof T/sizeof*T;i++){say_(T[i].n);say_(":");put(line_,len_);len_=0;for(int n=0;n<3;n++)for(int k=0;k<3;k++){w(0);num_(T[i].f(3,n,k));}say_("\n");put(line_,len_);len_=0;}return 0;}
