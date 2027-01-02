/* Written by sets.py sample: the other side of where.c. */
int e; void w(int x){e=x;} void out(int x){e=x;} int veil(int x){return x;} int id(int x){return x;} int set(int x,int*p){*p=x;return x;}
extern long put(const char *s, long n);
static char line_[4096]; static int len_;
static void say_(const char *s) { while (*s) line_[len_++] = *s++; }
static void num_(int v) { char d[12]; int m = 0; unsigned u = v; if (v < 0) u = -u; do d[m++] = '0' + u % 10; while (u /= 10); line_[len_++] = ' '; if (v < 0) line_[len_++] = '-'; while (m) line_[len_++] = d[--m]; }
int w0(int,int);
int w100(int,int);
int w200(int,int);
int w382(int,int);
int w688(int,int);
int w1143(int,int);
int w1532(int,int);
int w1596(int,int);
int w1632(int,int);
int w1760(int,int);
int w1907(int,int);
int w2044(int,int);
int w2260(int,int);
int w2360(int,int);
int w2460(int,int);
int w2604(int,int);
int w2672(int,int);
int w2704(int,int);
int w2804(int,int);
int w2948(int,int);
int w3056(int,int);
int w3344(int,int);
int w3437(int,int);
int w3768(int,int);
int w4197(int,int);
int w4957(int,int);
int w5396(int,int);
int w5718(int,int);
int w6056(int,int);
int w6156(int,int);
int w6480(int,int);
int w6692(int,int);
int w6728(int,int);
int w6764(int,int);
int w6800(int,int);
int w6864(int,int);
int w6865(int,int);
int w6866(int,int);
int w6867(int,int);
int w6868(int,int);
static const struct{const char*n;int(*f)(int,int);}T[]={
{"w0",w0},
{"w100",w100},
{"w200",w200},
{"w382",w382},
{"w688",w688},
{"w1143",w1143},
{"w1532",w1532},
{"w1596",w1596},
{"w1632",w1632},
{"w1760",w1760},
{"w1907",w1907},
{"w2044",w2044},
{"w2260",w2260},
{"w2360",w2360},
{"w2460",w2460},
{"w2604",w2604},
{"w2672",w2672},
{"w2704",w2704},
{"w2804",w2804},
{"w2948",w2948},
{"w3056",w3056},
{"w3344",w3344},
{"w3437",w3437},
{"w3768",w3768},
{"w4197",w4197},
{"w4957",w4957},
{"w5396",w5396},
{"w5718",w5718},
{"w6056",w6056},
{"w6156",w6156},
{"w6480",w6480},
{"w6692",w6692},
{"w6728",w6728},
{"w6764",w6764},
{"w6800",w6800},
{"w6864",w6864},
{"w6865",w6865},
{"w6866",w6866},
{"w6867",w6867},
{"w6868",w6868},
};
int run(long*sp){for(unsigned i=0;i<sizeof T/sizeof*T;i++){say_(T[i].n);say_(":");put(line_,len_);len_=0;for(int n=0;n<3;n++)for(int k=0;k<4;k++)num_(T[i].f(n,k));say_("\n");put(line_,len_);len_=0;}return 0;}
