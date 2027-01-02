/* Written by sets.py sample: the other side of edges.c. */
void w(int x){(void)x;}
extern long put(const char *s, long n);
static char line_[4096]; static int len_;
static void say_(const char *s) { while (*s) line_[len_++] = *s++; }
static void num_(int v) { char d[12]; int m = 0; unsigned u = v; if (v < 0) u = -u; do d[m++] = '0' + u % 10; while (u /= 10); line_[len_++] = ' '; if (v < 0) line_[len_++] = '-'; while (m) line_[len_++] = d[--m]; }
enum{N=54};static const long E[N]={0l,1l,2l,3l,4l,5l,6l,7l,8l,10l,11l,15l,16l,31l,32l,-1l,-2l,-5l,-16l,-17l,126l,127l,128l,129l,254l,255l,256l,-128l,-129l,32766l,32767l,32768l,32769l,65535l,65536l,-32768l,-32769l,2147483646l,2147483647l,2147483648l,2147483649l,4294967294l,4294967295l,4294967296l,-2147483647l,-2147483648l,-2147483649l,549755813887l,549755813888l,1099511627775l,9223372036854775806l,9223372036854775807l,(-0x7fffffffffffffffl-1),-9223372036854775807l};
int c0(long,long);
int c99(long,long);
int c297(long,long);
int c494(long,long);
int c692(long,long);
int c890(long,long);
int c1087(long,long);
int c1285(long,long);
int c1482(long,long);
int c1680(long,long);
int c1878(long,long);
int c2075(long,long);
int c2273(long,long);
int c2470(long,long);
int c2668(long,long);
int c2865(long,long);
int c3063(long,long);
int c3261(long,long);
int c3458(long,long);
int c3656(long,long);
int c3853(long,long);
int c4051(long,long);
int c4249(long,long);
int c4446(long,long);
int c4644(long,long);
int c4841(long,long);
int c5039(long,long);
int c5236(long,long);
int c5434(long,long);
int c5632(long,long);
int c5829(long,long);
int c6027(long,long);
int c6224(long,long);
int c6422(long,long);
int c6620(long,long);
int c6817(long,long);
int c7015(long,long);
int c7114(long,long);
int c7115(long,long);
int c7116(long,long);
static const struct{const char*n;int(*f)(long,long);}T[]={
{"c0",c0},
{"c99",c99},
{"c297",c297},
{"c494",c494},
{"c692",c692},
{"c890",c890},
{"c1087",c1087},
{"c1285",c1285},
{"c1482",c1482},
{"c1680",c1680},
{"c1878",c1878},
{"c2075",c2075},
{"c2273",c2273},
{"c2470",c2470},
{"c2668",c2668},
{"c2865",c2865},
{"c3063",c3063},
{"c3261",c3261},
{"c3458",c3458},
{"c3656",c3656},
{"c3853",c3853},
{"c4051",c4051},
{"c4249",c4249},
{"c4446",c4446},
{"c4644",c4644},
{"c4841",c4841},
{"c5039",c5039},
{"c5236",c5236},
{"c5434",c5434},
{"c5632",c5632},
{"c5829",c5829},
{"c6027",c6027},
{"c6224",c6224},
{"c6422",c6422},
{"c6620",c6620},
{"c6817",c6817},
{"c7015",c7015},
{"c7114",c7114},
{"c7115",c7115},
{"c7116",c7116},
};
int run(long*sp){for(unsigned i=0;i<sizeof T/sizeof*T;i++){say_(T[i].n);say_(":");put(line_,len_);len_=0;for(int n=0;n<N;n++){long a=E[n];num_(T[i].f(a,a));num_(T[i].f(a,(long)((unsigned long)a+1)));num_(T[i].f(a,E[(n*7+3)%N]));}say_("\n");put(line_,len_);len_=0;}return 0;}
