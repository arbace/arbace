/* ftrapv-1224: __complex__ int a + b, the real part past INT_MAX */
#include <stdio.h>
#include <limits.h>
static volatile int m = INT_MAX;
int main(void) {
  printf("before\n"); fflush(stdout);
  __complex__ int a, b; __real__ a = m; __imag__ a = 0; __real__ b = 1; __imag__ b = 0;
  __complex__ int r = a + b; printf("%d %d\n", __real__ r, __imag__ r);
  return 0;
}
