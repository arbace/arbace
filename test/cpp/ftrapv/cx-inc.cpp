/* ftrapv-1224: a++ of a __complex__ int whose real part is INT_MAX */
#include <stdio.h>
#include <limits.h>
static volatile int m = INT_MAX;
int main(void) {
  printf("before\n"); fflush(stdout);
  __complex__ int a; __real__ a = m; __imag__ a = 0;
  a++; printf("%d %d\n", __real__ a, __imag__ a);
  return 0;
}
