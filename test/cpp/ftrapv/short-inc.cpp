/* ftrapv-1224: short s = SHRT_MAX; s++ (a control: int arithmetic, the conversion back wraps) */
#include <stdio.h>
#include <limits.h>
static volatile short m = SHRT_MAX;
int main(void) {
  printf("before\n"); fflush(stdout);
  short s = m; s++; printf("%d\n", s);
  return 0;
}
