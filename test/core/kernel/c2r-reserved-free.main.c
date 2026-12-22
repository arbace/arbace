/* The hosted harness of c2r-reserved-free.c (queue 887): an alloca released at its function's exit, c2r_rt's release (a
   free of each block). Arbace's own, EPL-1.0. */
#include <stdio.h>

extern int tu_frees;

static int use(int n) {
  char *p = __builtin_alloca(n);
  p[0] = (char)n;
  return p[0];
}

int main(void) {
  int r = use(8);
  printf("%d %d\n", r, tu_frees);
  return 0;
}
