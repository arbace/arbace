/* ci-run verdict: exit 0. A _Float128 converted to each integer type at run time, as gcc 15.2's x86-64 code does it (the 12-22
   sweep's row 4: ci wrapped (int)(1e10F128 * one) to 1410065408, gcc gives 2147483647). gcc/optabs.cc's expand_fix has no
   instruction for TFmode, so it calls libgcc: __fixtfsi or __fixunstfsi for a target of 32 bits or fewer (a narrower one
   converted to SImode first, its signedness kept), __fixtfdi or __fixunstfdi for 64 bits; the result's low bits are the
   target's. Those are soft-fp's _FP_TO_INT: truncation toward zero; out of the conversion's range, an infinity or a NaN gives
   the end of the range on the operand's sign (an unsigned conversion's: 0 for a negative operand) with FE_INVALID; else
   FE_INEXACT when a fraction is dropped. Checks itself: a difference prints BAD and returns 1. gcc -O0 is the judge: gcc
   15.2's run on x86-64 (main's host, 2026-12-22 21:53) gives status 0 at -O0; at -O2 the 14 out-of-range cases print BAD
   "invalid 0, want invalid 1", their values agreeing: gcc folds the conversion and drops the flag. */
#include <stdio.h>
#include <fenv.h>
static int bad;
static void want(const char *what, unsigned long long got, unsigned long long exp, int inv, int expinv) {
  if (got != exp || inv != expinv) { printf("BAD %s: %llx invalid %d, want %llx invalid %d\n", what, got, inv, exp, expinv); bad = 1; }
  else printf("%s: %llx invalid %d\n", what, got, inv);
}
#define T(TY, X, EXP, INV) do { volatile _Float128 x = (X); feclearexcept(FE_ALL_EXCEPT); TY r = (TY)(x * one); \
    want(#TY " " #X, (unsigned long long)r, (unsigned long long)(TY)(EXP), !!fetestexcept(FE_INVALID), INV); } while (0)
int main(void) {
  volatile _Float128 one = 1;
  T(int, 1e10F128, 2147483647, 1);                       /* the row: not 1410065408 */
  T(int, -1e10F128, -2147483647 - 1, 1);
  T(int, -2147483648.5F128, -2147483647 - 1, 0);         /* truncated into range: no FE_INVALID */
  T(int, 2147483647.9F128, 2147483647, 0);
  T(int, __builtin_inff128(), 2147483647, 1);
  T(int, -__builtin_inff128(), -2147483647 - 1, 1);
  T(int, __builtin_nanf128(""), 2147483647, 1);          /* a NaN by its sign */
  T(int, -__builtin_nanf128(""), -2147483647 - 1, 1);
  T(short, 1e10F128, -1, 1);                             /* __fixtfsi's 0x7fffffff, its low 16 bits */
  T(signed char, 300.5F128, 44, 0);                      /* 300 in range of SImode, its low 8 bits */
  T(unsigned, -1.0F128, 0, 1);                           /* __fixunstfsi: a negative operand 0 */
  T(unsigned, -0.5F128, 0, 0);                           /* truncated to 0 first: no FE_INVALID */
  T(unsigned, 1e10F128, 0xffffffffu, 1);
  T(unsigned short, 70000.0F128, 4464, 0);               /* __fixunstfsi's 70000, its low 16 bits */
  T(unsigned char, -1.0F128, 0, 1);
  T(long long, 1e30F128, 0x7fffffffffffffffll, 1);
  T(long long, -1e30F128, -0x7fffffffffffffffll - 1, 1);
  T(unsigned long long, 1e30F128, 0xffffffffffffffffull, 1);
  T(unsigned long long, -1.0F128, 0, 1);
  T(unsigned long long, 0x1p63F128, 0x8000000000000000ull, 0);
  T(_Bool, 0.5F128, 1, 0);
  return bad;
}
