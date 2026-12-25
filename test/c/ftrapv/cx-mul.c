/* ftrapv-1224: a * (b + b) of __complex__ int */
#include <stdio.h>
#include <limits.h>
static volatile int m = 65536;
int main(void) {
  printf("before\n"); fflush(stdout);
  __complex__ int a, b; __real__ a = m; __imag__ a = 0; __real__ b = m / 2; __imag__ b = 0;
  __complex__ int r = a * (b + b); printf("%d %d\n", __real__ r, __imag__ r);
  return 0;
}
