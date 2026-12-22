/* K2's c2r, a nested function refused (doc/core/SPEC.md §15.2's c2r-nested; queue 753): walk is active twice at once
   (it calls itself), and its nested function names walk's own local depth, so each activation needs its own frame, reached by
   gcc's static chain or trampoline. A static of the module would be one object for both activations: refused, the function
   named with its cause.
   c2r-refused: c2r-nested
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int walk(int n) {
  int depth = n;
  int here(void) { return depth * 10; }
  if (n == 0) return here();
  return walk(n - 1) + here();
}

int main(void) {
  printf("walk %d\n", walk(3));
  return 0;
}
