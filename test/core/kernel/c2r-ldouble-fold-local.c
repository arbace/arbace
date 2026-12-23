/* Item 481's fix round (the non-author review's Q3, its probe rv481-foldl.c): long double constant expressions with NaN
   operands in a function, folded as the checker folds them (wide-op: a NaN operand the value, ra's before rb's, quieted,
   with its own sign), where x87's rule at run time takes the larger significand, equal ones the positive (`-nan + nan`).
   gcc 15.2 at -O0 and -O2 folds l1, l2 and l3 as ci (the queue's data/rv481-order); l4 and l5 are ci's, not yet run on gcc.
   Control f80-fold (818-D3's: the arithmetic at run time).
   c2r-run: equal */
#include <stdio.h>

static void show(const char *what, long double x) {
  unsigned long long w[2] = { 0, 0 };
  __builtin_memcpy(w, &x, 10);
  printf("%-10s %016llx %04x %.17g\n", what, w[0], (unsigned)(w[1] & 0xffff), (double)x);
}

int main(void) {
  long double l1 = __builtin_nanl("") + 1.0L;
  long double l2 = __builtin_nanl("") * 2.0L;
  long double l3 = 1.0L / 3 - 0.333333333333333333342L;
  long double l4 = -__builtin_nanl("") + __builtin_nanl("");
  long double l5 = __builtin_nanl("") + -__builtin_nanl("");
  show("l1", l1);
  show("l2", l2);
  show("l3", l3);
  show("l4", l4);
  show("l5", l5);
  return 0;
}
