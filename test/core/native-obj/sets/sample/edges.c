/* Written by sets.py sample: 40 functions of the set `edges` (README.md). */
enum U{U0,U5=5,U9=9};enum N{N1=-1,N5=5};struct F{signed char f0;unsigned char f1;char f2;short f3;unsigned short f4;int f5;unsigned f6;long f7;unsigned long f8;_Bool f9;int f10:5;unsigned f11:5;unsigned f12:31;long f13:40;unsigned long f14:40;enum U f15;enum N f16;};struct F gf;signed char g0;unsigned char g1;char g2;short g3;unsigned short g4;int g5;unsigned g6;long g7;unsigned long g8;_Bool g9;enum U g15;enum N g16;
/* c0: signed char x: if(0<x)return 1;return 2; */
int c0(long a,long b){signed char x=(signed char)a;if(0<x)return 1;return 2;}
/* c99: signed char x: if(!(x>=0x7fffffffffffffff))return 1;return 2; */
int c99(long a,long b){gf.f0=(signed char)a;if(!(gf.f0>=0x7fffffffffffffff))return 1;return 2;}
/* c297: char x: if((x>=0x80000000)&&b!=77)return 1;return 2; */
int c297(long a,long b){g2=(char)a;if((g2>=0x80000000)&&b!=77)return 1;return 2;}
/* c494: unsigned short x: int r=x>1;return r+1; */
int c494(long a,long b){gf.f4=(unsigned short)a;int r=gf.f4>1;return r+1;}
/* c692: int x: if(!(0x100000000u>x))return 1;return 2; */
int c692(long a,long b){g5=(int)a;if(!(0x100000000u>g5))return 1;return 2;}
/* c890: long x: int r=5;if(x>0x7fl)r=6;return r; */
int c890(long a,long b){long x=(long)a;int r=5;if(x>0x7fl)r=6;return r;}
/* c1087: _Bool x: if(!(0x7f<=x))return 1;return 2; */
int c1087(long a,long b){g9=(_Bool)a;if(!(0x7f<=g9))return 1;return 2;}
/* c1285: int:5 x: if(!(x<=0x8000000000000000ul))return 1;return 2; */
int c1285(long a,long b){gf.f10=a;if(!(gf.f10<=0x8000000000000000ul))return 1;return 2;}
/* c1482: unsigned:31 x: return 0xffffffff<x; */
int c1482(long a,long b){gf.f12=a;return 0xffffffff<gf.f12;}
/* c1680: unsigned long:40 x: return 5u<x?3:4; */
int c1680(long a,long b){gf.f14=a;return 5u<gf.f14?3:4;}
/* c1878: enum U x: if(x<0x8000000000000000)return 1;return 2; */
int c1878(long a,long b){enum U v=(enum U)a,*p=&v;if((*p)<0x8000000000000000)return 1;return 2;}
/* c2075: signed char x: if(x<=0x7f)return x!=0;return 2+(x!=0); */
int c2075(long a,long b){signed char x=(signed char)a;if(x<=0x7f)return x!=0;return 2+(x!=0);}
/* c2273: unsigned char x: if(x>1){if(x>=1)return 1;return 2;}if(x>=1)return 3;return 4; */
int c2273(long a,long b){unsigned char v=(unsigned char)a,*p=&v;if((*p)>1){if((*p)>=1)return 1;return 2;}if((*p)>=1)return 3;return 4;}
/* c2470: char x: if(!(x>=1))return 5;if(x<0)return 1;return 2; */
int c2470(long a,long b){char x=(char)a;if(!(x>=1))return 5;if(x<0)return 1;return 2;}
/* c2668: short x: if(x>=(-0x8000)){if((unsigned)x==(-0x8000))return 1;return 2;}return (int)x==(-0x8000)?3:4; */
int c2668(long a,long b){short v=(short)a,*p=&v;if((*p)>=(-0x8000)){if((unsigned)(*p)==(-0x8000))return 1;return 2;}return (int)(*p)==(-0x8000)?3:4;}
/* c2865: unsigned short x: if(x==0){if((unsigned char)x<=0x10000)return 1;return 2;}return (long)x<=0x10000?3:4; */
int c2865(long a,long b){unsigned short x=(unsigned short)a;if(x==0){if((unsigned char)x<=0x10000)return 1;return 2;}return (long)x<=0x10000?3:4;}
/* c3063: int x: if(x==5)return 5!=x;return 2+(5!=x); */
int c3063(long a,long b){int v=(int)a,*p=&v;if((*p)==5)return 5!=(*p);return 2+(5!=(*p));}
/* c3261: unsigned x, a parameter: if(x!=5){if(6>=x)return 1;return 2;}if(6>=x)return 3;return 4; */
static __attribute__((noinline)) int c3261_(unsigned x,long b){if(x!=5){if(6>=x)return 1;return 2;}if(6>=x)return 3;return 4;} int c3261(long a,long b){return c3261_((unsigned)a,b);}
/* c3458: unsigned long x: if(x<5)return x<5;return 2+(x<5); */
int c3458(long a,long b){unsigned long v=(unsigned long)a,*p=&v;if((*p)<5)return (*p)<5;return 2+((*p)<5);}
/* c3656: _Bool x, a parameter: if(x<1){if(x==2)return 1;return 2;}if(x==2)return 3;return 4; */
static __attribute__((noinline)) int c3656_(_Bool x,long b){if(x<1){if(x==2)return 1;return 2;}if(x==2)return 3;return 4;} int c3656(long a,long b){return c3656_((_Bool)a,b);}
/* c3853: int:5 x: if(!(x<=15))return 5;if(x<=15)return 1;return 2; */
int c3853(long a,long b){struct F q={0};q.f10=a;if(!(q.f10<=15))return 5;if(q.f10<=15)return 1;return 2;}
/* c4051: unsigned:5 x: if(x<=0){if((unsigned)x!=1)return 1;return 2;}return (int)x!=1?3:4; */
int c4051(long a,long b){struct F q={0};q.f11=a;if(q.f11<=0){if((unsigned)q.f11!=1)return 1;return 2;}return (int)q.f11!=1?3:4;}
/* c4249: unsigned:31 x: if(x>0xff&&x>0xfe)return 1;return 2; */
int c4249(long a,long b){gf.f12=a;if(gf.f12>0xff&&gf.f12>0xfe)return 1;return 2;}
/* c4446: long:40 x: if(x>=(-0x8000000000))return (-0x7fffffffff)<x;return 2+((-0x7fffffffff)<x); */
int c4446(long a,long b){struct F q={0};q.f13=a;if(q.f13>=(-0x8000000000))return (-0x7fffffffff)<q.f13;return 2+((-0x7fffffffff)<q.f13);}
/* c4644: unsigned long:40 x: return (x>=0x80000000)?(0x7fffffff>=x)?1:2:(0x7fffffff>=x)?3:4; */
int c4644(long a,long b){gf.f14=a;return (gf.f14>=0x80000000)?(0x7fffffff>=gf.f14)?1:2:(0x7fffffff>=gf.f14)?3:4;}
/* c4841: enum U x, a parameter: if(!(x==5))return 5;if(x<=6)return 1;return 2; */
static __attribute__((noinline)) int c4841_(enum U x,long b){if(!(x==5))return 5;if(x<=6)return 1;return 2;} int c4841(long a,long b){return c4841_((enum U)a,b);}
/* c5039: enum N x: if((x==0x8000000000000000)&&!(x==0x7fffffffffffffff))return 1;if((x==0x7fffffffffffffff)||!(x==0x8000000000000000))return 2;return 3; */
int c5039(long a,long b){gf.f16=(enum N)a;if((gf.f16==0x8000000000000000)&&!(gf.f16==0x7fffffffffffffff))return 1;if((gf.f16==0x7fffffffffffffff)||!(gf.f16==0x8000000000000000))return 2;return 3;}
/* c5236: char x, a parameter: return (unsigned char)(x-1l)<1; */
static __attribute__((noinline)) int c5236_(char x,long b){return (unsigned char)(x-1l)<1;} int c5236(long a,long b){return c5236_((char)a,b);}
/* c5434: unsigned short x: while(x+255>1)return 1;return 2; */
int c5434(long a,long b){gf.f4=(unsigned short)a;while(gf.f4+255>1)return 1;return 2;}
/* c5632: long x: return (unsigned long)x-255<=128?3:4; */
int c5632(long a,long b){g7=(long)a;return (unsigned long)g7-255<=128?3:4;}
/* c5829: int:5 x: while(x+5>3)return 1;return 2; */
int c5829(long a,long b){gf.f10=a;while(gf.f10+5>3)return 1;return 2;}
/* c6027: unsigned:31 x: return (x&7)>5?3:4; */
int c6027(long a,long b){gf.f12=a;return (gf.f12&7)>5?3:4;}
/* c6224: enum U x: while(x-255<3)return 1;return 2; */
int c6224(long a,long b){gf.f15=(enum U)a;while(gf.f15-255<3)return 1;return 2;}
/* c6422: unsigned long x: if(x>5){switch(x){case 0 ... 1:return 1;case 5:return 2;default:return 20;}}switch(x){case 0 ... 1:return 30+1;case 5:return 30+2;default:return 40;} */
int c6422(long a,long b){g8=(unsigned long)a;if(g8>5){switch(g8){case 0 ... 1:return 1;case 5:return 2;default:return 20;}}switch(g8){case 0 ... 1:return 30+1;case 5:return 30+2;default:return 40;}}
/* c6620: char x, unsigned long y: unsigned long y=(unsigned long)b;if(x==y)return 1;return 2; */
int c6620(long a,long b){char x=(char)a;unsigned long y=(unsigned long)b;if(x==y)return 1;return 2;}
/* c6817: unsigned long x, unsigned short y: unsigned short y=(unsigned short)b;if(x<y){if(x!=y)return 1;return 2;}if(y!=x)return 3;return 4; */
int c6817(long a,long b){g8=(unsigned long)a;unsigned short y=(unsigned short)b;if(g8<y){if(g8!=y)return 1;return 2;}if(y!=g8)return 3;return 4;}
/* c7015: unsigned long:40 x, unsigned char y: unsigned char y=(unsigned char)b;if(x>=y){if(x>y)return 1;return 2;}if(y>x)return 3;return 4; */
int c7015(long a,long b){gf.f14=a;unsigned char y=(unsigned char)b;if(gf.f14>=y){if(gf.f14>y)return 1;return 2;}if(y>gf.f14)return 3;return 4;}
/* c7114: as found: unsigned u=a;if(u>5)return 1;return 2; */
int c7114(long a,long b){unsigned u=a;if(u>5)return 1;return 2;}
/* c7115: as found: unsigned u=a;if(u>5&&u<10)return 1;return 2; */
int c7115(long a,long b){unsigned u=a;if(u>5&&u<10)return 1;return 2;}
/* c7116: as found: unsigned u=a;if(u>5){if(u<3)return 1;return 2;}return 3; */
int c7116(long a,long b){unsigned u=a;if(u>5){if(u<3)return 1;return 2;}return 3;}
