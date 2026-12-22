/* ci-run verdict: exit 0. A NaN builtin's payload kept through a negation and a cast, in a static initializer and in code
   (the 12-22 sweep's row 14, review-c2r-481-1222's finding 7): `static long double s = -__builtin_nanl ("0x123")` and a
   static `(double)__builtin_nanl ("0x12345678")` were the checker's double NaN, payload 0. gcc folds both: real.cc's
   real_arithmetic negates by the sign alone, real_convert keeps the significand's top bits (encode_ieee_extended: the
   integer bit, the quiet bit, the payload's 0x123; encode_ieee_double: x87's 63 fraction bits' top 52, 0x2468a under the
   quiet bit). Checks itself against those bits, derived from gcc-15.2.0's real.cc (its run on x86-64 to confirm). */
#include <stdio.h>
#include <string.h>
static int bad;
static void ld(const char *what, const void *p, unsigned se, unsigned long long m) {
  unsigned long long gm; unsigned short gse; memcpy(&gm, p, 8); memcpy(&gse, (const char *)p + 8, 2);
  if (gm != m || gse != se) { printf("BAD %s: %04x %016llx, want %04x %016llx\n", what, gse, gm, se, m); bad = 1; }
  else printf("%s: %04x %016llx\n", what, gse, gm);
}
static void d64(const char *what, double d, unsigned long long b) {
  unsigned long long g; memcpy(&g, &d, 8);
  if (g != b) { printf("BAD %s: %016llx, want %016llx\n", what, g, b); bad = 1; } else printf("%s: %016llx\n", what, g);
}
static long double s = -__builtin_nanl("0x123");
static long double sp = +__builtin_nanl("0x123");
static double sd = (double)__builtin_nanl("0x12345678");
static double sdn = -__builtin_nan("0x5");
int main(void) {
  ld("static -nanl", &s, 0xffff, 0xc000000000000123ull);
  ld("static +nanl", &sp, 0x7fff, 0xc000000000000123ull);
  d64("static (double)nanl", sd, 0x7ff800000002468aull);
  d64("static -nan", sdn, 0xfff8000000000005ull);
  volatile long double v = -__builtin_nanl("0x123");
  long double vv = v;
  ld("auto -nanl", &vv, 0xffff, 0xc000000000000123ull);
  volatile double vd = (double)-__builtin_nanl("0x12345678");
  d64("auto (double)-nanl", vd, 0xfff800000002468aull);
  return bad;
}
