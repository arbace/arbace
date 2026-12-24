/* ftrapv-1224: int x += 1u at INT_MAX (a control: unsigned arithmetic) */
#include <stdio.h>
#include <limits.h>
static volatile int m = INT_MAX;
int main(void) {
  printf("before\n"); fflush(stdout);
  int x = m; x += 1u; printf("%d\n", x);
  return 0;
}
