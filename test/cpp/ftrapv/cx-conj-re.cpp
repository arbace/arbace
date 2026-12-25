/* ftrapv-1224: ~a, INT_MIN in the real part (a control: the imaginary part alone is negated) */
#include <stdio.h>
#include <limits.h>
static volatile int m = INT_MIN;
int main(void) {
  printf("before\n"); fflush(stdout);
  __complex__ int a; __real__ a = m; __imag__ a = 0;
  __complex__ int r = ~a; printf("%d %d\n", __real__ r, __imag__ r);
  return 0;
}
