/* ftrapv-1224: signed long - */
#include <stdio.h>
#include <limits.h>
static volatile long a = LONG_MIN, b = 1;
int main(void) {
  printf("before\n"); fflush(stdout);
  long r = a - b; printf("%ld\n", r);
  return 0;
}
