/* object-order-decided.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int g; static int n;
int s (int k) { n = n * 10 + k; g += k; return k; }
extern int d0 (int), d1 (int), d2 (int), d3 (int), d4 (int), d5 (int), d6 (int), d7 (int), d8 (int), d9 (int), d10 (int), d11 (int), d12 (int);
int main (void) {
  int (*const d[]) (int) = { d0, d1, d2, d3, d4, d5, d6, d7, d8, d9, d10, d11, d12 };
  for (unsigned i = 0; i < sizeof d / sizeof *d; i++) { g = 1; n = 0; int v = d[i] (5); printf ("%u: %d %d\n", i, v, n); }
  return 0;
}
