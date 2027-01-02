/* Written by sets.py sample: the other side of known.c. */
struct S{int a;long b;int v[3];int bf:5;};int e;struct S es;extern int g;extern struct S gs;int ext(int x){g=x;gs.a=x;e=x;es.a=x;return x;}void w(int x){ext(x);}void set(int x,int*p){*p=x;}int id(int x){return x;}
extern long put(const char *s, long n);
static char line_[4096]; static int len_;
static void say_(const char *s) { while (*s) line_[len_++] = *s++; }
static void num_(int v) { char d[12]; int m = 0; unsigned u = v; if (v < 0) u = -u; do d[m++] = '0' + u % 10; while (u /= 10); line_[len_++] = ' '; if (v < 0) line_[len_++] = '-'; while (m) line_[len_++] = d[--m]; }
int y8(int,int);
int y24(int,int);
int y43(int,int);
int y44(int,int);
int y60(int,int);
int y76(int,int);
int y93(int,int);
int y109(int,int);
int y126(int,int);
int y142(int,int);
int y159(int,int);
int y175(int,int);
int y191(int,int);
int y208(int,int);
int y224(int,int);
int y241(int,int);
int y257(int,int);
int y274(int,int);
int y290(int,int);
int y291(int,int);
int y298(int,int);
int y307(int,int);
int y309(int,int);
int y316(int,int);
int y327(int,int);
int y343(int,int);
int y360(int,int);
int y376(int,int);
int y392(int,int);
int y409(int,int);
int y425(int,int);
int y442(int,int);
int y458(int,int);
int y475(int,int);
int y491(int,int);
int y507(int,int);
int y519(int,int);
int y525(int,int);
int y541(int,int);
int y546(int,int);
static const struct{const char*n;int(*f)(int,int);}T[]={
{"y8",y8},
{"y24",y24},
{"y43",y43},
{"y44",y44},
{"y60",y60},
{"y76",y76},
{"y93",y93},
{"y109",y109},
{"y126",y126},
{"y142",y142},
{"y159",y159},
{"y175",y175},
{"y191",y191},
{"y208",y208},
{"y224",y224},
{"y241",y241},
{"y257",y257},
{"y274",y274},
{"y290",y290},
{"y291",y291},
{"y298",y298},
{"y307",y307},
{"y309",y309},
{"y316",y316},
{"y327",y327},
{"y343",y343},
{"y360",y360},
{"y376",y376},
{"y392",y392},
{"y409",y409},
{"y425",y425},
{"y442",y442},
{"y458",y458},
{"y475",y475},
{"y491",y491},
{"y507",y507},
{"y519",y519},
{"y525",y525},
{"y541",y541},
{"y546",y546},
};
int run(long*sp){for(unsigned i=0;i<sizeof T/sizeof*T;i++){say_(T[i].n);say_(":");put(line_,len_);len_=0;for(int n=0;n<3;n++)for(int k=0;k<3;k++)num_(T[i].f(n,k));say_("\n");put(line_,len_);len_=0;}return 0;}
