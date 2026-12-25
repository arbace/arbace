/* ftrapv-1224: postfix ++ past INT_MAX */
#include <stdio.h>
#include <limits.h>
static volatile int a = INT_MAX;
int main(void) {
  printf("before\n"); fflush(stdout);
  int x = a; x++; printf("%d\n", x);
  return 0;
}
