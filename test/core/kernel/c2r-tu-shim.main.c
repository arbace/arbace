/* The hosted harness of c2r-tu-shim.c (queue 817's review, H1 and M1): a static sq of its own, holding an asm statement too,
   and the TU's external functions called through their declarations. Arbace's own, EPL-1.0. */
#include <stdio.h>

static double sq(double v) {
  double r;
  __asm__("fsqrt" : "=t"(r) : "0"(v));
  return r + 100.0;
}

double tu_root(double v);
double tu_sq(double v);

int main(void) {
  printf("%.3f %.3f %.3f\n", sq(16.0), tu_root(9.0), tu_sq(25.0));
  return 0;
}
