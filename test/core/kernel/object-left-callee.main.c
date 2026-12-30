/* object-left-callee.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
long double whole(long double), halves(long double);
int counted(int);
double narrow(double);
int main(void) {
  for (int i = -3; i < 4; i++) printf("%d: %.6f %.6f %.6f %d\n", i, (double)whole(i * 1.5L), (double)halves(i * 1.5L), narrow(i * 1.5), counted(i));
  return 0;
}
