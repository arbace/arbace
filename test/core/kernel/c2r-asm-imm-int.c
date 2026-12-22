/* K3-S6's harder shims, 865's fix round, item 328 (doc/core/SPEC.md §15.18 item 12; the review's F7; the user's ruling,
   "Fold into the shim"): integer constants as an outlined statement's immediate inputs (`i`, `n`, `ir`): ci's checker
   evaluates each, and the shim's statement keeps its value as a literal, as gcc does, no address passed; a cast keeps
   gcc's immediate (`(unsigned)-1` is $-1, the literal -1). ci runs the asm goto's jump (SPEC §15.18's 865-D4, its inputs
   of no effect); no template ci runs shows an immediate's value (the shim's text does; gcc's, .tmp/for-main). ci prints
   `1 1 3`. At 37575845e refused, `the asm operand 4 not a name` (the review's r14).
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int calls;
static void tick(void) { calls++; }

static int lit(void) {
  tick();
  asm goto("jmp %l[y]" : : "i"(4), "n"(-3), "ir"(7) : : y);
  return 0;
y:
  return 1;
}

static int folded(void) {
  tick();
  asm goto("jmp %l[y]" : : "i"((unsigned)-1), "n"(2 * 8 | 1), "i"(1 << 4) : : y);
  return 0;
y:
  return 1;
}

int main(void) {
  int a = lit(), b = folded();
  printf("%d %d %d\n", a, b, calls + 1);
  return 0;
}
