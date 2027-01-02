/* Written by sets.py sample: 40 functions of the set `guarded` (README.md). */
enum U{U0,U5=5,U9=9};enum N{N1=-1,N5=5};struct F{signed char f0;unsigned char f1;char f2;short f3;unsigned short f4;int f5;unsigned f6;long f7;unsigned long f8;_Bool f9;int f10:5;unsigned f11:5;unsigned f12:31;long f13:40;unsigned long f14:40;enum U f15;enum N f16;};struct F gf;signed char g0;unsigned char g1;char g2;short g3;unsigned short g4;int g5;unsigned g6;long g7;unsigned long g8;_Bool g9;enum U g15;enum N g16;static inline __attribute__((always_inline)) signed char cv_sc(signed char y){return y;}static inline __attribute__((always_inline)) int gt_sc(signed char y,long c){return y>c;}static inline __attribute__((always_inline)) int lt_sc(signed char y,long c){return c>y;}static inline __attribute__((always_inline)) int in_sc(signed char y,signed char l,signed char h){if(y<l)return 0;if(y>h)return 0;return 1;}static inline __attribute__((always_inline)) unsigned char cv_uc(unsigned char y){return y;}static inline __attribute__((always_inline)) int gt_uc(unsigned char y,long c){return y>c;}static inline __attribute__((always_inline)) int lt_uc(unsigned char y,long c){return c>y;}static inline __attribute__((always_inline)) int in_uc(unsigned char y,unsigned char l,unsigned char h){if(y<l)return 0;if(y>h)return 0;return 1;}static inline __attribute__((always_inline)) short cv_ss(short y){return y;}static inline __attribute__((always_inline)) int gt_ss(short y,long c){return y>c;}static inline __attribute__((always_inline)) int lt_ss(short y,long c){return c>y;}static inline __attribute__((always_inline)) int in_ss(short y,short l,short h){if(y<l)return 0;if(y>h)return 0;return 1;}static inline __attribute__((always_inline)) unsigned short cv_us(unsigned short y){return y;}static inline __attribute__((always_inline)) int gt_us(unsigned short y,long c){return y>c;}static inline __attribute__((always_inline)) int lt_us(unsigned short y,long c){return c>y;}static inline __attribute__((always_inline)) int in_us(unsigned short y,unsigned short l,unsigned short h){if(y<l)return 0;if(y>h)return 0;return 1;}static inline __attribute__((always_inline)) int cv_si(int y){return y;}static inline __attribute__((always_inline)) int gt_si(int y,long c){return y>c;}static inline __attribute__((always_inline)) int lt_si(int y,long c){return c>y;}static inline __attribute__((always_inline)) int in_si(int y,int l,int h){if(y<l)return 0;if(y>h)return 0;return 1;}static inline __attribute__((always_inline)) unsigned cv_ui(unsigned y){return y;}static inline __attribute__((always_inline)) int gt_ui(unsigned y,long c){return y>c;}static inline __attribute__((always_inline)) int lt_ui(unsigned y,long c){return c>y;}static inline __attribute__((always_inline)) int in_ui(unsigned y,unsigned l,unsigned h){if(y<l)return 0;if(y>h)return 0;return 1;}static inline __attribute__((always_inline)) long cv_sl(long y){return y;}static inline __attribute__((always_inline)) int gt_sl(long y,long c){return y>c;}static inline __attribute__((always_inline)) int lt_sl(long y,long c){return c>y;}static inline __attribute__((always_inline)) int in_sl(long y,long l,long h){if(y<l)return 0;if(y>h)return 0;return 1;}static inline __attribute__((always_inline)) unsigned long cv_ul(unsigned long y){return y;}static inline __attribute__((always_inline)) int gt_ul(unsigned long y,long c){return y>c;}static inline __attribute__((always_inline)) int lt_ul(unsigned long y,long c){return c>y;}static inline __attribute__((always_inline)) int in_ul(unsigned long y,unsigned long l,unsigned long h){if(y<l)return 0;if(y>h)return 0;return 1;}static inline __attribute__((always_inline)) _Bool cv_bo(_Bool y){return y;}static inline __attribute__((always_inline)) int gt_bo(_Bool y,long c){return y>c;}static inline __attribute__((always_inline)) int lt_bo(_Bool y,long c){return c>y;}static inline __attribute__((always_inline)) int in_bo(_Bool y,_Bool l,_Bool h){if(y<l)return 0;if(y>h)return 0;return 1;}extern int hit(int);
/* d152: unsigned char x, an inlined function's: if(({unsigned long y=x;y;})<=0x80)return 5;if(x>1u)return 1;return 2; */
static inline __attribute__((always_inline)) int d152_(unsigned char x,long b){if(({unsigned long y=x;y;})<=0x80)return 5;if(x>1u)return 1;return 2;} int d152(long a,long b){return d152_((unsigned char)a,b);}
/* d458: unsigned short x: while(x<=5){if((unsigned long)x>1u)return 1;return 2;}return (unsigned long)x>1u; */
int d458(long a,long b){unsigned short v=(unsigned short)a,*p=&v;while((*p)<=5){if((unsigned long)(*p)>1u)return 1;return 2;}return (unsigned long)(*p)>1u;}
/* d764: unsigned x, a parameter: if(in_uc(x,0,0x7f)){if(x!=0xff)return 1;return 2;}if(x!=0xff)return 3;return 4; */
static __attribute__((noinline)) int d764_(unsigned x,long b){if(in_uc(x,0,0x7f)){if(x!=0xff)return 1;return 2;}if(x!=0xff)return 3;return 4;} int d764(long a,long b){return d764_((unsigned)a,b);}
/* d1069: _Bool x, an inlined function's: if(0>=x/2)return 5;if(x==0)return 1;return 2; */
static inline __attribute__((always_inline)) int d1069_(_Bool x,long b){if(0>=x/2)return 5;if(x==0)return 1;return 2;} int d1069(long a,long b){return d1069_((_Bool)a,b);}
/* d1375: unsigned:31 x: while(x>=1u){if(({unsigned long y=x;y;})!=0u)return 1;return 2;}return ({unsigned long y=x;y;})!=0u; */
int d1375(long a,long b){struct F q={0};q.f12=a;while(q.f12>=1u){if(({unsigned long y=q.f12;y;})!=0u)return 1;return 2;}return ({unsigned long y=q.f12;y;})!=0u;}
/* d1681: enum U x, a parameter: if(x>0x7fffffff){if(0x80000000>=cv_ss(x)){if(x>0x7fffffff)return 1;return 2;}return 3;}return 4; */
static __attribute__((noinline)) int d1681_(enum U x,long b){if(x>0x7fffffff){if(0x80000000>=cv_ss(x)){if(x>0x7fffffff)return 1;return 2;}return 3;}return 4;} int d1681(long a,long b){return d1681_((enum U)a,b);}
/* d1881: signed char x: if(x>5){if((_Bool)x>=5)return 1;return 2;}return 3; */
int d1881(long a,long b){signed char x=(signed char)a;if(x>5){if((_Bool)x>=5)return 1;return 2;}return 3;}
/* d1885: signed char x: int r=0;if(x>=0x7f){if(!((_Bool)x<=0x7e))r=hit(1);r+=2;}return r; */
int d1885(long a,long b){signed char x=(signed char)a;int r=0;if(x>=0x7f){if(!((_Bool)x<=0x7e))r=hit(1);r+=2;}return r;}
/* d1988: signed char x: return (x<=1)?(({short y=x;y;})<=0xffu)?1:2:3; */
int d1988(long a,long b){signed char x=(signed char)a;return (x<=1)?(({short y=x;y;})<=0xffu)?1:2:3;}
/* d2229: unsigned char x, an inlined function's: int r=0;if(x>=5){if(!((_Bool)x<=4))r=hit(1);r+=2;}return r; */
static inline __attribute__((always_inline)) int d2229_(unsigned char x,long b){int r=0;if(x>=5){if(!((_Bool)x<=4))r=hit(1);r+=2;}return r;} int d2229(long a,long b){return d2229_((unsigned char)a,b);}
/* d2273: unsigned char x, an inlined function's: if(x>0){if((signed char)x<1)return 1;return 2;}return 3; */
static inline __attribute__((always_inline)) int d2273_(unsigned char x,long b){if(x>0){if((signed char)x<1)return 1;return 2;}return 3;} int d2273(long a,long b){return d2273_((unsigned char)a,b);}
/* d2277: unsigned char x, an inlined function's: int r=0;if(x>=5){if(!((signed char)x<0))r=hit(1);r+=2;}return r; */
static inline __attribute__((always_inline)) int d2277_(unsigned char x,long b){int r=0;if(x>=5){if(!((signed char)x<0))r=hit(1);r+=2;}return r;} int d2277(long a,long b){return d2277_((unsigned char)a,b);}
/* d2297: unsigned char x, an inlined function's: if((signed char)x>0x80000000){if(x<=(-1))return 1;return 2;}return 3; */
static inline __attribute__((always_inline)) int d2297_(unsigned char x,long b){if((signed char)x>0x80000000){if(x<=(-1))return 1;return 2;}return 3;} int d2297(long a,long b){return d2297_((unsigned char)a,b);}
/* d2365: char x: int r=0;if(x>=0xfe){if(!((_Bool)x>=0xfe))r=hit(1);r+=2;}return r; */
int d2365(long a,long b){char x=(char)a;int r=0;if(x>=0xfe){if(!((_Bool)x>=0xfe))r=hit(1);r+=2;}return r;}
/* d2604: short x, a parameter: return (x>=0x80000000)?(({int y=x;y;})<=0xffu)?1:2:3; */
static __attribute__((noinline)) int d2604_(short x,long b){return (x>=0x80000000)?(({int y=x;y;})<=0xffu)?1:2:3;} int d2604(long a,long b){return d2604_((short)a,b);}
/* d2909: unsigned short x, a parameter: int r=0;if((signed char)x<=0){if(!(x<=0xffu))r=hit(1);r+=2;}return r; */
static __attribute__((noinline)) int d2909_(unsigned short x,long b){int r=0;if((signed char)x<=0){if(!(x<=0xffu))r=hit(1);r+=2;}return r;} int d2909(long a,long b){return d2909_((unsigned short)a,b);}
/* d2941: unsigned short x: int r=0;if(x>1){if(!((short)x>=1))r=hit(1);r+=2;}return r; */
int d2941(long a,long b){unsigned short x=(unsigned short)a;int r=0;if(x>1){if(!((short)x>=1))r=hit(1);r+=2;}return r;}
/* d2945: unsigned short x, an inlined function's: if(x>=0xfe){if((short)x<0)return 1;return 2;}return 3; */
static inline __attribute__((always_inline)) int d2945_(unsigned short x,long b){if(x>=0xfe){if((short)x<0)return 1;return 2;}return 3;} int d2945(long a,long b){return d2945_((unsigned short)a,b);}
/* d3217: int x, a parameter: if((short)x>=0xfe){if(x<=0xfd)return 1;return 2;}return 3; */
static __attribute__((noinline)) int d3217_(int x,long b){if((short)x>=0xfe){if(x<=0xfd)return 1;return 2;}return 3;} int d3217(long a,long b){return d3217_((int)a,b);}
/* d3517: unsigned x: int r=0;if(x>0xfe){if(!((int)x<0xfd))r=hit(1);r+=2;}return r; */
int d3517(long a,long b){unsigned x=(unsigned)a;int r=0;if(x>0xfe){if(!((int)x<0xfd))r=hit(1);r+=2;}return r;}
/* d3521: unsigned x, an inlined function's: if(x>=0x80){if((int)x==(-1))return 1;return 2;}return 3; */
static inline __attribute__((always_inline)) int d3521_(unsigned x,long b){if(x>=0x80){if((int)x==(-1))return 1;return 2;}return 3;} int d3521(long a,long b){return d3521_((unsigned)a,b);}
/* d3525: unsigned x, an inlined function's: int r=0;if((int)x!=0xfffffffe){if(!(x<0xffffffff))r=hit(1);r+=2;}return r; */
static inline __attribute__((always_inline)) int d3525_(unsigned x,long b){int r=0;if((int)x!=0xfffffffe){if(!(x<0xffffffff))r=hit(1);r+=2;}return r;} int d3525(long a,long b){return d3525_((unsigned)a,b);}
/* d3831: long x, an inlined function's: return (cv_sc(x)==0x80000000)?3:(x<=0x80000001)?1:2; */
static inline __attribute__((always_inline)) int d3831_(long x,long b){return (cv_sc(x)==0x80000000)?3:(x<=0x80000001)?1:2;} int d3831(long a,long b){return d3831_((long)a,b);}
/* d4136: unsigned long x, a parameter: if(x<=0xfe)return 3;else{if(cv_bo(x)>=0xffu)return 1;return 2;} */
static __attribute__((noinline)) int d4136_(unsigned long x,long b){if(x<=0xfe)return 3;else{if(cv_bo(x)>=0xffu)return 1;return 2;}} int d4136(long a,long b){return d4136_((unsigned long)a,b);}
/* d4285: unsigned long x: int r=0;if(x>0x7f){if(!((long)x>=0))r=hit(1);r+=2;}return r; */
int d4285(long a,long b){unsigned long x=(unsigned long)a;int r=0;if(x>0x7f){if(!((long)x>=0))r=hit(1);r+=2;}return r;}
/* d4289: unsigned long x, an inlined function's: if(x>=0x7f){if((long)x<0)return 1;return 2;}return 3; */
static inline __attribute__((always_inline)) int d4289_(unsigned long x,long b){if(x>=0x7f){if((long)x<0)return 1;return 2;}return 3;} int d4289(long a,long b){return d4289_((unsigned long)a,b);}
/* d4444: unsigned long x, an inlined function's: return (({unsigned y=x;y;})>1)?(x<=(-1))?1:2:3; */
static inline __attribute__((always_inline)) int d4444_(unsigned long x,long b){return (({unsigned y=x;y;})>1)?(x<=(-1))?1:2:3;} int d4444(long a,long b){return d4444_((unsigned long)a,b);}
/* d4750: int:5 x, an inlined function's: if(x!=(-1))return 3;if((unsigned char)x>(-1))return 1;return 2; */
static inline __attribute__((always_inline)) int d4750_(int x,long b){if(x!=(-1))return 3;if((unsigned char)x>(-1))return 1;return 2;} int d4750(long a,long b){struct F q={0};q.f10=a;return d4750_(q.f10,b);}
/* d5055: unsigned:31 x, an inlined function's: return (cv_bo(x)==0)?3:(x<=0xffu)?1:2; */
static inline __attribute__((always_inline)) int d5055_(unsigned x,long b){return (cv_bo(x)==0)?3:(x<=0xffu)?1:2;} int d5055(long a,long b){struct F q={0};q.f12=a;return d5055_(q.f12,b);}
/* d5361: long:40 x: if((signed char)x<0x7ffffffe){if(x<0x7ffffffe)return 1;return 2;}return 3; */
int d5361(long a,long b){gf.f13=a;if((signed char)gf.f13<0x7ffffffe){if(gf.f13<0x7ffffffe)return 1;return 2;}return 3;}
/* d5667: unsigned long:40 x: if(x!=0x80)return 3;else{if(({_Bool y=x;y;})>0x7f)return 1;return 2;} */
int d5667(long a,long b){struct F q={0};q.f14=a;if(q.f14!=0x80)return 3;else{if(({_Bool y=q.f14;y;})>0x7f)return 1;return 2;}}
/* d5972: unsigned long:40 x: return (x<=(-1))?(({unsigned long y=x;y;})<(-2))?1:2:3; */
int d5972(long a,long b){gf.f14=a;return (gf.f14<=(-1))?(({unsigned long y=gf.f14;y;})<(-2))?1:2:3;}
/* d6161: enum U x, an inlined function's: if(x>=1){if((int)x==(-1))return 1;return 2;}return 3; */
static inline __attribute__((always_inline)) int d6161_(enum U x,long b){if(x>=1){if((int)x==(-1))return 1;return 2;}return 3;} int d6161(long a,long b){return d6161_((enum U)a,b);}
/* d6279: enum U x, an inlined function's: return (cv_uc(x)<0xfe)?3:(x==(-1))?1:2; */
static inline __attribute__((always_inline)) int d6279_(enum U x,long b){return (cv_uc(x)<0xfe)?3:(x==(-1))?1:2;} int d6279(long a,long b){return d6279_((enum U)a,b);}
/* d6585: enum N x: if((unsigned char)x==0){if(x<=(-1))return 1;return 2;}return 3; */
int d6585(long a,long b){enum N x=(enum N)a;if((unsigned char)x==0){if(x<=(-1))return 1;return 2;}return 3;}
/* d6738: as found: unsigned u=a;if(u>5){if((int)u>0)return 1;return 2;}return 3; */
int d6738(long a,long b){unsigned u=a;if(u>5){if((int)u>0)return 1;return 2;}return 3;}
/* d6739: as found: unsigned u=a;if(u>5){if((int)u==-2)return 1;return 2;}return 3; */
int d6739(long a,long b){unsigned u=a;if(u>5){if((int)u==-2)return 1;return 2;}return 3;}
/* d6740: as found: unsigned u=a;if(u<=5)return 3;if((int)u>0)return 1;return 2; */
int d6740(long a,long b){unsigned u=a;if(u<=5)return 3;if((int)u>0)return 1;return 2;}
/* d6741: as found: signed char c=a;if(c>255u){if(c>=0)return 1;return 2;}return 3; */
int d6741(long a,long b){signed char c=a;if(c>255u){if(c>=0)return 1;return 2;}return 3;}
/* d6742: as found: (signed char) a > 255u, inlined, an assertion in its arm */
static inline __attribute__((always_inline)) int as_(unsigned char a,long b){int r=0;if((signed char)a>255u){if(!(a>127))r=hit(1);r+=2;}return r;}int d6742(long a,long b){return as_(a,b);}
