/* The hosted harness of c2r-abort-null.c (queue 883): a call through a null function pointer, c2r_rt's null_call. Arbace's own,
   EPL-1.0. */
#include <stdio.h>

extern int tu_aborts;
static void (*hook)(void);

int main(void) {
  printf("%d\n", tu_aborts);
  hook();
  printf("%d\n", tu_aborts);
  return 0;
}
