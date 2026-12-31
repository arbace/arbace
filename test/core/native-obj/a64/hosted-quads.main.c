/* Our own writing: the caller of a64/hosted-quads.c. */
#include <stdio.h>
#include <math.h>
#include <stdarg.h>
typedef long double L; struct q2 { L a, b; }; struct mix { int i; L q; }; struct hd { double x; }; struct hf3 { float a, b, c; };
struct big { long a[5]; }; struct di { double d; int i; };
L arith(L,L); int cmp(L,L); L fromi(int,unsigned,long,unsigned long,__int128,unsigned __int128); int toi(L); unsigned tou(L); long tol(L); unsigned long toul(L); short tos(L); _Bool tob(L); __int128 toti(L);
float tof(L); double tod(L); L ofd(double); L off(float); L neg(L); L pick(int,L,L); struct q2 q2swap(struct q2); struct mix mixer(struct mix,L);
L stack(int a, L b, L c, L d, L e, L f, L g, L h, L i, char p, L j, struct q2 k, double l); L cstack(L); int icall(L,int(*)(L,int),int); void vcall(L,void(*)(L)); double dcall(L,double(*)(L,double));
L sum(const char*,...); L sum2(int,double,...); L csum(void);
int fi(L x,int n){return x*n;} void fv(L x){printf("fv %Lg\n",x);} double fd(L x,double y){return x*y;}
unsigned char d_uc(double); signed char d_sc(double); unsigned short d_us(double); short d_ss(float); unsigned d_ui(double); int d_si(double); unsigned long d_ul(double); long d_sl(double); unsigned long f_ul(float); float fl(long); float ful(unsigned long);
long double from_static(int); extern double narrowed, single;
int main(void) {
  for (int i = 0; i < 13; i++) printf("%La\n", from_static(i)); printf("%a %a\n", narrowed, single);
 volatile double e[] = { 200.9, 300, -7.9, 1e9, 4e9, 1.5e19, 1e30, -1e30, NAN, INFINITY };
 for (int i = 0; i < 10; i++) printf("%d %d %d %d %u %d %lu %ld %lu\n", d_uc(e[i]), d_sc(e[i]), d_us(e[i]), d_ss(e[i]), d_ui(e[i]), d_si(e[i]), d_ul(e[i]), d_sl(e[i]), f_ul(e[i]));
 printf("%.10g %.10g\n", fl(16777217), ful(0xffffff7fffffffffu));
 printf("%.33Lg\n",arith(3.7L,1.2L)); L v[]={1,2,-1,0,-0.0L,NAN,INFINITY}; for(int i=0;i<7;i++)for(int j=0;j<7;j++)printf("%d ",cmp(v[i],v[j])); puts("");
 printf("%.33Lg\n",fromi(-5,4000000000u,-7,18000000000000000000ul,(__int128)-1<<100,(unsigned __int128)3<<126));
 L t[]={0,1.9L,-1.9L,1e9L,4e9L,1.8e19L,-3e4L,0.25L}; for(int i=0;i<8;i++)printf("%d %u %ld %lu %d %d %lld | ",toi(t[i]),tou(t[i]),tol(t[i]),toul(t[i]),tos(t[i]),tob(t[i]),(long long)toti(t[i])); puts("");
 printf("%a %a %La %La %La %Lg %Lg\n",tof(0.1L),tod(0.1L),ofd(0.1),off(0.1f),neg(-0.0L),pick(1,2,3),pick(0,2,3)); printf("%La %a\n",neg(0.0L),tof(1+0x1p-24L+0x1p-60L));
 struct q2 q={1,2}; q=q2swap(q); struct mix m={3,4}; m=mixer(m,2.5L); printf("%Lg %Lg %d %Lg\n",q.a,q.b,m.i,m.q);
 struct q2 k={1,2}; printf("%Lg %Lg\n",stack(1,2,3,4,5,6,7,8,9,10,11,k,3),cstack(1.5L)); printf("%d %g\n",icall(2.5L,fi,4),dcall(1.5L,fd)); vcall(1.25L,fv);
  struct hf3 h = { 1, 2, 3 }; struct hd H = { 4 }; struct q2 Q = { 5, 6 }; struct di D = { 9, 10 }; struct big b = { { 11, 0, 0, 0, 12 } };
 printf("%Lg\n",csum()); printf("%Lg\n",sum("idqhHQmDbxlixddddqhHiilldD", 1, 2.0, 3.0L, h, H, Q, m, D, b, (__int128)13, 14L, 15, (__int128)16, 1.5, 2.5, 3.5, 4.5, 5.5L, h, H, 17, 18, 19L, 20L, 21.5, D));
 printf("%Lg %Lg\n",sum("hhhh",h,h,h,h),sum("ddddddddd",1.,2.,3.,4.,5.,6.,7.,8.,9.)); printf("%Lg\n",sum2(10,.5,1.,2,3.,4,5.,6,7.,8,9.,10,11.,12,13.,14,15.,16,17.,18,19.,20));  return 0;
}
