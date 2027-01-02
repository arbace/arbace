/* What a classifying builtin is given is brought to the type the builtin names first (doc/c/SPEC.md §7.9, builtin-args-0102), in a function printed as plain Go too: a kitchen scale's display, whose
   loads come as other kinds of number than it asks for. Fault own-type: each asked as it stands. gcc 15.2.0's output at -O0 and -O2 in cgo-own-types.gcc. Arbace's own. */
#include <stdio.h>
static int weighed;
static double next(double d) { weighed++; return d; }
static int narrow(double d) { return !!__builtin_isinff(d) + !!__builtin_isnanf(d) * 2 + !!__builtin_signbitf(d) * 4; }
static int whole(long n) { return !!__builtin_signbitl(n) + !!__builtin_isinff(n) * 2 + !!__builtin_signbit((double)n) * 4 + !!__builtin_isnanl(n) * 8; }
static int broad(long double l) { return !!__builtin_isinff(l) + !!__builtin_isinfl(l) * 2 + !!__builtin_signbitf(l) * 4 + !!__builtin_isnanf(l) * 8; }
static int bits(double d, float f, long double l) { return __builtin_popcount(d) + __builtin_ctzll(f) * 100 + __builtin_clzl(l) * 10000; }
static int once(double d) { return !!__builtin_isinff(next(d)) * 10 + weighed; }
static int likely(double d) { return __builtin_expect(d, 0) ? 1 : 2; }
int main(void) {
  double loads[] = {2.5, -0.0, 1e300, -1e300, 1e-320};
  for (int i = 0; i < 5; i++)
    printf("%d %d %d %d\n", narrow(loads[i]), broad(loads[i]), once(loads[i]), likely(loads[i] < 1e18 && loads[i] > -1e18 ? loads[i] : 0.5));
  printf("%d %d %d %d\n", whole(-2), whole(7), broad(-1e4000L), bits(77.9, 40.5f, 9.75L));
  return 0;
}
