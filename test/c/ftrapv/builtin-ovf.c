/* ftrapv-1224: __builtin_add_overflow (a control: no abort) */
#include <stdio.h>
#include <limits.h>
static volatile int a = INT_MAX, b = 1;
int main(void) {
  printf("before\n"); fflush(stdout);
  int r; int o = __builtin_add_overflow(a, b, &r); printf("%d %d\n", o, r);
  return 0;
}
