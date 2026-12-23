// A C program of floats and what a C library adds to them, for bin/lib/core/mach-real-riscv64 (doc/core/SPEC.md §44.11): printf, strtod, libm, qsort,
// variable arguments, thread-local storage, the rounding modes, conversions out of range, 128-bit products, realloc. It ends with 7.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdint.h>
#include <time.h>
#include <fenv.h>
static _Thread_local int tl = 41; static _Thread_local char tz[40];
static jmp_buf jb;
static int cmp(const void*a,const void*b){double x=*(const double*)a,y=*(const double*)b;return x<y?-1:x>y;}
static double sum(int n,...){va_list a;va_start(a,n);double s=0;while(n--)s+=va_arg(a,double);va_end(a);return s;}
__attribute__((noinline)) static float ff(float a,double b,float c,int i,long l){return a*c+(float)b-(float)i/(float)l;}
__attribute__((noinline)) static void thrower(int k){ if(k) longjmp(jb,k); }
struct hf {double a;float b;}; __attribute__((noinline)) static struct hf mk(double x){struct hf h={x*2,(float)x/3};return h;}
int main(int c,char**v){
 volatile double d[]={0.1,-2.5,1e300,-1e-310,3.0,1.0/3,1e22,123456789.125,-0.0,INFINITY,NAN,2.2250738585072014e-308};
 int n=sizeof d/sizeof*d; tl++; tz[3]=1; printf("%d %d %d\n",tl,tz[2],tz[3]);
 for(int i=0;i<n;i++){ double x=d[i]; printf("%g %.17g %a %e %f|",x,x,x,x,fabs(x)<1e30?x:0.);
  printf("%d %u %ld %lu %d\n",(int)x,(unsigned)x,(long)x,(unsigned long)x,(int)(float)x); }
 for(int i=0;i<n;i++){ double x=d[i]; printf("%.15g %.15g %.15g %.15g %.15g %.15g %.15g\n",sqrt(x),sin(x),exp(x),log(x),pow(fabs(x),0.3),floor(x),fmod(x,0.7));
  printf("%d %d %d %d %d %g %g %g\n",x<1,x<=0,x==x,isnan(x),signbit(x)!=0,fmin(x,1),fmax(x,1),copysign(3,x));
  printf("%.9g %.9g %.9g %ld %g\n",sqrtf((float)x),cosf((float)x),powf(fabsf((float)x),1.7f),lrint(fabs(x)<1e9?x:7),rint(x)); }
 const char*s[]={"1.5e10","0x1.8p-3","-1e-400","1e400","nan","0.1e1x","3.14159265358979323846","4.9e-324"};
 for(int i=0;i<8;i++){char*e;double x=strtod(s[i],&e);float f=strtof(s[i],0);long double q=strtold(s[i],0);printf("%.17g %.9g %.20Lg %s\n",x,f,q*q,e);}
 double a[200];uint64_t r=88172645463325252ull;for(int i=0;i<200;i++){r^=r<<13;r^=r>>7;r^=r<<17;a[i]=(double)(int64_t)r/(1<<20);}
 qsort(a,200,sizeof*a,cmp);for(int i=1;i<200;i++)if(a[i-1]>a[i])printf("unsorted %d\n",i);printf("%.17g %.17g\n",a[0],a[199]);
 printf("%g %.9g\n",sum(5,1.5,2.5,3.5,4.5,5.5),ff(1.1f,2.2,3.3f,7,9)); struct hf h=mk(1.7);printf("%g %g\n",h.a,h.b);
 for(int m=0;m<4;m++){int md[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};fesetround(md[m]);volatile double x=1,y=3;volatile float g=16777217.0;printf("%a %a %g %d\n",x/y,-x/y,rint(2.5*x),fegetround()==md[m]);}
 fesetround(FE_TONEAREST);feclearexcept(FE_ALL_EXCEPT);volatile double z=0,o=1;z=o/z;printf("%d\n",fetestexcept(FE_DIVBYZERO)!=0);
 uint64_t u=0x8000000000000001ull; volatile uint64_t uu=u; printf("%.17g %.9g %llu %lld\n",(double)uu,(float)uu,(unsigned long long)(uu%1000003),(long long)((int64_t)uu/-7));
 unsigned __int128 w=(unsigned __int128)uu*uu; printf("%llx %llx\n",(unsigned long long)(w>>64),(unsigned long long)(w/12345));
 struct tm t; time_t tt=1700000000; gmtime_r(&tt,&t); char b[80]; strftime(b,80,"%Y-%m-%d %H:%M:%S %a %j",&t); puts(b);
 char *p=0; size_t zs=0; for(int i=1;i<3000;i+=371){p=realloc(p,i*100);memset(p+zs,i,i*100-zs);zs=i*100;} unsigned hs=0;for(size_t i=0;i<zs;i++)hs=hs*31+(unsigned char)p[i];printf("%u\n",hs);free(p);
 return 7;}
