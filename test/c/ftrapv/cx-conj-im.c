/* ftrapv-1224: ~a, INT_MIN in the imaginary part (by the same rule as cx-conj-re) */
#include <stdio.h>
#include <limits.h>
static volatile int m = INT_MIN;
int main(void) {
  printf("before\n"); fflush(stdout);
  __complex__ int a; __real__ a = 0; __imag__ a = m;
  __complex__ int r = ~a; printf("%d %d\n", __real__ r, __imag__ r);
  return 0;
}
