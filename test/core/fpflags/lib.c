/* The flags musl's own functions leave in a program that asks (fp-flags-1224): musl's floating operations are the program's too. */
#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
static const char *fs(void) { static char b[6]; int f = fetestexcept(FE_ALL_EXCEPT); b[0] = f & FE_INVALID ? 'V' : '-'; b[1] = f & FE_DIVBYZERO ? 'Z' : '-';
  b[2] = f & FE_OVERFLOW ? 'O' : '-'; b[3] = f & FE_UNDERFLOW ? 'U' : '-'; b[4] = f & FE_INEXACT ? 'I' : '-'; return b; }
#define T(e) { feclearexcept(FE_ALL_EXCEPT); volatile double r = e; const char *s = fs(); printf("%-22s %a %s\n", #e, r, s); }
int main(void) {
  volatile double one = 1, half = 0.5, zero = 0, big = 1e300, tiny = 1e-300, neg = -1, two = 2; volatile float fo = 1, ft = 3; char buf[64];
  T(sin(one)) T(sin(zero)) T(cos(one)) T(exp(one)) T(exp(zero)) T(exp(big)) T(exp(-big)) T(log(one)) T(log(two)) T(log(zero)) T(log(neg))
  T(pow(two, half)) T(pow(two, two)) T(pow(big, two)) T(pow(tiny, two)) T(sqrt(two)) T(sqrt(neg)) T(sqrtf(fo)) T(sqrtf(ft)) T(floor(half)) T(ceil(half)) T(rint(half))
  T(nearbyint(half)) T(lrint(half)) T(trunc(half)) T(round(half)) T(fmod(big, ft)) T(hypot(ft, 4)) T(cbrt(two))
  T(fma(one, one, one)) T(fma(big, big, one)) T(fma(tiny, tiny, zero)) T(fma(one / 3, 3, -one)) T(fmaf(fo / 3, 3, -fo)) T(fmin(one, two)) T(ldexp(one, 2000)) T(ldexp(one, -1074)) T(ldexp(ft, -1075))
  T(strtod("0.1", 0)) T(strtod("0.5", 0)) T(strtod("1e999", 0)) T(strtod("1e-320", 0)) T(strtof("0.1", 0)) T(strtof("1e-40", 0)) T(atof("3"))
  T(snprintf(buf, sizeof buf, "%.1f", 0.25)) T(snprintf(buf, sizeof buf, "%.2f", 0.25)) T(snprintf(buf, sizeof buf, "%g", 0.1)) T(snprintf(buf, sizeof buf, "%a", 0.1))
  T((feraiseexcept(FE_OVERFLOW), 1)) { fenv_t e; feclearexcept(FE_ALL_EXCEPT); volatile double q = one / 3; feholdexcept(&e); printf("held %s", fs()); q = one / zero;
    printf(" %s", fs()); feupdateenv(&e); printf(" updated %s\n", fs()); fexcept_t x; fegetexceptflag(&x, FE_DIVBYZERO); feclearexcept(FE_ALL_EXCEPT); fesetexceptflag(&x, FE_ALL_EXCEPT); printf("set %s\n", fs()); (void)q; }
  return 0;
}
