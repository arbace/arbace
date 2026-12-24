/* ftrapv-1224: __atomic_fetch_add past INT_MAX (a control) */
#include <stdio.h>
#include <limits.h>
static int a = INT_MAX;
int main(void) {
  printf("before\n"); fflush(stdout);
  int r = __atomic_fetch_add(&a, 1, __ATOMIC_SEQ_CST); printf("%d %d\n", r, a);
  return 0;
}
