/* Written by sets.py sample: the other side of shadow.c. */
int e; int k; void w(int x){e=x;} void out(int x){e=x;} int id(int x){return x;} int hit(int x){return x+10;} int set(int x,int*p){*p=x;return x;}
extern long put(const char *s, long n);
static char line_[4096]; static int len_;
static void say_(const char *s) { while (*s) line_[len_++] = *s++; }
static void num_(int v) { char d[12]; int m = 0; unsigned u = v; if (v < 0) u = -u; do d[m++] = '0' + u % 10; while (u /= 10); line_[len_++] = ' '; if (v < 0) line_[len_++] = '-'; while (m) line_[len_++] = d[--m]; }
int s28(int,int);
int s84(int,int);
int s140(int,int);
int s161(int,int);
int s424(int,int);
int s480(int,int);
int s596(int,int);
int s798(int,int);
int s1092(int,int);
int s1116(int,int);
int s1432(int,int);
int s1435(int,int);
int s1596(int,int);
int s1753(int,int);
int s1936(int,int);
int s2072(int,int);
int s2116(int,int);
int s2390(int,int);
int s2548(int,int);
int s2660(int,int);
int s2710(int,int);
int s3027(int,int);
int s3052(int,int);
int s3164(int,int);
int s3346(int,int);
int s3664(int,int);
int s3981(int,int);
int s4124(int,int);
int s4300(int,int);
int s4617(int,int);
int s4935(int,int);
int s5124(int,int);
int s5253(int,int);
int s5464(int,int);
int s5571(int,int);
int s5889(int,int);
int s6048(int,int);
int s6049(int,int);
int s6050(int,int);
int s6051(int,int);
static const struct{const char*n;int(*f)(int,int);}T[]={
{"s28",s28},
{"s84",s84},
{"s140",s140},
{"s161",s161},
{"s424",s424},
{"s480",s480},
{"s596",s596},
{"s798",s798},
{"s1092",s1092},
{"s1116",s1116},
{"s1432",s1432},
{"s1435",s1435},
{"s1596",s1596},
{"s1753",s1753},
{"s1936",s1936},
{"s2072",s2072},
{"s2116",s2116},
{"s2390",s2390},
{"s2548",s2548},
{"s2660",s2660},
{"s2710",s2710},
{"s3027",s3027},
{"s3052",s3052},
{"s3164",s3164},
{"s3346",s3346},
{"s3664",s3664},
{"s3981",s3981},
{"s4124",s4124},
{"s4300",s4300},
{"s4617",s4617},
{"s4935",s4935},
{"s5124",s5124},
{"s5253",s5253},
{"s5464",s5464},
{"s5571",s5571},
{"s5889",s5889},
{"s6048",s6048},
{"s6049",s6049},
{"s6050",s6050},
{"s6051",s6051},
};
int run(long*sp){for(unsigned i=0;i<sizeof T/sizeof*T;i++){say_(T[i].n);say_(":");put(line_,len_);len_=0;for(int n=0;n<3;n++)for(int k=0;k<4;k++)num_(T[i].f(n,k));say_("\n");put(line_,len_);len_=0;}return 0;}
