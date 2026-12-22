/* A long double converted to a 128-bit integer (queue 864, round 15; 818-D1's refusal left): as ci converts it (crt's
   Conv of x87's extended to s128 or u128: the value truncated toward zero, then saturated to the type's range, an infinity
   or a NaN the end of its sign's side; x87's default NaN is negative), c2r_rt's f80_to_i128 and f80_to_u128. Every value is
   computed at run time (a volatile's), so no constant fold takes part; each 128-bit result prints as its two halves. */
#include <stdio.h>

static void show(const char *what, long double x) {
  __int128 s = (__int128)x;
  unsigned __int128 u = (unsigned __int128)x;
  printf("%-6s s %016llx%016llx u %016llx%016llx\n", what, (unsigned long long)(s >> 64), (unsigned long long)s,
         (unsigned long long)(u >> 64), (unsigned long long)u);
}

int main(void) {
  volatile long double one = 1.0L, zero = 0.0L, big = 1e20L, huge = 1e40L, tiny = 0x1p-16440L;
  show("one", one);
  show("frac", one * 123.875L);
  show("neg", -one * 0.75L);
  show("negi", -one * 1.5L);
  show("big", big);
  show("-big", -big);
  show("2^64", one * 18446744073709551616.0L);
  show("2^126", one * 0x1p126L);
  show("2^127", one * 0x1p127L);
  show("-2^127", -one * 0x1p127L);
  show("2^128-", one * 0x1.fffffffffffffffep127L);
  show("2^128", one * 0x1p128L);
  show("huge", huge);
  show("-huge", -huge);
  show("inf", one / zero);
  show("-inf", -one / zero);
  show("nan", zero / zero);
  show("tiny", tiny);
  show("-0", -zero);
  printf("%d\n", (int)((__int128)(big * 3) / (__int128)1000000000000LL));
  return 0;
}
