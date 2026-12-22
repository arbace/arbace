/* K2's c2r, GNU's nested functions (doc/core/SPEC.md §15.3; 768b's review of queue 753, its probe n01): an owner re-entered through
   a function pointer whose only address-taking is a file-scope initializer (H1): refused c2r-nested, the initializer's address
   counted in the call graph's taken functions (ci prints walk 60; one static per activation printed walk 0).
   c2r-refused: c2r-nested
   Arbace's own, EPL-1.0. */
#include <stdio.h>
static int walk(int n);
static int (*fp)(int) = walk;
static int walk(int n) {
  int depth = n;
  int here(void) { return depth * 10; }
  if (n == 0) return here();
  int r = fp(n - 1);
  return r + here();
}
int main(void) { printf("walk %d\n", walk(3)); return 0; }
