#include <stdio.h>
static int calls;
int abs(int x) { calls++; return 42; }
int main(void) {
  volatile int v = -3;
  int r = abs(v);
#if __STDC_HOSTED__
  int h = 1;
#else
  int h = 0;
#endif
  printf("%d %d %d\n", r, calls, h);
  return 0;
}
