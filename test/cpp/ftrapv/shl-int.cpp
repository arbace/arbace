/* ftrapv-1224: x << k past INT_MAX (a control: shifts are not checked) */
#include <stdio.h>
#include <limits.h>
static volatile int m = INT_MAX, k = 1;
int main(void) {
  printf("before\n"); fflush(stdout);
  int x = m; int r = x << k; printf("%d\n", r);
  return 0;
}
