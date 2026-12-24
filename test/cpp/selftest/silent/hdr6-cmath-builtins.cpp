// cpp-headers-6-1224: <cmath>'s functions call the C library's as `__builtin_NAME` (`sqrt(float __x) { return __builtin_sqrtf(__x); }`),
// each the libm function of double, float (f) or long double (l), as clang calls them under -fmath-errno, Linux's default. Main's
// r06a (a58e's header census) with <cmath>'s std::NAME written as the builtins <cmath> calls (the silent rows read no libstdc++
// header); g++ 15.2's and clang++ 23's output with musl's libm, alike (main's run, 2026-12-24). Before: "unknown name __builtin_sqrt"
extern "C" int printf(const char *, ...);
int main(){volatile double v=2.25;volatile float f=0.5f;volatile long double l=2.0L;double x=v;
printf("%a sqrt\n%a sqrtf\n%a hypot\n%a sin\n%a exp\n%a log\n%a atan2\n%a cbrt\n%a fma\n%a copysign\n",__builtin_sqrt(x),__builtin_sqrtf((float)f),__builtin_hypot(3.0,4.0),__builtin_sin(x),__builtin_exp(x),__builtin_log(x),__builtin_atan2(x,1.0),__builtin_cbrt(8.0),__builtin_fma(x,2.0,1.0),__builtin_copysign(x,-1.0));
printf("%ld lrint\n%lld llround\n%d ilogb\n%a fmax\n%a remainder\n%a scalbn\n%a nextafter\n%a tgamma\n",__builtin_lrint(x),__builtin_llround(x),__builtin_ilogb(x),__builtin_fmax(x,3.0),__builtin_remainder(5.0,3.0),__builtin_scalbn(x,3),__builtin_nextafter(1.0,2.0),__builtin_tgamma(5.0));
int e;double m=__builtin_frexp(x,&e);printf("%a %d frexp\n",m,e);double ip;m=__builtin_modf(x,&ip);printf("%a %a modf\n",m,ip);printf("%a sqrt int\n",__builtin_sqrt(2));printf("%d sqrtl\n",(int)(__builtin_sqrtl((long double)l)*1000));
printf("%d %d %d %d %d sizes\n",(int)sizeof(__builtin_sqrtf(f)),(int)sizeof(__builtin_sqrt(f)),(int)sizeof(__builtin_sqrtl(x)),(int)sizeof(__builtin_lrintf(f)),(int)sizeof(__builtin_ilogbl(l)));}
