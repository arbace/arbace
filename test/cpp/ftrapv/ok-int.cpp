/* ftrapv-1224: no overflow: INT_MAX - 1 + 1 (a control) */
#include <stdio.h>
#include <limits.h>
static volatile int a = INT_MAX - 1, b = 1;
int main(void) {
  printf("before\n"); fflush(stdout);
  int r = a + b; printf("%d\n", r);
  return 0;
}
