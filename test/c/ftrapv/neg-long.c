/* ftrapv-1224: unary - of LONG_MIN */
#include <stdio.h>
#include <limits.h>
static volatile long a = LONG_MIN;
int main(void) {
  printf("before\n"); fflush(stdout);
  long r = -a; printf("%ld\n", r);
  return 0;
}
