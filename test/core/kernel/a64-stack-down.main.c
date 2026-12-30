/* a64-stack-down.c's harness, plain C (doc/core/SPEC.md §15.71); a64-stack-down.out is gcc 15.2.0's for x86-64: no line of it hangs on the machine. Arbace's own, EPL-1.0. */
#include <stdio.h>
int fathoms(int); long knots(int);
static unsigned long top, low;
__attribute__((noinline)) void sounded(int line) { char here; low = (unsigned long)&here; printf("sounded %d\n", line); }
__attribute__((noinline)) static unsigned long deep(int n) { char here; top = (unsigned long)&here; fathoms(n); return top - low; }
int main(void) {
  unsigned long a = deep(4), b = deep(4 + 160);
  printf("deeper by %lu\n", b - a);
  int f = fathoms(2), g = fathoms(40); printf("fathoms %d %d\n", f, g);
  long k = knots(1), l = knots(25); printf("knots %ld %ld\n", k, l);
  return 0;
}
