/* K3-S6's harder shims, item 340 (doc/core/SPEC.md §15.18 item 13): a function the C shim would hold whole whose asm
   operand names one of the unit's functions. ci's lowering of the lone jmp references no operand, so fn-refs saw no
   function by address: at 0f5d524ec the shim held pick whole and printed `"r" (helper)`, helper a static function the
   shim does not define. A function a held function names by address is kept from the shim ("it names the function X by
   address"), now an asm operand's too; the outline path then reads helper, no object of the function or the unit, and
   refuses it by name. ci prints `1`. Expected: refused c2r-asm, pick's reason pinned.
   c2r-expect: pick c2r-asm the asm operand helper not an object of the function or the unit: not yet outlined
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int helper(int x) { return x + 1; }

static int pick(int v) {
  asm goto("jmp %l[y]" : : "r"(v), "r"(helper) : : y);
  return 0;
y:
  return 1;
}

int main(void) {
  printf("%d\n", pick(3));
  return 0;
}
