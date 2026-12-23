// C has no answer here either: a null-able parameter read without its test. Rust stops at unwrap.
// c2r-ref: first.p ref null
// c2r-refs: panics
#include <stdio.h>
static int first(const int *p, int test) { if (test && !p) return 0; return *p; }
int main(void) {
  int x = 7;
  printf("%d %d\n", first(&x, 1), first(0, 1));
  fflush(stdout);
  return first(0, 0);
}
