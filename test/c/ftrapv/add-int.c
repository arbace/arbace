/* ftrapv-1224: signed int +, past INT_MAX through volatile operands */
#include <stdio.h>
#include <limits.h>
static volatile int a = INT_MAX, b = 1;
int main(void) {
  printf("before\n"); fflush(stdout);
  int r = a + b; printf("%d\n", r);
  return 0;
}
