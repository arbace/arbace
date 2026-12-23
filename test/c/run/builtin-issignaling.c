/* ci-run verdict: exit 0. __builtin_issignaling (llvm-direct-cures-1223; arbace.cpp.lower lowers LLVM's is.fpclass of a
   signaling NaN to it): by the value's bits, as gcc 15.2 expands it (gcc/builtins.cc, expand_builtin_issignaling): float,
   double, long double (x87's: the integer bit set, the quiet bit clear, another mantissa bit set) and _Float128; a constant
   folded (fold-const-call.cc), here in a static initializer; the operand evaluated once; no FE_INVALID raised. Checks itself
   against the table of gcc's expansion; a difference returns 1. Its output:
     issignaling: f 1 0 0 0 1 1, d 1 0 0 0 1 1, ld 1 0 0 0 1 0 1, q 1 0 0 1, k 1 0, once 1, invalid 0 */
#include <stdio.h>
#include <string.h>
#include <fenv.h>

static const int k1 = __builtin_issignaling(__builtin_nans("")), k0 = __builtin_issignaling(__builtin_nan(""));

static long double x87(unsigned long long mant, unsigned short se) {
  long double v = 0;
  memcpy(&v, &mant, 8);
  memcpy((char *)&v + 8, &se, 2);
  return v;
}

int main(void) {
  volatile float f[] = {__builtin_nansf(""), __builtin_nanf(""), __builtin_inff(), 1.0f, __builtin_nansf("0x1"), -__builtin_nansf("")};
  volatile double d[] = {__builtin_nans(""), __builtin_nan(""), __builtin_inf(), 1.0, __builtin_nans("0x1"), -__builtin_nans("")};
  volatile long double l[] = {__builtin_nansl(""), __builtin_nanl(""), __builtin_infl(), 1.0L,
                              x87(0x8000000000000001ull, 0x7fff), /* a signaling NaN: its integer bit set, its quiet bit clear */
                              x87(0x0000000000000001ull, 0x7fff), /* a pseudo-NaN: no integer bit, not signaling to gcc's test */
                              x87(0x8000000000000001ull, 0xffff)};
  volatile _Float128 q[] = {__builtin_nansf128(""), __builtin_nanf128(""), 1.0f128, -__builtin_nansf128("0x1")};
  int got[6 + 6 + 7 + 4], want[] = {1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 0, 1, 1, 0, 0, 1};
  int n = 0;
  feclearexcept(FE_ALL_EXCEPT);
  for (int i = 0; i < 6; i++) got[n++] = !!__builtin_issignaling(f[i]);
  for (int i = 0; i < 6; i++) got[n++] = !!__builtin_issignaling(d[i]);
  for (int i = 0; i < 7; i++) got[n++] = !!__builtin_issignaling(l[i]);
  for (int i = 0; i < 4; i++) got[n++] = !!__builtin_issignaling(q[i]);
  int invalid = fetestexcept(FE_INVALID) != 0;
  int j = 0;
  int once = __builtin_issignaling(d[j++]);
  printf("issignaling: f %d %d %d %d %d %d, d %d %d %d %d %d %d, ld %d %d %d %d %d %d %d, q %d %d %d %d, k %d %d, once %d, invalid %d\n",
         got[0], got[1], got[2], got[3], got[4], got[5], got[6], got[7], got[8], got[9], got[10], got[11],
         got[12], got[13], got[14], got[15], got[16], got[17], got[18], got[19], got[20], got[21], got[22], k1, k0, j, invalid);
  for (int i = 0; i < n; i++) if (got[i] != want[i]) return 1;
  return k1 == 1 && k0 == 0 && j == 1 && once == 1 && invalid == 0 ? 0 : 1;
}
