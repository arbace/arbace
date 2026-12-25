/* ftrapv-1224: prefix -- past LONG_MIN */
#include <stdio.h>
#include <limits.h>
static volatile long a = LONG_MIN;
int main(void) {
  printf("before\n"); fflush(stdout);
  long x = a; --x; printf("%ld\n", x);
  return 0;
}
