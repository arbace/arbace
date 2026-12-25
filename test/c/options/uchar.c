#include <stdio.h>
#include <limits.h>
int main(void) {
  volatile int v = 200; char c = (char)v;
#ifdef __CHAR_UNSIGNED__
  int m = 1;
#else
  int m = 0;
#endif
  printf("%d %d %d %d %d\n", c, c < 0, '\xff', CHAR_MIN, m);
  return 0;
}
