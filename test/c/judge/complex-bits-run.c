/* c-complex-1222: products and quotients of complex values with gcc 15.2's bits, one row an operation, for ci and for the other back
   ends that print their own (cgo, c2r: doc/c/SPEC.md §11.2 has the rule and its constants). The rows walk the quotient's branches.
   A result is its parts' bits, high word first (a long double's sign and exponent, then its significand), a NaN "nan".
   Status 0 when every row is gcc 15.2's (x86-64, -O0 and -O2, 2026-12-22), else the first that is not. */
#include <stdio.h>
#include <string.h>

typedef unsigned long long u64;
static int fails, n;
static char got[90];
static void part(const void *p, unsigned long size, int isnan) {
  u64 lo = 0; unsigned short hi = 0;
  char *e = got + strlen(got);
  if (isnan) { strcpy(e, " nan"); return; }
  memcpy(&lo, p, size < 8 ? size : 8);
  if (size == 16) { memcpy(&hi, (const char *) p + 8, 2); sprintf(e, " %04x:%016llx", hi, lo); }
  else sprintf(e, size == 8 ? " %016llx" : " %08llx", lo);
}
static void check(const char *row, const char *want) {
  n++;
  if (strcmp(got + 1, want)) { printf("%d %s:%s, gcc %s\n", n, row, got, want); if (!fails) fails = n; }
}
#define ROW(T, ar, ai, op, br, bi, want) do {                                    \
  volatile T p_[4] = { ar, ai, br, bi };                                         \
  _Complex T a_, b_;                                                             \
  __real__ a_ = p_[0]; __imag__ a_ = p_[1]; __real__ b_ = p_[2]; __imag__ b_ = p_[3]; \
  _Complex T r_ = a_ op b_;                                                      \
  T re_ = __real__ r_, im_ = __imag__ r_;                                        \
  got[0] = 0; part(&re_, sizeof re_, re_ != re_); part(&im_, sizeof im_, im_ != im_); \
  check(#T " (" #ar ", " #ai ") " #op " (" #br ", " #bi ")", want);               \
} while (0)
#define INF __builtin_inf()
#define NAN __builtin_nan("")

int main(void) {
  /* ordinary values, |c| < |d| */
  ROW(double, 1.1, 2.3, /, -0.7, 0.9, "3ff0000000000000 c000000000000000");
  ROW(double, 1.0, 3.0, /, 0.1, 0.3, "4024000000000001 0000000000000000");
  /* |c| >= |d| */
  ROW(double, 1.1, 2.3, /, 0.9, -0.7, "bfde85e85e85e85a 40017a17a17a17a2");
  /* the textbook divisor overflows */
  ROW(double, 1e200, 1e200, /, 1e200, 1e200, "3ff0000000000000 0000000000000000");
  /* and underflows */
  ROW(double, 1e-200, 1e-200, /, 1e-200, 1e-200, "3ff0000000000000 0000000000000000");
  /* |d| >= max / 2: halved */
  ROW(double, __DBL_MAX__, 1, /, __DBL_MAX__, __DBL_MAX__, "3fe0000000000000 bfe0000000000000");
  ROW(double, 1, __DBL_MAX__, /, __DBL_MAX__, 2, "000c000000000000 3ff0000000000000");
  /* the divisor below epsilon: times 1 / epsilon */
  ROW(double, 3e-310, 1, /, 2e-20, 1e-20, "43f158e460913d00 440158e460913d00");
  /* a below the least normal, b and d below max / 2 * epsilon */
  ROW(double, 1e-310, 3e-10, /, 0.3, 0.7, "3df8e195a87ede80 3de553a4d9915101");
  ROW(double, 3e-10, 1e-310, /, 0.7, 0.3, "3df8e195a87ede80 bde553a4d9915101");
  /* the ratio below the least normal: reordered */
  ROW(double, 1e-10, 2, /, 3, 1e-310, "3dc2533fe68fd3d2 3fe5555555555555");
  ROW(double, 2, 1e300, /, 1e-320, 5, "7e131cfd3999f7b0 bfd999999999999a");
  ROW(double, 2, 3, /, 5, 0, "3fd999999999999a 3fe3333333333333");
  ROW(double, 2, 3, /, 0, 5, "3fe3333333333333 bfd999999999999a");
  /* a divisor 0 */
  ROW(double, 1, 2, /, 0, 0, "7ff0000000000000 7ff0000000000000");
  ROW(double, 1, NAN, /, -0.0, 0, "fff0000000000000 nan");
  /* NaN stays */
  ROW(double, 0, 0, /, 0, 0, "nan nan");
  /* an infinite dividend */
  ROW(double, INF, 1, /, 2, -3, "7ff0000000000000 7ff0000000000000");
  ROW(double, INF, NAN, /, 2, 3, "7ff0000000000000 fff0000000000000");
  ROW(double, 1, -INF, /, 2, 3, "fff0000000000000 fff0000000000000");
  /* an infinite divisor */
  ROW(double, 1, 2, /, INF, -3, "0000000000000000 0000000000000000");
  ROW(double, 0, -1, /, -INF, NAN, "8000000000000000 0000000000000000");
  ROW(double, -0.0, 2, /, 3, -INF, "8000000000000000 8000000000000000");
  ROW(double, INF, 1, /, INF, 1, "nan nan");
  /* ordinary values */
  ROW(double, 1.1, 2.3, *, -0.7, 0.9, "c006b851eb851eb8 bfe3d70a3d70a3d5");
  /* an infinite operand */
  ROW(double, INF, NAN, *, 2, 3, "7ff0000000000000 7ff0000000000000");
  ROW(double, 2, 3, *, NAN, -INF, "7ff0000000000000 fff0000000000000");
  ROW(double, INF, NAN, *, INF, NAN, "7ff0000000000000 nan");
  /* infinity times 0 */
  ROW(double, INF, NAN, *, 0, 0, "nan nan");
  /* an overflowed product beside a NaN */
  ROW(double, __DBL_MAX__, __DBL_MAX__, *, 2, NAN, "7ff0000000000000 7ff0000000000000");
  ROW(double, 1e200, 1e200, *, 1e200, 1e200, "nan 7ff0000000000000");
  /* NaN stays */
  ROW(double, NAN, 1, *, 2, 3, "nan nan");
  /* ordinary values, computed in double */
  ROW(float, 0.1f, 0.3f, /, 1.7f, -0.9f, "bcdd67c8 3e260dd7");
  ROW(float, 1e30f, 1e30f, /, 1e30f, 1e30f, "3f800000 00000000");
  ROW(float, 1e-30f, 2e-30f, /, 3e-30f, 1e-30f, "3f000000 3f000000");
  ROW(float, 1.1f, 2.3f, /, -0.7f, 0.9f, "3f7fffff c0000000");
  ROW(float, INF, 1, /, 2, -3, "7f800000 7f800000");
  ROW(float, 1, 2, /, INF, -3, "00000000 00000000");
  ROW(float, 1, 2, /, 0, 0, "7f800000 7f800000");
  /* each product and sum rounded to float */
  ROW(float, 1.1f, 2.3f, *, -0.7f, 0.9f, "c035c28f bf1eb850");
  ROW(float, 0.1f, 0.7f, *, 0.3f, 1.9f, "bfa66666 3ecccccd");
  ROW(float, INF, NAN, *, 2, 3, "7f800000 7f800000");
  ROW(float, __FLT_MAX__, __FLT_MAX__, *, 2, NAN, "7f800000 7f800000");
  /* ordinary values */
  ROW(long double, 1.1L, 2.3L, /, -0.7L, 0.9L, "3ffe:fffffffffffffffd c000:8000000000000000");
  ROW(long double, 1.1L, 2.3L, /, 0.9L, -0.7L, "bffd:f42f42f42f42f430 4000:8bd0bd0bd0bd0bd1");
  ROW(long double, 1e4000L, 1e4000L, /, 1e4000L, 1e4000L, "3fff:8000000000000000 0000:0000000000000000");
  ROW(long double, __LDBL_MAX__, 1, /, __LDBL_MAX__, __LDBL_MAX__, "3ffe:8000000000000000 bffe:8000000000000000");
  ROW(long double, 1e-10L, 2, /, 3, 1e-4940L, "3fdc:9299ff347e9e8e7f 3ffe:aaaaaaaaaaaaaaab");
  ROW(long double, INF, 1, /, 2, -3, "7fff:8000000000000000 7fff:8000000000000000");
  ROW(long double, 1, 2, /, INF, -3, "0000:0000000000000000 0000:0000000000000000");
  ROW(long double, 1.1L, 2.3L, *, -0.7L, 0.9L, "c000:b5c28f5c28f5c28f bffe:9eb851eb851eb850");
  ROW(long double, INF, NAN, *, 2, 3, "7fff:8000000000000000 7fff:8000000000000000");
  printf("%d rows, first failed %d\n", n, fails);
  return fails;
}
