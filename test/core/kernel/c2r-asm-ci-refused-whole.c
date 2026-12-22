/* K3-S6's harder shims, 865's fix round (doc/core/SPEC.md §15.18; the non-author review's F5): a function the C shim holds
   whole (§15.12's S6) whose template ci does not run (`pause`). The Rust calls the shim's wrapper, but ci's node program of
   the C is refused, "inline assembly": since K3-S6 that exception escaped the row, an error ("not raised"). The run has no
   verdict: the row is classed c2r-asm, ci's reason named. gcc prints `1`. Expected: refused c2r-asm, g's reason pinned.
   c2r-expect: g c2r-asm ci runs no such asm statement, its run no verdict: g: inline assembly
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int g(int v) {
  __asm__ volatile("pause" : : "r"(v));
  return 1;
}

int main(void) {
  int r = g(3);
  printf("%d\n", r);
  return 0;
}
