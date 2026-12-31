/* Our own writing: the caller of hosted-wide.c. */
#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
typedef __int128 s; typedef unsigned __int128 u;
double sd(s); double ud(u); float sf(s); float uf(u); long double sl(s); long double ul(u); s ds(double); u du(double); s fs(float); u fu(float); s ls(long double); u lu(long double); u mixed(u, double, long double *);
static unsigned long sum = 5, state = 88172645463325252u;
static void add(u x) { sum = (sum ^ (unsigned long) x) * 1099511628211u; sum = (sum ^ (unsigned long) (x >> 64)) * 1099511628211u; }
static unsigned long next(void) { state ^= state << 13; state ^= state >> 7; state ^= state << 17; return state; }
static void addl(long double x) { u v = 0; memcpy(&v, &x, __LDBL_MANT_DIG__ == 64 ? 10 : 16); add(v); }
#define ADD(x) do { __typeof__(x) y = (x); u v = 0; memcpy(&v, &y, sizeof y); add(v); } while (0)
static void there(u x) { ADD(sd(x)); ADD(ud(x)); ADD(sf(x)); ADD(uf(x)); addl(sl(x)); addl(ul(x)); }
int main(void) {
  static const int ways[] = { FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO };
  for (int w = 0; w < 4; w++) {
    fesetround(ways[w]);
    for (int k = 0; k < 128; k++) for (int j = 0; j < 128; j++) {
      u one = 1, x = one << k; there(x); there(-x); there(x + (one << j)); there(x - (one << j)); there(-(x + (one << j)));
      x |= x >> 1; there(x ^ one << j);
    }
    for (int n = 0; n < 20000; n++) { u x = (u) next() << 64 | next(); x >>= next() & 127; if (n & 1) x &= ~(u) 0 << (next() & 127); there(x); there(-x); }
    printf("%lx\n", sum);
  }
  fesetround(FE_TONEAREST);
  printf("%a %a %a %a %La %La\n", sd(-3), ud(-3), sf((s) 1 << 100), uf(-1), sl(-3), ul(-1)); feclearexcept(FE_ALL_EXCEPT); uf(-1); sd(1 + ((s) 1 << 90)); printf("%d\n", !!fetestexcept(FE_INEXACT)); feclearexcept(FE_ALL_EXCEPT); sd((s) 3 << 90); printf("%d\n", fetestexcept(FE_ALL_EXCEPT));
  for (int e = -3; e < 128; e++) for (int n = 0; n < 60; n++) {
    long double m = 1 + (long double) (next() >> 1) / 9223372036854775808.0L, x = ldexpl(n ? m : 1, e); double d = x; float f = x;
    if (n % 3 == 0) d = nextafter(ldexp(1, e), 0), f = nextafterf(ldexpf(1, e), 0), x = nextafterl(ldexpl(1, e), 0);
    if (d < 0x1p128) add(du(d)); if (f < 0x1p128f) add(fu(f)); add(lu(x));
    if (d < 0x1p127) { add(ds(d)); add(ds(-d)); } if (f < 0x1p127f) { add(fs(f)); add(fs(-f)); } if (x < 0x1p127L) { add(ls(x)); add(ls(-x)); }
  }
  add(ds(-0x1p127)); add(ls(-0x1p127L)); add(ds(-0.0)); add(du(-0.5)); long double c = 0.25L; add(mixed((u) 7 << 80 | 3, 0x1p70, &c)); addl(c);
  printf("%lx\n", sum); return 0;
}
