/* ftrapv-1224: signed char + signed char: promoted to int, no int overflow (a control), the narrowing conversion's wrap */
#include <stdio.h>
#include <limits.h>
static volatile signed char a = 127, b = 1;
int main(void) {
  printf("before\n"); fflush(stdout);
  signed char r = a + b; printf("%d\n", r);
  return 0;
}
