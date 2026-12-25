/* ftrapv-1224: *= past LLONG_MAX */
#include <stdio.h>
#include <limits.h>
static volatile long long a = LLONG_MAX, b = 2;
int main(void) {
  printf("before\n"); fflush(stdout);
  long long x = a; x *= b; printf("%lld\n", x);
  return 0;
}
