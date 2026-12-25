/* ftrapv-1224: INT_MAX + 1 through a plain local (what gcc's folding does at -O2) */
#include <stdio.h>
#include <limits.h>

int main(void) {
  int a = INT_MAX;
  printf("before\n"); fflush(stdout);
  int r = a + 1; printf("%d\n", r);
  return 0;
}
