/* Item 481's fix round (the non-author review's Q3, its probe rv481-fold.c): long double constant expressions in static
   initializers the checker folds where the run time could not (an invalid operation's NaN, a saturating conversion), as
   gcc and ci fold them. gcc 15.2 at -O0 and -O2 prints these lines (the queue's data/rv481-order). Controls f80-fold and
   f80-fold-cmp (818-D3's: the operation, or the conversion, at run time, the statics' initializers no longer constant:
   refused by this file's pins).
   c2r-run: equal */
#include <stdio.h>

static void show(const char *what, long double x) {
  unsigned long long w[2] = { 0, 0 };
  __builtin_memcpy(w, &x, 10);
  printf("%-10s %016llx %04x %.17g\n", what, w[0], (unsigned)(w[1] & 0xffff), (double)x);
}

static long double s_infinf = __builtin_infl() - __builtin_infl();
static long double s_zinf = 0.0L * __builtin_infl();
static long double s_zz = 0.0L / 0.0L;
static long double s_nan1 = __builtin_nanl("") + 1.0L;
static int s_i = (int)1e30L;
static short s_s = (short)1e10L;
static long long s_ll = (long long)__builtin_nanl("");
static unsigned long long s_ull = (unsigned long long)-1.0L;
static unsigned s_u = (unsigned)-1.0L;
static double s_d = (double)(__builtin_infl() - __builtin_infl());

int main(void) {
  show("s_infinf", s_infinf);
  show("s_zinf", s_zinf);
  show("s_zz", s_zz);
  show("s_nan1", s_nan1);
  printf("s_ints %d %d %lld %llu %u %.17g\n", s_i, s_s, s_ll, s_ull, s_u, s_d);
  long double l1 = __builtin_nanl("") + 1.0L;
  long double l2 = __builtin_nanl("") * 2.0L;
  long double l3 = 1.0L / 3 - 0.333333333333333333342L;
  long double l4 = (1.0L + 0x1p-63L) - 1.0L;
  show("l1", l1);
  show("l2", l2);
  show("l3", l3);
  show("l4", l4);
  printf("cmp %d %d %d\n", __builtin_nanl("") + 1.0L != 0, (double)(__builtin_nanl("") + 1.0L) != 0, !(0x1p-16445L * 0.5L));
  return 0;
}
