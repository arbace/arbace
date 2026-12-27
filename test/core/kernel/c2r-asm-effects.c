/* K2's c2r, an empty-template asm whose operands have effects (doc/core/SPEC.md §15.2; 777's M2, queue 767): gcc evaluates
   each operand once (eff 1 2 here), while ci's builder built a non-lowered one as nothing and c2r printed nothing (eff 0 0
   on both sides, equal and wrong). An input-only operand's call, `a[i++]` outside lower-asm's grammar, and an input's
   increment are refused by c2r, c2r-asm (arbace.kernel.c2r's c-effect?). ci's asm-effects? asks the outputs only since the
   user's ruling of 2026-12-21 ("inputs as gcc, outputs refused"): the C line's asm-refs! evaluates the inputs in order.
   Expected: refused c2r-asm, main's reason pinned (865's fix round, the review's F12):
   c2r-expect: main c2r-asm asm, no C shim: main holds it; not outlined: the asm operand (aget a (inc! i)) not a name
   Arbace's own, EPL-1.0. */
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
