/* ftrapv-1224: unsigned + past UINT_MAX (a control: wraps) */
#include <stdio.h>
#include <limits.h>
static volatile unsigned a = UINT_MAX, b = 1;
int main(void) {
  printf("before\n"); fflush(stdout);
  unsigned r = a + b; printf("%u\n", r);
  return 0;
}
