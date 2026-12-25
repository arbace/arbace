/* ftrapv-1224: unary - of INT_MIN */
#include <stdio.h>
#include <limits.h>
static volatile int a = INT_MIN;
int main(void) {
  printf("before\n"); fflush(stdout);
  int r = -a; printf("%d\n", r);
  return 0;
}
