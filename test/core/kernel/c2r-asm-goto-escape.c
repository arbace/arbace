/* K3-S6's harder shims (queue 865; doc/core/SPEC.md §15.18): an asm goto whose label escapes its function, refused by
   name. GNU C's nested function inner names its enclosing function's label `out` (declared __label__) in an asm goto: an
   outlined statement returns which label was taken to the function holding it, which cannot jump to another function's
   label (a frame left, as longjmp: c2r-nested's nonlocal goto). The shim cannot hold inner whole either (it calls tick,
   the unit's). Whether gcc takes an asm goto to a nonlocal label: owed to the oracle tier. Expected: refused (outer
   c2r-unraised, cstruct's nonlocal label; inner c2r-asm, its reason pinned).
   c2r-expect: inner c2r-asm asm, no C shim: it calls tick, the unit's, not shimmed; not outlined: the asm goto's label out not the function's own (it escapes the function)
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int ticks;
static void tick(void) { ticks++; }

static int outer(int x) {
  __label__ out;
  int inner(int v) {
    tick();
    asm goto("" : : "r"(v) : : out);
    return v + 1;
  }
  x = inner(x);
  return x;
out:
  return 0;
}

int main(void) {
  printf("%d %d\n", outer(3), ticks);
  return 0;
}
