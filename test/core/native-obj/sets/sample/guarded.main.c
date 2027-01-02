/* Written by sets.py sample: the other side of guarded.c. */
void w(int x){(void)x;}int hit(int x){return x+10;}
extern long put(const char *s, long n);
static char line_[4096]; static int len_;
static void say_(const char *s) { while (*s) line_[len_++] = *s++; }
static void num_(int v) { char d[12]; int m = 0; unsigned u = v; if (v < 0) u = -u; do d[m++] = '0' + u % 10; while (u /= 10); line_[len_++] = ' '; if (v < 0) line_[len_++] = '-'; while (m) line_[len_++] = d[--m]; }
enum{N=54};static const long E[N]={0l,1l,2l,3l,4l,5l,6l,7l,8l,10l,11l,15l,16l,31l,32l,-1l,-2l,-5l,-16l,-17l,126l,127l,128l,129l,254l,255l,256l,-128l,-129l,32766l,32767l,32768l,32769l,65535l,65536l,-32768l,-32769l,2147483646l,2147483647l,2147483648l,2147483649l,4294967294l,4294967295l,4294967296l,-2147483647l,-2147483648l,-2147483649l,549755813887l,549755813888l,1099511627775l,9223372036854775806l,9223372036854775807l,(-0x7fffffffffffffffl-1),-9223372036854775807l};
int d152(long,long);
int d458(long,long);
int d764(long,long);
int d1069(long,long);
int d1375(long,long);
int d1681(long,long);
int d1881(long,long);
int d1885(long,long);
int d1988(long,long);
int d2229(long,long);
int d2273(long,long);
int d2277(long,long);
int d2297(long,long);
int d2365(long,long);
int d2604(long,long);
int d2909(long,long);
int d2941(long,long);
int d2945(long,long);
int d3217(long,long);
int d3517(long,long);
int d3521(long,long);
int d3525(long,long);
int d3831(long,long);
int d4136(long,long);
int d4285(long,long);
int d4289(long,long);
int d4444(long,long);
int d4750(long,long);
int d5055(long,long);
int d5361(long,long);
int d5667(long,long);
int d5972(long,long);
int d6161(long,long);
int d6279(long,long);
int d6585(long,long);
int d6738(long,long);
int d6739(long,long);
int d6740(long,long);
int d6741(long,long);
int d6742(long,long);
static const struct{const char*n;int(*f)(long,long);}T[]={
{"d152",d152},
{"d458",d458},
{"d764",d764},
{"d1069",d1069},
{"d1375",d1375},
{"d1681",d1681},
{"d1881",d1881},
{"d1885",d1885},
{"d1988",d1988},
{"d2229",d2229},
{"d2273",d2273},
{"d2277",d2277},
{"d2297",d2297},
{"d2365",d2365},
{"d2604",d2604},
{"d2909",d2909},
{"d2941",d2941},
{"d2945",d2945},
{"d3217",d3217},
{"d3517",d3517},
{"d3521",d3521},
{"d3525",d3525},
{"d3831",d3831},
{"d4136",d4136},
{"d4285",d4285},
{"d4289",d4289},
{"d4444",d4444},
{"d4750",d4750},
{"d5055",d5055},
{"d5361",d5361},
{"d5667",d5667},
{"d5972",d5972},
{"d6161",d6161},
{"d6279",d6279},
{"d6585",d6585},
{"d6738",d6738},
{"d6739",d6739},
{"d6740",d6740},
{"d6741",d6741},
{"d6742",d6742},
};
int run(long*sp){for(unsigned i=0;i<sizeof T/sizeof*T;i++){say_(T[i].n);say_(":");put(line_,len_);len_=0;for(int n=0;n<N;n++){long a=E[n];num_(T[i].f(a,a));num_(T[i].f(a,(long)((unsigned long)a+1)));num_(T[i].f(a,E[(n*7+3)%N]));}say_("\n");put(line_,len_);len_=0;}return 0;}
