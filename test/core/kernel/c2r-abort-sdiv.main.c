/* The hosted harness of c2r-abort-sdiv.c (queue 883): abort defined here, external and returning, and a division by the TU's
   zero, c2r_rt's sdiv. Arbace's own, EPL-1.0. */
#include <stdio.h>

int tu_get(void);

void abort(void) { puts("abort returned"); }

int main(void) {
  int a = 7;
  printf("%d\n", a / tu_get());
  return 0;
}
