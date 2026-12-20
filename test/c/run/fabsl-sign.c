/* ci-run verdict: exit 0. A wide fabs clears the sign bit, as gcc's does (queue 840, after-tag 61): fabs is a bit operation
   on every value (IEEE 754 abs), so fabsl(-0.0L) is +0 and the fabs of a NaN with its sign set is that NaN, its payload kept,
   with the sign clear. ci lowered __builtin_fabsl (and fabsf128, fabsd32/64/128) as `x < 0 ? -x : x`, which kept the sign
   of -0 (-0 < 0 is false) and of a negative NaN (the comparison is false), and __builtin_signbitl as `x < 0 || (x == 0 &&
   1/x < 0)`, which gave 0 for a negative NaN. Each long double result is checked against its bits derived by hand from
   x87's 80-bit format (the low 64 bits, then the sign and the 15-bit exponent; fabs keeps both but the sign), for a
   constant operand and for a volatile one, through the builtin and through <math.h>'s fabsl; signbit of each operand and of
   each result; _Float128's and _Decimal64's fabs against the operand's own bits with the top bit cleared. Every value is
   printed by its bits for gcc's run, owed to the oracle tier (bin/ci record-ref --corpus ci-run --only fabsl-sign.c). The
   program checks itself (abort on a difference), its output flushed before abort keeps every FAIL line. */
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

/* _Float128 and _Decimal64: the fabs is the operand's bits with the top bit cleared */
static void wide_bits(const char *what, const void *got, const void *x, int n) {
  unsigned char g[16], w[16];
  __builtin_memcpy(g, got, n);
  __builtin_memcpy(w, x, n);
  w[n - 1] &= 0x7f;
  printf("%-24s", what);
  for (int i = n - 1; i >= 0; i--) printf("%02x", g[i]);
  printf("\n");
  if (__builtin_memcmp(g, w, n)) { printf("FAIL %s: want the operand with its top bit cleared\n", what); fails++; }
}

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

  /* _Float128: -0 and a negative NaN */
  {
    volatile _Float128 z = -0.0F128, q = -__builtin_nanf128 ("");
    _Float128 fz = __builtin_fabsf128 (z), fq = __builtin_fabsf128 (q), x;
    x = z; wide_bits("fabsf128 -0", &fz, &x, 16);
    x = q; wide_bits("fabsf128 -nan", &fq, &x, 16);
    /* __builtin_signbit, not <math.h>'s signbit: musl's macro takes a _Float128 as a long double, and ci's conversion of a
       binary128 NaN to x87's gives x87's default NaN, its sign set (crt's wide.ae Conv, queue 840's report: owed) */
    flag("signbit fabsf128 -0", !!__builtin_signbit (fz), 0);
    flag("signbit fabsf128 -nan", !!__builtin_signbit (fq), 0);
    flag("signbit x f128 -nan", !!__builtin_signbit (q), 1);
    _Float128 cz = __builtin_fabsf128 (-0.0F128);
    x = -0.0F128; wide_bits("fabsf128 c -0", &cz, &x, 16);
  }
  /* _Decimal64: -0 */
  {
    volatile _Decimal64 d = -0.0DD;
    _Decimal64 fd = __builtin_fabsd64 (d), x = d;
    wide_bits("fabsd64 -0", &fd, &x, 8);
  }

  printf("fabsl-sign: %d failing\n", fails);
  fflush(stdout);
  if (fails) abort();
  return 0;
}
