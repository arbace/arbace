/* ftrapv-1224: signed long long + */
#include <stdio.h>
#include <limits.h>
static volatile long long a = LLONG_MAX, b = 1;
int main(void) {
  printf("before\n"); fflush(stdout);
  long long r = a + b; printf("%lld\n", r);
  return 0;
}
