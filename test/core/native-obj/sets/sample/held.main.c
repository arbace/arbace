/* Written by sets.py sample: the other side of held.c. */
int e; void w(int x){e=x;} void out(int x){e=x;} int id(int x){return x;} int set(int x,int*p){*p=x;return x;}
extern long put(const char *s, long n);
static char line_[4096]; static int len_;
static void say_(const char *s) { while (*s) line_[len_++] = *s++; }
static void num_(int v) { char d[12]; int m = 0; unsigned u = v; if (v < 0) u = -u; do d[m++] = '0' + u % 10; while (u /= 10); line_[len_++] = ' '; if (v < 0) line_[len_++] = '-'; while (m) line_[len_++] = d[--m]; }
int h0(int,int);
int h60(int,int);
int h128(int,int);
int h380(int,int);
int h632(int,int);
int h885(int,int);
int h1137(int,int);
int h1390(int,int);
int h1642(int,int);
int h1894(int,int);
int h2147(int,int);
int h2399(int,int);
int h2652(int,int);
int h2904(int,int);
int h3156(int,int);
int h3409(int,int);
int h3661(int,int);
int h3914(int,int);
int h4166(int,int);
int h4418(int,int);
int h4671(int,int);
int h4923(int,int);
int h5175(int,int);
int h5428(int,int);
int h5680(int,int);
int h5933(int,int);
int h6185(int,int);
int h6437(int,int);
int h6690(int,int);
int h6942(int,int);
int h7195(int,int);
int h7447(int,int);
int h7699(int,int);
int h7952(int,int);
int h8204(int,int);
int h8457(int,int);
int h8709(int,int);
int h8961(int,int);
int h9088(int,int);
int h9089(int,int);
static const struct{const char*n;int(*f)(int,int);}T[]={
{"h0",h0},
{"h60",h60},
{"h128",h128},
{"h380",h380},
{"h632",h632},
{"h885",h885},
{"h1137",h1137},
{"h1390",h1390},
{"h1642",h1642},
{"h1894",h1894},
{"h2147",h2147},
{"h2399",h2399},
{"h2652",h2652},
{"h2904",h2904},
{"h3156",h3156},
{"h3409",h3409},
{"h3661",h3661},
{"h3914",h3914},
{"h4166",h4166},
{"h4418",h4418},
{"h4671",h4671},
{"h4923",h4923},
{"h5175",h5175},
{"h5428",h5428},
{"h5680",h5680},
{"h5933",h5933},
{"h6185",h6185},
{"h6437",h6437},
{"h6690",h6690},
{"h6942",h6942},
{"h7195",h7195},
{"h7447",h7447},
{"h7699",h7699},
{"h7952",h7952},
{"h8204",h8204},
{"h8457",h8457},
{"h8709",h8709},
{"h8961",h8961},
{"h9088",h9088},
{"h9089",h9089},
};
int run(long*sp){for(unsigned i=0;i<sizeof T/sizeof*T;i++){say_(T[i].n);say_(":");put(line_,len_);len_=0;for(int n=0;n<3;n++)for(int k=0;k<4;k++)num_(T[i].f(n,k));say_("\n");put(line_,len_);len_=0;}return 0;}
