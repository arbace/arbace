#include <stdio.h>
#include <fenv.h>
int main(void) { int r = fesetround(FE_UPWARD); double c = 1.0 / 3.0; volatile double one = 1.0, three = 3.0;
  printf("%d %.17g %.17g\n", r, c, one / three); return 0; }
