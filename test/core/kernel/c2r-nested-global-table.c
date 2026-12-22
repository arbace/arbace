/* K2's c2r, GNU's nested functions (doc/core/SPEC.md §15.3; 768b's review of queue 753, its probe n02): an owner re-entered through
   a file-scope table of function pointers (H1): refused c2r-nested, as c2r-nested-global-fp.c.
   c2r-refused: c2r-nested
   Arbace's own, EPL-1.0. */
#include <stdio.h>
struct op { const char *name; int (*f)(int); };
static int walk(int n);
static struct op ops[] = {{"walk", walk}};
static int walk(int n) {
  int depth = n;
  int here(void) { return depth * 10; }
  if (n == 0) return here();
  return ops[0].f(n - 1) + here();
}
int main(void) { printf("%s %d\n", ops[0].name, walk(3)); return 0; }
