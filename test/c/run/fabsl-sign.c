/* ci-run verdict: exit 0. A wide fabs clears the sign bit, as gcc's does (queue 840, after-tag 61): fabs is a bit operation
   on every value (IEEE 754 abs), so fabsl(-0.0L) is +0 and the fabs of a NaN with its sign set is that NaN, its payload kept,
   with the sign clear. ci lowered __builtin_fabsl (and fabsf128, fabsd32/64/128) as `x < 0 ? -x : x`, which kept the sign
   of -0 (-0 < 0 is false) and of a negative NaN (the comparison is false), and __builtin_signbitl as `x < 0 || (x == 0 &&
   1/x < 0)`, which gave 0 for a negative NaN. Each long double result is checked against its bits derived by hand from
   x87's 80-bit format (the low 64 bits, then the sign and the 15-bit exponent; fabs keeps both but the sign), for a
   constant operand and for a volatile one, through the builtin and through <math.h>'s fabsl; signbit of each operand and of
   each result; _Float64x's, _Float128's and the decimal types' (_Decimal32, _Decimal64, _Decimal128, _Decimal64x: their sign
   bytes differ) of -0, -1.5 and a negative NaN, each operand's bytes and each result's against their hex text by hand.
   Every value is printed by its bits for gcc's run, owed to the oracle tier (bin/ci record-ref --corpus ci-run --only
   fabsl-sign.c). The program checks itself (abort on a difference), its output flushed before abort keeps every FAIL line. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static int fails;
static unsigned long long lo(long double x) { unsigned long long w[2] = {0, 0}; __builtin_memcpy(w, &x, 10); return w[0]; }
static unsigned hi(long double x) { unsigned long long w[2] = {0, 0}; __builtin_memcpy(w, &x, 10); return (unsigned)(w[1] & 0xffff); }
static long double ld(unsigned long long l, unsigned h) {
  unsigned long long w[2] = {l, h};
  long double x = 0;
  __builtin_memcpy(&x, w, 10);
  return x;
}

/* x's bits against the wanted low 64 and sign-and-exponent 16 */
static void bits(const char *what, long double x, unsigned long long wl, unsigned wh) {
  printf("%-24s %016llx %04x\n", what, lo(x), hi(x));
  if (lo(x) != wl || hi(x) != wh) { printf("FAIL %s: want %016llx %04x\n", what, wl, wh); fails++; }
}
static void flag(const char *what, int got, int want) {
  printf("%-24s %d\n", what, got);
  if (got != want) { printf("FAIL %s: want %d\n", what, want); fails++; }
}

/* a case: the operand X (a constant expression) and its bits WL WH; its fabs has the bits WL (WH without the sign) */
#define CASE(name, X, WL, WH) do { \
    volatile long double v_ = (X); \
    bits("x " name, v_, WL, WH); \
    flag("signbitl x " name, !!__builtin_signbitl (v_), (WH) >> 15); \
    flag("signbit x " name, !!signbit (v_), (WH) >> 15); \
    bits("fabsl c " name, __builtin_fabsl (X), WL, (WH) & 0x7fff); \
    bits("fabsl v " name, __builtin_fabsl (v_), WL, (WH) & 0x7fff); \
    bits("math fabsl v " name, fabsl (v_), WL, (WH) & 0x7fff); \
    flag("signbitl fabsl c " name, !!__builtin_signbitl (__builtin_fabsl (X)), 0); \
    flag("signbitl fabsl v " name, !!__builtin_signbitl (__builtin_fabsl (v_)), 0); \
    flag("signbit fabsl v " name, !!signbit (fabsl (v_)), 0); \
  } while (0)

/* a long double through a function's argument: neither folded nor a volatile load */
static __attribute__((noinline)) long double arg_fabsl(long double x) { return __builtin_fabsl(x); }

/* _Float128 and the decimal types: an object's bytes (most significant first) against the wanted hex text */
static void wbits(const char *what, const void *p, int n, const char *want) {
  const unsigned char *b = p;
  char got[33];
  for (int i = 0; i < n; i++) snprintf(got + 2 * i, 3, "%02x", b[n - 1 - i]);
  printf("%-24s %s\n", what, got);
  if (__builtin_strcmp(got, want)) { printf("FAIL %s: want %s\n", what, want); fails++; }
}
/* the operand X of type T (its bytes XW) through FABS, volatile and constant, the result's bytes RW */
#define WCASE(T, FABS, name, X, XW, RW) do { \
    volatile T v_ = (X); \
    T x_ = v_, r_ = FABS (v_), c_ = FABS (X); \
    wbits("x " name, &x_, sizeof (T), XW); \
    wbits("fabs v " name, &r_, sizeof (T), RW); \
    wbits("fabs c " name, &c_, sizeof (T), RW); \
  } while (0)

/* folded into static objects (gcc folds the builtins of a constant) */
static long double s_neg0 = __builtin_fabsl (-0.0L);
static long double s_nan = __builtin_fabsl (-__builtin_nanl (""));
static int s_sign = __builtin_signbitl (-__builtin_nanl ("")) != 0;

int
main (void)
{
  bits("static fabsl -0", s_neg0, 0, 0);
  bits("static fabsl -nan", s_nan, 0xc000000000000000ULL, 0x7fff);
  flag("static signbitl -nan", s_sign, 1);
  /* -0.0L: the sign alone */
  CASE("-0", -0.0L, 0x0000000000000000ULL, 0x8000);
  /* +0.0L: unchanged */
  CASE("+0", 0.0L, 0x0000000000000000ULL, 0x0000);
  /* -1.5L: 1.1b times 2^0, the exponent 16383 */
  CASE("-1.5", -1.5L, 0xc000000000000000ULL, 0xbfff);
  /* -INFINITY: the exponent all ones, the integer bit alone */
  CASE("-inf", -__builtin_infl (), 0x8000000000000000ULL, 0xffff);
  /* -__builtin_nanl(""): the quiet NaN, negated (its sign set, its payload kept) */
  CASE("-nan", -__builtin_nanl (""), 0xc000000000000000ULL, 0xffff);

  /* a negative quiet NaN with a payload, by its bits (not a constant expression: the volatile and the argument paths) */
  {
    volatile long double n = ld(0xc000000000001234ULL, 0xffff);
    bits("x nan-payload", n, 0xc000000000001234ULL, 0xffff);
    flag("signbitl x nan-payload", !!__builtin_signbitl (n), 1);
    flag("signbit x nan-payload", !!signbit (n), 1);
    bits("fabsl v nan-payload", __builtin_fabsl (n), 0xc000000000001234ULL, 0x7fff);
    bits("math fabsl v nan-payload", fabsl (n), 0xc000000000001234ULL, 0x7fff);
    bits("arg fabsl nan-payload", arg_fabsl (n), 0xc000000000001234ULL, 0x7fff);
    flag("signbitl fabsl nan-payload", !!__builtin_signbitl (__builtin_fabsl (n)), 0);
  }
  bits("arg fabsl -0", arg_fabsl (-0.0L), 0, 0);
  bits("arg fabsl -1.5", arg_fabsl (-1.5L), 0xc000000000000000ULL, 0x3fff);

  /* _Float64x is long double: x87's -0 */
  {
    volatile _Float64x v = -0.0F64x;
    bits("x f64x -0", v, 0, 0x8000);
    bits("fabsf64x v -0", __builtin_fabsf64x (v), 0, 0);
    bits("fabsf64x c -0", __builtin_fabsf64x (-0.0F64x), 0, 0);
  }

  /* _Float128 (binary128: the sign, a 15-bit exponent biased by 16383, 112 fraction bits): -0, -1.5, a negative NaN */
  WCASE(_Float128, __builtin_fabsf128, "f128 -0", -0.0F128,
        "80000000000000000000000000000000", "00000000000000000000000000000000");
  WCASE(_Float128, __builtin_fabsf128, "f128 -1.5", -1.5F128,
        "bfff8000000000000000000000000000", "3fff8000000000000000000000000000");
  WCASE(_Float128, __builtin_fabsf128, "f128 -nan", -__builtin_nanf128 (""),
        "ffff8000000000000000000000000000", "7fff8000000000000000000000000000");
  {
    /* __builtin_signbit, not <math.h>'s signbit: musl's macro takes a _Float128 as a long double, and ci's conversion of a
       binary128 NaN to x87's gives x87's default NaN, its sign set (crt's wide.ae Conv, queue 840's report: owed) */
    volatile _Float128 q = -__builtin_nanf128 ("");
    flag("signbit x f128 -nan", !!__builtin_signbit (q), 1);
    flag("signbit fabsf128 -nan", !!__builtin_signbit (__builtin_fabsf128 (q)), 0);
  }

  /* the decimal types, BID as gcc's x86-64 (the sign, then the exponent biased by 101, 398 or 6176, the coefficient): -1.5
     is 15 times 10^-1, -0.0 is 0 times 10^-1, a NaN 0x7c in its top byte; _Decimal64x is _Decimal128's format */
  WCASE(_Decimal32, __builtin_fabsd32, "d32 -1.5", -1.5DF, "b200000f", "3200000f");
  WCASE(_Decimal32, __builtin_fabsd32, "d32 -0", -0.0DF, "b2000000", "32000000");
  WCASE(_Decimal32, __builtin_fabsd32, "d32 -nan", -__builtin_nand32 (""), "fc000000", "7c000000");
  WCASE(_Decimal64, __builtin_fabsd64, "d64 -1.5", -1.5DD, "b1a000000000000f", "31a000000000000f");
  WCASE(_Decimal64, __builtin_fabsd64, "d64 -0", -0.0DD, "b1a0000000000000", "31a0000000000000");
  WCASE(_Decimal64, __builtin_fabsd64, "d64 -nan", -__builtin_nand64 (""), "fc00000000000000", "7c00000000000000");
  WCASE(_Decimal128, __builtin_fabsd128, "d128 -1.5", -1.5DL,
        "b03e000000000000000000000000000f", "303e000000000000000000000000000f");
  WCASE(_Decimal128, __builtin_fabsd128, "d128 -0", -0.0DL,
        "b03e0000000000000000000000000000", "303e0000000000000000000000000000");
  WCASE(_Decimal128, __builtin_fabsd128, "d128 -nan", -__builtin_nand128 (""),
        "fc000000000000000000000000000000", "7c000000000000000000000000000000");
  WCASE(_Decimal64x, __builtin_fabsd64x, "d64x -1.5", -1.5D64x,
        "b03e000000000000000000000000000f", "303e000000000000000000000000000f");
  WCASE(_Decimal64x, __builtin_fabsd64x, "d64x -0", -0.0D64x,
        "b03e0000000000000000000000000000", "303e0000000000000000000000000000");
  WCASE(_Decimal64x, __builtin_fabsd64x, "d64x -nan", -__builtin_nand64x (""),
        "fc000000000000000000000000000000", "7c000000000000000000000000000000");

  printf("fabsl-sign: %d failing\n", fails);
  fflush(stdout);
  if (fails) abort();
  return 0;
}
