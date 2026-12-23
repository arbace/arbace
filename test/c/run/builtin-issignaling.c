/* ci-run verdict: exit 0. __builtin_issignaling (llvm-direct-cures-1223; arbace.cpp.lower lowers LLVM's is.fpclass of a
   signaling NaN to it): by the value's bits, as gcc 15.2 answers: float, double and _Float128 as gcc/builtins.cc's
   expand_builtin_issignaling reads them; long double, x87's extended, by the table of the pinned gcc 15.2's runs at -O0 and -O2
   over 60 encodings (5 exponents, 12 mantissas: an exponent other than 0 with the integer bit clear is signaling, a pseudo-NaN,
   pseudo-infinity or unnormal, and so is a NaN with the integer bit set, the quiet bit clear and another bit set; an exponent
   of 0 never); a constant folded (fold-const-call.cc), here in a static initializer; the operand evaluated once; no FE_INVALID
   raised. Checks itself against gcc's answers; a difference returns 1. Its output:
     issignaling: f 1 0 0 0 1 1, d 1 0 0 0 1 1, ld 1 0 0 0, q 1 0 0 1, k 1 0, once 1, invalid 0
     x87 7fff 111111011000 ffff 111111011000 3fff 111111000000 0000 000000000000 7ffe 111111000000 */
#include <stdio.h>
#include <string.h>
#include <fenv.h>

static const int k1 = __builtin_issignaling(__builtin_nans("")), k0 = __builtin_issignaling(__builtin_nan(""));

static const unsigned long long mant[12] = {0, 1, 0x3fffffffffffffffull, 0x4000000000000000ull, 0x4000000000000001ull,
  0x7fffffffffffffffull, 0x8000000000000000ull, 0x8000000000000001ull, 0xbfffffffffffffffull, 0xc000000000000000ull,
  0xc000000000000001ull, 0xffffffffffffffffull};
static const unsigned short sexp[5] = {0x7fff, 0xffff, 0x3fff, 0x0000, 0x7ffe};
/* gcc 15.2's answers, -O0 and -O2 alike, mantissa by mantissa */
static const char *const gcc_x87[5] = {"111111011000", "111111011000", "111111000000", "000000000000", "111111000000"};

int main(void) {
  volatile float f[] = {__builtin_nansf(""), __builtin_nanf(""), __builtin_inff(), 1.0f, __builtin_nansf("0x1"), -__builtin_nansf("")};
  volatile double d[] = {__builtin_nans(""), __builtin_nan(""), __builtin_inf(), 1.0, __builtin_nans("0x1"), -__builtin_nans("")};
  volatile long double l[] = {__builtin_nansl(""), __builtin_nanl(""), __builtin_infl(), 1.0L};
  volatile _Float128 q[] = {__builtin_nansf128(""), __builtin_nanf128(""), 1.0f128, -__builtin_nansf128("0x1")};
  int got[6 + 6 + 4 + 4], want[] = {1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1};
  char x87[5][13];
  int n = 0, bad = 0;
  feclearexcept(FE_ALL_EXCEPT);
  for (int i = 0; i < 6; i++) got[n++] = !!__builtin_issignaling(f[i]);
  for (int i = 0; i < 6; i++) got[n++] = !!__builtin_issignaling(d[i]);
  for (int i = 0; i < 4; i++) got[n++] = !!__builtin_issignaling(l[i]);
  for (int i = 0; i < 4; i++) got[n++] = !!__builtin_issignaling(q[i]);
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 12; j++) {
      volatile long double v = 0;
      memcpy((void *)&v, &mant[j], 8);
      memcpy((char *)&v + 8, &sexp[i], 2);
      x87[i][j] = __builtin_issignaling(v) ? '1' : '0';
    }
    x87[i][12] = 0;
    bad |= strcmp(x87[i], gcc_x87[i]) != 0;
  }
  int invalid = fetestexcept(FE_INVALID) != 0;
  int j = 0;
  int once = __builtin_issignaling(d[j++]);
  printf("issignaling: f %d %d %d %d %d %d, d %d %d %d %d %d %d, ld %d %d %d %d, q %d %d %d %d, k %d %d, once %d, invalid %d\n",
         got[0], got[1], got[2], got[3], got[4], got[5], got[6], got[7], got[8], got[9], got[10], got[11],
         got[12], got[13], got[14], got[15], got[16], got[17], got[18], got[19], k1, k0, j, invalid);
  printf("x87");
  for (int i = 0; i < 5; i++) printf(" %04x %s", sexp[i], x87[i]);
  printf("\n");
  for (int i = 0; i < n; i++) if (got[i] != want[i]) return 1;
  return !bad && k1 == 1 && k0 == 0 && j == 1 && once == 1 && invalid == 0 ? 0 : 1;
}
