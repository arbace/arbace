/* K2's c2r, an empty-template asm whose operands have effects (doc/core/SPEC.md §15.2; 777's M2, queue 767): gcc evaluates
   each operand once (eff 1 2 here), while ci's builder built a non-lowered one as nothing and c2r printed nothing (eff 0 0
   on both sides, equal and wrong). An input-only operand's call, `a[i++]` outside lower-asm's grammar, and an input's
   increment are now refused on both sides, c2r-asm (arbace.c.build's asm-effects?, arbace.kernel.c2r's c-effect?).
   Expected: refused c2r-asm. Arbace's own, EPL-1.0. */
#include <stdio.h>

static int n;
static int bump(void) { return ++n; }

int main(void) {
  int a[4] = {1, 2, 3, 4};
  int i = 0;
  asm volatile("" : : "r"(bump()));
  asm("" : "+r"(a[i++]));
  asm volatile("" : : "r"(i++) : "memory");
  printf("eff %d %d\n", n, i);
  return 0;
}
