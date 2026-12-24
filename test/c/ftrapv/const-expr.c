/* ftrapv-1224: INT_MAX + 1 as a constant expression (folded) */
#include <stdio.h>
#include <limits.h>

int main(void) {
  printf("before\n"); fflush(stdout);
  int r = INT_MAX + 1; printf("%d\n", r);
  return 0;
}
