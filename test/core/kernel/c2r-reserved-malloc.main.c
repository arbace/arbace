/* The hosted harness of c2r-reserved-malloc.c (queue 887): an alloca, c2r_rt's alloca (a block of malloc's). Arbace's own,
   EPL-1.0. */
#include <stdio.h>

extern int tu_mallocs;

int main(void) {
  char *p = __builtin_alloca(32);
  p[0] = 'a';
  p[1] = 0;
  printf("%s %d\n", p, tu_mallocs);
  return 0;
}
