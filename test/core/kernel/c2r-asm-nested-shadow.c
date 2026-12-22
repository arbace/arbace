/* K3-S6's harder shims, 865's fix round (doc/core/SPEC.md §15.18; the non-author review's F1): a nested function's outlined
   asm statement naming its enclosing function's local g, which hides the file-scope g. outline-stmt finds an operand by
   name among the function's own declarations, then the unit's objects: the enclosing function's g is neither, so at
   37575845e the shim was passed the file-scope g (the Rust's run 9.000 2.000 ..., ci's 9.000 4.000 1: run=differs). A
   nested function's operand named as another function of its tree's object is refused by name. ci prints
   `9.000 4.000 1`. Expected: refused c2r-asm, inner's reason pinned.
   c2r-expect: inner c2r-asm the asm operand g in a nested function, a name another function of its tree declares (an enclosing function's object): not yet outlined
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int calls;
static double g = 4.0;
static void tick(void) { calls++; }

static double outer(double v) {
  double g = v;
  double inner(void) {
    double r;
    tick();
    __asm__("fsqrt" : "=t"(r) : "0"(g));
    return r;
  }
  return inner();
}

int main(void) {
  double a = outer(81.0);
  printf("%.3f %.3f %d\n", a, g, calls);
  return 0;
}
