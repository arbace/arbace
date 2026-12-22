/* The hosted harness of c2r-reserved-raise.c (queue 887): a call through a null function pointer, c2r_rt's null_call.
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static void (*hook)(void);

int main(void) {
  printf("0\n");
  hook();
  printf("1\n");
  return 0;
}
