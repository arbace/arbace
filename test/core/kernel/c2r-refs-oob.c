// C has no answer here (SPEC.md §15.7.2): n is one more than the array has. The raw pointer reads the neighbour; the slice stops.
// c2r-ref: total.v slice
// c2r-refs: panics
#include <stdio.h>
static int total(const int *v, int n) { int t = 0; for (int i = 0; i < n; i++) t += v[i]; return t; }
int main(int argc, char **argv) {
  int v[4] = {1, 2, 3, 4};
  printf("%d\n", total(v, 4));
  fflush(stdout);
  printf("%d\n", total(v, 4 + argc) > 0);
  return 0;
}
