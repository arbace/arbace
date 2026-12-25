/* ftrapv-1224: short += 1 at SHRT_MAX: int arithmetic, the conversion back wraps (a control) */
#include <stdio.h>
#include <limits.h>
static volatile short a = SHRT_MAX;
int main(void) {
  printf("before\n"); fflush(stdout);
  short x = a; x += 1; printf("%d\n", x);
  return 0;
}
