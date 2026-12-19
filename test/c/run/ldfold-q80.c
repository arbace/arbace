/* ci-run verdict: exit 0. Long double constant expressions folded in long double's own precision, x87's extended format (a
   64-bit significand) on x86-64, as gcc folds them (queue 814, review 805's P3; doc/c/SPEC.md §8.3): each folded constant
   (in a function and in a static initializer) has the bits of the same operation at run time on volatile operands, and
   2.0L/3.0L the significand 0xaaaaaaaaaaaaaaab, exponent 0x3ffe, worked out by hand (2/3 = 0.1010...b, its 65th bit 1 with
   more after it: rounded up). The sums 1.0L + 0x1p-63L and 0.1L + 0.2L and the quotient (2^64-1)/(2^64-3) differ from their
   double folding in the last places (1.0L + 0x1p-63L is 1 + 2^-63, whose double is 1); a negative quotient and two
   subnormal results (a quotient and a product, rounded at the format's smallest exponent) fold as they run. A constant
   conditional (and GNU's `a ?: b`) keeps its chosen arm's exact value (review 814's M3: `1 ? 2.0L/3.0L : 0.0L` had the
   double's significand), a double arm's converted exactly. Checks itself: a difference prints BAD and returns 1. */
#include <stdio.h>
#include <string.h>
union q80 { long double v; struct { unsigned long long m; unsigned short se; } b; };
static int bad;
static void same(const char *what, long double folded, long double run) {
  union q80 x, y;
  memset(&x, 0, sizeof x); memset(&y, 0, sizeof y);
  x.v = folded; y.v = run;
  int ok = x.b.m == y.b.m && x.b.se == y.b.se;
  printf("%s %04x %016llx%s\n", what, x.b.se, x.b.m, ok ? "" : " BAD");
  if (!ok) { printf("  at run time %04x %016llx\n", y.b.se, y.b.m); bad++; }
}
static const long double s_third = 2.0L / 3.0L;
static const long double s_sum = 1.0L + 0x1p-63L;
static const long double s_cond = 1 ? 2.0L / 3.0L : 0.0L;
int main(void) {
  volatile long double two = 2.0L, three = 3.0L, one = 1.0L, ulp = 0x1p-63L, p1 = 0.1L, p2 = 0.2L,
    big = 18446744073709551615.0L, big3 = 18446744073709551613.0L,
    tiny = 0x1p-16440L, t1 = 0x1p-16000L, t2 = 0x1p-400L;
  volatile double d1 = 0.1;
  same("2.0L/3.0L", 2.0L / 3.0L, two / three);
  same("static 2.0L/3.0L", s_third, two / three);
  same("1.0L+0x1p-63L", 1.0L + 0x1p-63L, one + ulp);
  same("static 1.0L+0x1p-63L", s_sum, one + ulp);
  same("0.1L+0.2L", 0.1L + 0.2L, p1 + p2);
  same("(2^64-1)/(2^64-3)", 18446744073709551615.0L / 18446744073709551613.0L, big / big3);
  same("2.0L*3.0L-0.1L", 2.0L * 3.0L - 0.1L, two * three - p1);
  same("-2.0L/3.0L", -2.0L / 3.0L, -two / three);
  same("0x1p-16440L/3.0L", 0x1p-16440L / 3.0L, tiny / three);
  same("0x1p-16000L*0x1p-400L", 0x1p-16000L * 0x1p-400L, t1 * t2);
  same("1 ? 2.0L/3.0L : 0.0L", 1 ? 2.0L / 3.0L : 0.0L, two / three);
  same("static 1 ? 2.0L/3.0L : 0.0L", s_cond, two / three);
  same("1 ? 0.1L : 0.2L", 1 ? 0.1L : 0.2L, p1);
  same("0 ? 1 : 0.1L", 0 ? 1 : 0.1L, p1);
  same("2.0L/3.0L ?: 0.0L", 2.0L / 3.0L ?: 0.0L, two / three);
  same("1 ? 0.1 : 0.2L", 1 ? 0.1 : 0.2L, (long double)d1);
  union q80 t; memset(&t, 0, sizeof t); t.v = 2.0L / 3.0L;
  if (t.b.m != 0xaaaaaaaaaaaaaaabULL || t.b.se != 0x3ffe) { printf("2.0L/3.0L is not 0x3ffe aaaaaaaaaaaaaaab BAD\n"); bad++; }
  union q80 u; memset(&u, 0, sizeof u); u.v = 1.0L + 0x1p-63L;
  if (u.b.m != 0x8000000000000001ULL || u.b.se != 0x3fff) { printf("1.0L+0x1p-63L is not 0x3fff 8000000000000001 BAD\n"); bad++; }
  return bad ? 1 : 0;
}
