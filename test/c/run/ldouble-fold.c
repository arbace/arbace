/* ci-run verdict: exit 0. Long double constant expressions folded in x87's 80-bit format, as gcc folds them (real.cc at
   XFmode, at -O0 as at -O2), not through a double (queue 836, after-tag 58 and its addendum): `1.0L / 3` has 1/3's 64
   significant bits (ci gave the double 1/3 widened, its low 11 bits zero), `(long double)18446744073709551615ULL - 1` is
   2^64 - 2 (ci: 2^64), `0x1p-16440L * 2` the denormal 2^-16439 (ci: 0). Each constant is checked twice, static and
   automatic, against its bits derived by hand from the format (a 64-bit significand with its integer bit, a 15-bit
   exponent biased by 16383, denormals at exponent 0 with the quantum 2^-16445; rounding half to even), and against the
   same operation at run time on volatile operands (ci's q80, crt's wide.ae); a comparison, a conversion, `!` and `?:`
   of a folded value against the run time's too; queue 836's review added a denormal tie, the comma, zero sums' signs,
   the overflow threshold and an infinity or a zero divisor against operands beyond double's range (M1 to M3). Every
   value is printed by its bits (low 64, then sign and exponent) for gcc's run, owed to the oracle tier (bin/ci record-ref
   --corpus ci-run --only ldouble-fold.c). The program checks itself (abort on a difference), its output flushed before
   abort keeps every FAIL line. */
#include <stdio.h>
#include <stdlib.h>

static int fails;
static unsigned long long lo(long double x) { unsigned long long w[2]; __builtin_memcpy(w, &x, 16); return w[0]; }
static unsigned hi(long double x) { unsigned long long w[2]; __builtin_memcpy(w, &x, 16); return (unsigned)(w[1] & 0xffff); }
static unsigned long long dbits(double x) { unsigned long long w; __builtin_memcpy(&w, &x, 8); return w; }
static unsigned fbits(float x) { unsigned w; __builtin_memcpy(&w, &x, 4); return w; }

/* x's bits against the wanted low 64 and sign-and-exponent 16 */
static void bits(const char *what, long double x, unsigned long long wl, unsigned wh) {
  printf("%-12s %016llx %04x\n", what, lo(x), hi(x));
  if (lo(x) != wl || hi(x) != wh) { printf("FAIL %s: want %016llx %04x\n", what, wl, wh); fails++; }
}
/* the same value at run time */
static void same(const char *what, long double x, long double rt) {
  if (lo(x) != lo(rt) || hi(x) != hi(rt)) {
    printf("FAIL %s: %016llx %04x, at run time %016llx %04x\n", what, lo(x), hi(x), lo(rt), hi(rt)); fails++;
  }
}
static void eq(const char *what, unsigned long long got, unsigned long long want) {
  printf("%-12s %llu\n", what, got);
  if (got != want) { printf("FAIL %s: want %llu\n", what, want); fails++; }
}

/* a case: the constant expression E, folded into a static and an automatic object, its bits WL WH, at run time RT */
#define CASE(name, E, WL, WH, RT) do { static long double s_ = E; long double a_ = E; \
    bits("s " name, s_, WL, WH); bits("a " name, a_, WL, WH); same("rt " name, s_, RT); } while (0)

static long double third = 1.0L / 3;
static long double m2 = (long double)18446744073709551615ULL - 1;
static long double tiny2 = 0x1p-16440L * 2;
static unsigned long long um2 = (long double)18446744073709551615ULL - 1;
static unsigned long long u63 = 0x1p63L + 1;
static unsigned long long u64m1 = 0x1p64L - 1;
static int nottiny = !(0x1p-16440L * 2);
static int cmp64 = 1.0L + 0x1p-63L > 1.0L;
static double dthird = 1.0L / 3;
static float ftie = 1.0L + 0x1p-24L + 0x1p-60L;
static double dtie = 1.0L + 0x1p-53L + 0x1p-63L;
static long double sel = 1 ? 1.0L / 3 : 0;
static long double gsel = _Generic(1.0L / 3, long double: 1.0L / 3, default: 0);
constexpr long double cthird = 1.0L / 3;
static long double cuse = cthird * 3;

int main(void) {
  volatile long double one = 1, two = 2, three = 3, ten = 10, z = 0;
  volatile long double t40 = 0x1p-16440L, t45 = 0x1p-16445L, big = 0x1p16383L;
  volatile long double u64 = 18446744073709551615ULL;
  volatile long double inf = __builtin_infl();

  /* the item: 1/3 to 64 bits, rounded up (the bits past them 1010...) */
  CASE("third", 1.0L / 3, 0xaaaaaaaaaaaaaaabULL, 0x3ffd, one / three);
  bits("third", third, 0xaaaaaaaaaaaaaaabULL, 0x3ffd);
  CASE("third d", 1.0L / 3.0, 0xaaaaaaaaaaaaaaabULL, 0x3ffd, one / three);
  /* 0xaaaaaaaaaaaaaaab * 3 is 2^65 + 1: 1 + 2^-65, a quarter of an ulp, rounded to 1 */
  CASE("third*3", 1.0L / 3 * 3, 0x8000000000000000ULL, 0x3fff, one / three * three);
  eq("t*3==1", third * three == 1.0L, 1);
  eq("third==t", third == one / three, 1);
  eq("c third*3", 1.0L / 3 * 3 == 1.0L, 1);
  /* 0.1L is 0xcccccccccccccccd * 2^-67; times 3 0x26666666666666667, its 64 bits rounded up */
  CASE("tenth*3", 0.1L * 3, 0x999999999999999aULL, 0x3ffd, 0.1L * three);
  CASE("2/3", 2.0L / 3, 0xaaaaaaaaaaaaaaabULL, 0x3ffe, two / three);
  CASE("1/10", 1.0L / 10, 0xcccccccccccccccdULL, 0x3ffb, one / ten);

  /* the addendum: the integers at 2^64 */
  CASE("2^64-2", (long double)18446744073709551615ULL - 1, 0xfffffffffffffffeULL, 0x403e, u64 - one);
  bits("m2", m2, 0xfffffffffffffffeULL, 0x403e);
  eq("u m2", um2, 18446744073709551614ULL);
  eq("u m2 cast", (unsigned long long)((long double)18446744073709551615ULL - 1), 18446744073709551614ULL);
  CASE("2^63+1", 0x1p63L + 1, 0x8000000000000001ULL, 0x403e, 0x1p63L + one);
  eq("u 2^63+1", u63, 9223372036854775809ULL);
  eq("u 2^63+1 c", (unsigned long long)(0x1p63L + 1), 9223372036854775809ULL);
  eq("u 2^64-1", u64m1, 18446744073709551615ULL);
  eq("u 2^64-1 c", (unsigned long long)(0x1p64L - 1), 18446744073709551615ULL);
  eq("ll -2^63", (unsigned long long)(long long)(-0x1p63L), 9223372036854775808ULL);
  {
    __int128 w = (__int128)(0x1p64L + 2);
    eq("i128 hi", (unsigned long long)(w >> 64), 1);
    eq("i128 lo", (unsigned long long)w, 2);
  }

  /* the addendum: a denormal below double's range, and its neighbours */
  CASE("2^-16439", 0x1p-16440L * 2, 0x40ULL, 0, t40 * two);
  bits("tiny2", tiny2, 0x40ULL, 0);
  CASE("min denorm", 0x1p-16445L * 1, 1ULL, 0, t45 * one);
  CASE("min/2", 0x1p-16445L / 2, 0ULL, 0, t45 / two);
  CASE("min*3/2", 0x1p-16445L * 3 / 2, 2ULL, 0, t45 * three / two);
  CASE("max denorm", 0x1p-16382L - 0x1p-16445L, 0x7fffffffffffffffULL, 0, 0x1p-16382L - t45);
  CASE("-denorm", -0x1p-16440L * 2, 0x40ULL, 0x8000, -t40 * two);
  eq("!tiny2", nottiny, 0);
  eq("!tiny2 c", !(0x1p-16440L * 2), 0);
  eq("tiny2>0", 0x1p-16440L * 2 > 0, 1);
  eq("tiny2?:", (0x1p-16440L * 2) ? 1 : 2, 1);
  eq("tiny2&&", (0x1p-16440L * 2) && 1, 1);
  eq("d tiny2", dbits(0x1p-16440L * 2), 0);
  eq("d -tiny2", dbits(-0x1p-16440L * 2), 0x8000000000000000ULL);

  /* comparisons at the 64th significant bit */
  eq("1+2^-63>1", cmp64, 1);
  eq("1+2^-63>1 c", 1.0L + 0x1p-63L > 1.0L, 1);
  eq("1+2^-64==1", 1.0L + 0x1p-64L == 1.0L, 1);
  eq("1+2^-64+", 1.0L + 0x1p-64L + 0x1p-64L == 1.0L, 1);
  CASE("1+2^-64+2^-70", 1.0L + (0x1p-64L + 0x1p-70L), 0x8000000000000001ULL, 0x3fff, one + (0x1p-64L + 0x1p-70L));
  eq("(2^64-2)<", (long double)18446744073709551615ULL - 1 < (long double)18446744073709551615ULL, 1);

  /* conversions to double and float: rounded once from the 64 bits */
  eq("d third", dbits(dthird), 0x3fd5555555555555ULL);
  eq("f tie", fbits(ftie), 0x3f800001);
  eq("f tie c", fbits((float)(1.0L + 0x1p-24L + 0x1p-60L)), 0x3f800001);
  eq("d tie", dbits(dtie), 0x3ff0000000000001ULL);
  eq("d tie c", dbits((double)(1.0L + 0x1p-53L + 0x1p-63L)), 0x3ff0000000000001ULL);

  /* the specials: overflow, zeros' signs, infinities against finite values beyond double's range */
  CASE("max*2", 0x1p16383L * 2, 0x8000000000000000ULL, 0x7fff, big * two);
  CASE("-0*0", -0.0L * 0, 0ULL, 0x8000, -z * z);
  CASE("0-0", 0.0L - 0.0L, 0ULL, 0, z - z);
  CASE("-0-0", -0.0L - 0.0L, 0ULL, 0x8000, -z - z);
  CASE("1e4000/1e4000", 1e4000L / 1e4000L, 0x8000000000000000ULL, 0x3fff, (one * 1e4000L) / 1e4000L);
  eq("inf>1e4000", __builtin_infl() > 1e4000L, 1);
  eq("isinfl 1e4000", __builtin_isinfl(1e4000L), 0);
  eq("finitel 1e4000", __builtin_finitel(1e4000L * 10), 1);
  eq("isinfl ovf", __builtin_isinfl(1e4000L * 1e4000L), 1);

  /* queue 836's review, M2: a denormal tie's double rounding, the comma, a zero sum's sign, the overflow threshold */
  CASE("q*(1/2+e)", 0x1p-16445L * (0.5L + 0x1p-63L), 1ULL, 0, t45 * (0.5L + 0x1p-63L));
  eq("0||min/2", 0 || (0x1p-16445L / 2), 0);
  { long double c1 = (0, 1.0L / 3) * 1, c2 = (1, 0x1p-16440L) * 2;
    bits("comma*1", c1, 0xaaaaaaaaaaaaaaabULL, 0x3ffd); bits("comma*2", c2, 0x40ULL, 0); }
  CASE("-0+-0", -0.0L + -0.0L, 0ULL, 0x8000, -z + -z);
  CASE("-0+0", -0.0L + 0.0L, 0ULL, 0, -z + z);
  CASE("0--0", 0.0L - -0.0L, 0ULL, 0, z - -z);
  CASE("2^16383*1.5", 0x1p16383L * 1.5L, 0xc000000000000000ULL, 0x7ffe, big * 1.5L);
  CASE("max+q/4", 0x1.fffffffffffffffep16383L + 0x1p16318L, 0xffffffffffffffffULL, 0x7ffe, 0x1.fffffffffffffffep16383L + 0x1p16318L * one);
  /* M1: a zero sum of operands beyond double's range is +0, whatever the host's NaN */
  CASE("e-e", 1e4000L - 1e4000L, 0ULL, 0, (one * 1e4000L) - 1e4000L);
  CASE("-e+e", -1e4000L + 1e4000L, 0ULL, 0, -(one * 1e4000L) + 1e4000L);
  CASE("e+-e", 1e4000L + -1e4000L, 0ULL, 0, (one * 1e4000L) + -1e4000L);
  /* M3: an infinity or a zero divisor against an operand beyond double's range, as IEEE 754 (gcc's real.cc) gives it */
  CASE("inf*2^-16382", __builtin_infl() * 0x1p-16382L, 0x8000000000000000ULL, 0x7fff, inf * 0x1p-16382L);
  CASE("inf-e", __builtin_infl() - 1e4000L, 0x8000000000000000ULL, 0x7fff, inf - 1e4000L);
  CASE("e-inf", 1e4000L - __builtin_infl(), 0x8000000000000000ULL, 0xffff, 1e4000L - inf);
  CASE("e/inf", 1e4000L / __builtin_infl(), 0ULL, 0, 1e4000L / inf);
  CASE("d/0", 0x1p-16000L / 0.0L, 0x8000000000000000ULL, 0x7fff, 0x1p-16000L / z);
  CASE("-d/0", -0x1p-16000L / 0.0L, 0x8000000000000000ULL, 0xffff, -0x1p-16000L / z);
  CASE("ovf*t", 0x1p16383L * 4 * 0x1p-16382L, 0x8000000000000000ULL, 0x7fff, big * 4 * 0x1p-16382L);
  CASE("q/-0", 0x1p-16445L / -0.0L, 0x8000000000000000ULL, 0xffff, t45 / -z);
  CASE("inf*q", __builtin_infl() * 0x1p-16445L, 0x8000000000000000ULL, 0x7fff, inf * t45);
  CASE("ovf/e", (0x1p16383L * 4) / 1e4000L, 0x8000000000000000ULL, 0x7fff, (big * 4) / 1e4000L);

  /* through ?:, _Generic, constexpr */
  bits("?:", sel, 0xaaaaaaaaaaaaaaabULL, 0x3ffd);
  bits("_Generic", gsel, 0xaaaaaaaaaaaaaaabULL, 0x3ffd);
  bits("constexpr", cthird, 0xaaaaaaaaaaaaaaabULL, 0x3ffd);
  bits("constexpr*3", cuse, 0x8000000000000000ULL, 0x3fff);

  printf("ldouble-fold: %d failing\n", fails);
  fflush(stdout);
  if (fails) abort();
  return 0;
}
