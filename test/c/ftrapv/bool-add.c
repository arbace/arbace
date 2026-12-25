/* ftrapv-1224: an int + a _Bool past INT_MAX */
#include <stdio.h>
#include <limits.h>
static volatile int m = INT_MAX; static volatile _Bool t = 1;
int main(void) {
  printf("before\n"); fflush(stdout);
  int r = m + t; printf("%d\n", r);
  return 0;
}
