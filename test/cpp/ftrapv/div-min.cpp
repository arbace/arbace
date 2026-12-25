/* ftrapv-1224: INT_MIN / -1 (a control: SIGFPE, no -ftrapv check) */
#include <stdio.h>
#include <limits.h>
static volatile int a = INT_MIN, b = -1;
int main(void) {
  printf("before\n"); fflush(stdout);
  int r = a / b; printf("%d\n", r);
  return 0;
}
