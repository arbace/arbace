/* __int128 at its ends, where C as ci runs it and Rust's own operators part (doc/core/SPEC.md §15.3, op-corners-1223): the
   least value divided by -1 is itself and its remainder 0 (libgcc's __divti3 and __modti3 trap for a zero divisor alone,
   and so crt's Div), where a 64-bit division is SIGFPE; a double converted to a 128-bit integer saturates, a NaN as its sign's
   infinity (crt's WFromFloat64), and unsigned __int128 holds every double below 2^128, those of 2^127 and more too. Every
   value is a volatile's, so no constant fold takes part.
   c2r-run: equal */
#include <stdio.h>

typedef __int128 i128;
typedef unsigned __int128 u128;

static void show(const char *what, u128 x) { printf("%-10s %016llx%016llx\n", what, (unsigned long long)(x >> 64), (unsigned long long)x); }

static void of(const char *what, double x) {
  printf("%s: ", what); show("s", (u128)(i128)x);
  printf("%s: ", what); show("u", (u128)x);
}

int main(void) {
  volatile i128 min = (i128)((u128)1 << 127), one = -1, seven = 7;
  volatile double d = 1.0, zero = 0.0;
  show("min/-1", (u128)(min / one)); show("min%-1", (u128)(min % one)); show("min/7", (u128)(min / seven)); show("min%7", (u128)(min % seven));
  show("7/-1", (u128)(seven / one)); show("7%-1", (u128)(seven % one));
  of("1.5", d * 1.5); of("-1.5", d * -1.5); of("2^126", d * 0x1p126); of("2^127", d * 0x1p127); of("-2^127", d * -0x1p127);
  of("2.5e38", d * 2.5e38); of("-2.5e38", d * -2.5e38); of("2^128", d * 0x1p128); of("1e40", d * 1e40); of("-1e40", d * -1e40);
  of("inf", d / zero); of("-inf", -d / zero); of("-nan", zero / zero); of("nan", -(zero / zero));
  return 0;
}
