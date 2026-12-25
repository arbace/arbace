/* ftrapv-1224: long x -= 1 at LONG_MIN */
#include <stdio.h>
#include <limits.h>
static volatile long m = LONG_MIN;
int main(void) {
  printf("before\n"); fflush(stdout);
  long x = m; x -= 1; printf("%ld\n", x);
  return 0;
}
