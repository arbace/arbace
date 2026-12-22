/* queue 867's finding: C's builder has no __builtin_frexpf (llvmi's composed path lowers llvm.frexp.f32 to it): on ci,
   "flatrun: fault: undefined function __builtin_frexpf". gcc -O0 frexpf.c -lm && ./a.out prints "0.75 2 0.625 4". */
#include <stdio.h>
int main(void) {
  int e1, e2;
  float f = __builtin_frexpf(3.0f, &e1);
  long double l = __builtin_frexpl(10.0L, &e2);
  printf("%g %d %g %d\n", (double)f, e1, (double)l, e2);
  return 0;
}
