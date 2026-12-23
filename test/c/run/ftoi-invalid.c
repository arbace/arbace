/* ci-run verdict: exit 0. FE_INVALID of a float, double or long double converted at run time to an integer type it does not
   fit, as gcc 15.2's x86-64 code raises it (the 12-22 sweep's row 5: ci gave the integer indefinite value but raised no flag,
   so `i = (int)1e30; fetestexcept(FE_INVALID)` was 0 where gcc's is 1). cvttss2si, cvttsd2si (SSE) and fisttp/fistp (x87)
   raise it whenever they give their integer indefinite value for a NaN, an infinity or a value whose truncation is out of
   the conversion's range (Intel's SDM, the invalid exception masked); a value truncated into the range raises none, nor does
   -2^(w-1) itself; the unsigned 64-bit target's two-step sequence (doc/c/SPEC.md §13.1) raises it where its conversion of x
   or of x - 2^63 is out of range. The values are ftoi-x86.c's rule; only the flag is new. FE_INEXACT is not looked at.
   Checks itself: a difference prints BAD and returns 1. */
#include <stdio.h>
#include <fenv.h>
static int bad;
static void want(const char *what, unsigned long long got, unsigned long long exp, int inv, int expinv) {
  if (got != exp || inv != expinv) { printf("BAD %s: %llx invalid %d, want %llx invalid %d\n", what, got, inv, exp, expinv); bad = 1; }
  else printf("%s: %llx invalid %d\n", what, got, inv);
}
#define T(ST, TY, X, EXP, INV) do { volatile ST x = (X); feclearexcept(FE_ALL_EXCEPT); volatile TY r = (TY)x; \
    want(#ST " " #TY " " #X, (unsigned long long)r, (unsigned long long)(TY)(EXP), !!fetestexcept(FE_INVALID), INV); } while (0)
int main(void) {
  T(double, int, 1e30, -2147483647 - 1, 1);                          /* the row */
  T(float, long, 1e30f, -0x7fffffffffffffffl - 1, 1);
  T(double, int, -2147483648.5, -2147483647 - 1, 0);                  /* truncated into range */
  T(double, int, 2.5, 2, 0);
  T(double, int, __builtin_nan(""), -2147483647 - 1, 1);
  T(double, int, __builtin_inf(), -2147483647 - 1, 1);
  T(double, short, 40000.0, -25536, 0);                               /* 32 bits, its low 16 */
  T(double, unsigned, -1.0, 0xffffffffu, 0);                          /* 64 bits, its low 32 */
  T(double, unsigned, 1e20, 0, 1);                                    /* 64 bits out of range: the indefinite's low 32 */
  T(double, long long, -9223372036854775808.0, -0x7fffffffffffffffll - 1, 0);
  T(double, unsigned long, 1.5e19, 15000000000000000000ul, 0);        /* x - 2^63 converted */
  T(double, unsigned long, 1e20, 0, 1);                               /* x - 2^63 still out of range */
  T(double, unsigned long, -1.0, 0xfffffffffffffffful, 0);
  T(long double, int, 1e30L, -2147483647 - 1, 1);
  T(long double, short, 40000.0L, -32768, 1);                         /* fistp to 16 bits */
  T(long double, long, -9223372036854775808.0L, -0x7fffffffffffffffl - 1, 0);
  T(long double, long, __builtin_nanl(""), -0x7fffffffffffffffl - 1, 1);
  T(long double, unsigned long, 1.5e19L, 15000000000000000000ul, 0);
  T(long double, unsigned long, 1e20L, 0, 1);
  T(long double, unsigned long, -1.0L, 0xfffffffffffffffful, 0);
  T(long double, unsigned long, __builtin_infl(), 0, 1);
  return bad;
}
