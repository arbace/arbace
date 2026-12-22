/* ci-run verdict: exit 0. __builtin_nan (s) and __builtin_nans (s) with their payload, and __builtin_ldexpl, as gcc 15.2
   -O0 makes them on x86-64 (queue 676: ci gave every NaN builtin the default payload, __builtin_nan ("0x1") 7ff8..., and
   called an undefined __builtin_ldexpf and __builtin_ldexpl). gcc folds a NaN builtin of a string literal, even at -O0
   (fold-const-call.cc's fold_const_builtin_nan, 613-620), by real.cc's real_nan (2569-2650): white space and one sign
   skipped (the sign ignored), base 16 after 0x or 0X, 8 after 0, else 10, the digits accumulated modulo 2^192, the whole
   string (to its first NUL, c_getstr) consumed or not folded (then musl's nan: the default NaN, the same bits); the payload
   is the format's fraction (its low bits; the bits above dropped), the quiet bit set for nan and cleared for nans, and a
   fraction left zero given the bit below the quiet bit (encode_ieee_single 3017-3034, encode_ieee_double 3254-3286,
   encode_ieee_extended 3504-3544, encode_ieee_quad 4034-4077, encode_ieee_half 4780-4797); x87's integer bit set, the sign
   clear. nan, nanf and nanl of a string literal fold the same way, their builtins (builtins.def 580-582). The decimal
   types drop the payload (dfp.cc's decimal_to_decnumber), not tested here. __builtin_ldexp, ldexpf and ldexpl are libm's
   (musl's ldexpl on x87's 80-bit long double). Checks itself against those bits, worked out by hand from gcc-15.2.0's
   real.cc and fold-const-call.cc (derived: gcc 15.2's run on x86-64 is to confirm them, bin/ci record-ref --corpus ci-run
   --only on the main host); a difference returns 1. Its output, derived the same way:
     nan("")              7ff8000000000000
     nan("0x1")           7ff8000000000001
     nan("0X1")           7ff8000000000001
     nan("1")             7ff8000000000001
     nan("010")           7ff8000000000008
     nan(" +0x12")        7ff8000000000012
     nan("-5")            7ff8000000000005
     nan("0x")            7ff8000000000000
     nan(q bit)           7ff8000000000000
     nan(51 ones)         7fffffffffffffff
     nan(68 ones)         7fffffffffffffff
     nan(2^64+1)          7ff8000000000001
     nan("12z")           7ff8000000000000
     nan("08")            7ff8000000000000
     nan("1\0z")          7ff8000000000001
     nans("")             7ff4000000000000
     nans("0x1")          7ff0000000000001
     nans("0")            7ff4000000000000
     nans(q bit)          7ff4000000000000
     nans(q bit+1)        7ff0000000000001
     nans(51 ones)        7ff7ffffffffffff
     nanf("")             7fc00000
     nanf("0x1")          7fc00001
     nanf(23 ones)        7fffffff
     nanf(2^23+1)         7fc00001
     nansf("")            7fa00000
     nansf("0x3")         7f800003
     nansf(q bit)         7fa00000
     nanl("")             7fffc000000000000000
     nanl("0x1")          7fffc000000000000001
     nanl(64 ones)        7fffffffffffffffffff
     nansl("")            7fffa000000000000000
     nansl("0x1")         7fff8000000000000001
     nansl(q bit)         7fffa000000000000000
     nanf128("")          7fff8000000000000000000000000000
     nanf128("0x1")       7fff8000000000000000000000000001
     nanf128(2^116+1)     7fff8000000000000000000000000001
     nansf128("")         7fff4000000000000000000000000000
     nansf128("0x5")      7fff0000000000000000000000000005
     nanf32("0x2")        7fc00002
     nanf64("0x2")        7ff8000000000002
     nanf32x("0x2")       7ff8000000000002
     nanf64x("0x2")       7fffc000000000000002
     nansf64x("")         7fffa000000000000000
     nanf16("0x1")        7e01
     nanf16(10 ones)      7fff
     lib nan("0x2a")      7ff800000000002a
     lib nanf("0x2a")     7fc0002a
     lib nanl("0x2a")     7fffc00000000000002a
     s nan("0x12")        7ff8000000000012
     s nansf("0x3")       7f800003
     s nanl("0x7")        7fffc000000000000007
     s nanf128("0x9")     7fff8000000000000000000000000009
     s lib nan("0x2b")    7ff800000000002b
     ldexp(1.5,3)         4028000000000000
     ldexpf(1.5f,3)       41400000
     ldexpl(1.5L,3)       4002c000000000000000
     ldexpl(1.5L,3) const 4002c000000000000000
     ldexpl(1,-16300)     00538000000000000000
     ldexpl(1,16384)      7fff8000000000000000
     ldexpl(-1,20000)     ffff8000000000000000 */
#include <math.h>
#include <stdio.h>
#include <string.h>

static int bad;

static void d(const char *what, double v, unsigned long want) {
  unsigned long u;
  memcpy(&u, &v, 8);
  printf("%-20s %016lx\n", what, u);
  if (u != want) bad = 1;
}

static void f(const char *what, float v, unsigned want) {
  unsigned u;
  memcpy(&u, &v, 4);
  printf("%-20s %08x\n", what, u);
  if (u != want) bad = 1;
}

static void h(const char *what, _Float16 v, unsigned want) {
  unsigned short u;
  memcpy(&u, &v, 2);
  printf("%-20s %04x\n", what, u);
  if (u != want) bad = 1;
}

/* long double: x87's sign and exponent (16 bits), then its 64-bit significand */
static void l(const char *what, long double v, unsigned se, unsigned long m) {
  unsigned char b[16];
  unsigned long vm;
  unsigned short vse;
  memset(b, 0, sizeof b);
  memcpy(b, &v, 10);
  memcpy(&vm, b, 8);
  memcpy(&vse, b + 8, 2);
  printf("%-20s %04x%016lx\n", what, vse, vm);
  if (vse != se || vm != m) bad = 1;
}

/* _Float128: its high and low 64 bits */
static void q(const char *what, _Float128 v, unsigned long hi, unsigned long lo) {
  unsigned long u[2];
  memcpy(u, &v, 16);
  printf("%-20s %016lx%016lx\n", what, u[1], u[0]);
  if (u[1] != hi || u[0] != lo) bad = 1;
}

/* static storage: folded the same way */
static double sd = __builtin_nan("0x12");
static float sf = __builtin_nansf("0x3");
static long double sl = __builtin_nanl("0x7");
static _Float128 sq = __builtin_nanf128("0x9");
static double slib = nan("0x2b");

int main(void) {
  volatile int e3 = 3, e0 = 0;
  d("nan(\"\")", __builtin_nan(""), 0x7ff8000000000000ul);
  d("nan(\"0x1\")", __builtin_nan("0x1"), 0x7ff8000000000001ul);
  d("nan(\"0X1\")", __builtin_nan("0X1"), 0x7ff8000000000001ul);
  d("nan(\"1\")", __builtin_nan("1"), 0x7ff8000000000001ul);
  d("nan(\"010\")", __builtin_nan("010"), 0x7ff8000000000008ul);
  d("nan(\" +0x12\")", __builtin_nan(" +0x12"), 0x7ff8000000000012ul);
  d("nan(\"-5\")", __builtin_nan("-5"), 0x7ff8000000000005ul);
  d("nan(\"0x\")", __builtin_nan("0x"), 0x7ff8000000000000ul);
  d("nan(q bit)", __builtin_nan("0x8000000000000"), 0x7ff8000000000000ul);
  d("nan(51 ones)", __builtin_nan("0x7ffffffffffff"), 0x7fffffffffffffffull);
  d("nan(68 ones)", __builtin_nan("0xfffffffffffffffff"), 0x7fffffffffffffffull);
  d("nan(2^64+1)", __builtin_nan("18446744073709551617"), 0x7ff8000000000001ul);
  d("nan(\"12z\")", __builtin_nan("12z"), 0x7ff8000000000000ul);
  d("nan(\"08\")", __builtin_nan("08"), 0x7ff8000000000000ul);
  d("nan(\"1\\0z\")", __builtin_nan("1\0z"), 0x7ff8000000000001ul);
  d("nans(\"\")", __builtin_nans(""), 0x7ff4000000000000ul);
  d("nans(\"0x1\")", __builtin_nans("0x1"), 0x7ff0000000000001ul);
  d("nans(\"0\")", __builtin_nans("0"), 0x7ff4000000000000ul);
  d("nans(q bit)", __builtin_nans("0x8000000000000"), 0x7ff4000000000000ul);
  d("nans(q bit+1)", __builtin_nans("0x8000000000001"), 0x7ff0000000000001ul);
  d("nans(51 ones)", __builtin_nans("0x7ffffffffffff"), 0x7ff7ffffffffffffull);
  f("nanf(\"\")", __builtin_nanf(""), 0x7fc00000u);
  f("nanf(\"0x1\")", __builtin_nanf("0x1"), 0x7fc00001u);
  f("nanf(23 ones)", __builtin_nanf("0x7fffff"), 0x7fffffffu);
  f("nanf(2^23+1)", __builtin_nanf("0x800001"), 0x7fc00001u);
  f("nansf(\"\")", __builtin_nansf(""), 0x7fa00000u);
  f("nansf(\"0x3\")", __builtin_nansf("0x3"), 0x7f800003u);
  f("nansf(q bit)", __builtin_nansf("0x400000"), 0x7fa00000u);
  l("nanl(\"\")", __builtin_nanl(""), 0x7fff, 0xc000000000000000ul);
  l("nanl(\"0x1\")", __builtin_nanl("0x1"), 0x7fff, 0xc000000000000001ul);
  l("nanl(64 ones)", __builtin_nanl("0xffffffffffffffff"), 0x7fff, 0xfffffffffffffffful);
  l("nansl(\"\")", __builtin_nansl(""), 0x7fff, 0xa000000000000000ul);
  l("nansl(\"0x1\")", __builtin_nansl("0x1"), 0x7fff, 0x8000000000000001ul);
  l("nansl(q bit)", __builtin_nansl("0x4000000000000000"), 0x7fff, 0xa000000000000000ul);
  q("nanf128(\"\")", __builtin_nanf128(""), 0x7fff800000000000ul, 0);
  q("nanf128(\"0x1\")", __builtin_nanf128("0x1"), 0x7fff800000000000ul, 1);
  q("nanf128(2^116+1)", __builtin_nanf128("0x100000000000000000000000000001"), 0x7fff800000000000ul, 1);
  q("nansf128(\"\")", __builtin_nansf128(""), 0x7fff400000000000ul, 0);
  q("nansf128(\"0x5\")", __builtin_nansf128("0x5"), 0x7fff000000000000ul, 5);
  f("nanf32(\"0x2\")", __builtin_nanf32("0x2"), 0x7fc00002u);
  d("nanf64(\"0x2\")", __builtin_nanf64("0x2"), 0x7ff8000000000002ul);
  d("nanf32x(\"0x2\")", __builtin_nanf32x("0x2"), 0x7ff8000000000002ul);
  l("nanf64x(\"0x2\")", __builtin_nanf64x("0x2"), 0x7fff, 0xc000000000000002ul);
  l("nansf64x(\"\")", __builtin_nansf64x(""), 0x7fff, 0xa000000000000000ul);
  h("nanf16(\"0x1\")", __builtin_nanf16("0x1"), 0x7e01u);
  h("nanf16(10 ones)", __builtin_nanf16("0x3ff"), 0x7fffu);
  d("lib nan(\"0x2a\")", nan("0x2a"), 0x7ff800000000002aul);
  f("lib nanf(\"0x2a\")", nanf("0x2a"), 0x7fc0002au);
  l("lib nanl(\"0x2a\")", nanl("0x2a"), 0x7fff, 0xc00000000000002aul);
  d("s nan(\"0x12\")", sd, 0x7ff8000000000012ul);
  f("s nansf(\"0x3\")", sf, 0x7f800003u);
  l("s nanl(\"0x7\")", sl, 0x7fff, 0xc000000000000007ul);
  q("s nanf128(\"0x9\")", sq, 0x7fff800000000000ul, 9);
  d("s lib nan(\"0x2b\")", slib, 0x7ff800000000002bul);
  d("ldexp(1.5,3)", __builtin_ldexp(1.5, e3), 0x4028000000000000ul);
  f("ldexpf(1.5f,3)", __builtin_ldexpf(1.5f, e3), 0x41400000u);
  l("ldexpl(1.5L,3)", __builtin_ldexpl(1.5L, e3), 0x4002, 0xc000000000000000ul);
  l("ldexpl(1.5L,3) const", __builtin_ldexpl(1.5L, 3), 0x4002, 0xc000000000000000ul);
  l("ldexpl(1,-16300)", __builtin_ldexpl(1.0L, -16300 + e0), 0x0053, 0x8000000000000000ul);
  l("ldexpl(1,16384)", __builtin_ldexpl(1.0L, 16384 + e0), 0x7fff, 0x8000000000000000ul);
  l("ldexpl(-1,20000)", __builtin_ldexpl(-1.0L, 20000 + e0), 0xffff, 0x8000000000000000ul);
  return bad;
}
