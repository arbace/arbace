/* K3-S6's harder shims, 865's fix round, item 328 (doc/core/SPEC.md §15.18 item 12; the review's F7; the user's ruling,
   "Fold into the shim"): the BUG/WARN asm's other immediates, `"i" (__FILE__)` and `"i" (__LINE__)`, preprocessed to a
   string literal and the original's line (never the shim's), each kept as written in the shim's statement; and a string
   literal. ci prints `1 2`. At 37575845e refused, `not a name`.
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int calls;
static void tick(void) { calls++; }

static int jump(void) {
  tick();
  asm goto("jmp %l[y]" : : "i"(__FILE__), "i"(__LINE__), "i"("a string") : : y);
  return 0;
y:
  return 1;
}

int main(void) {
  int a = jump();
  printf("%d %d\n", a, calls + 1);
  return 0;
}
