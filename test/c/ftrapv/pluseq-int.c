/* ftrapv-1224: += past INT_MAX */
#include <stdio.h>
#include <limits.h>
static volatile int a = INT_MAX, b = 2;
int main(void) {
  printf("before\n"); fflush(stdout);
  int x = a; x += b; printf("%d\n", x);
  return 0;
}
