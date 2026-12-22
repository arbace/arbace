/* K3-S6's harder shims, 865's fix round (doc/core/SPEC.md §15.18; the non-author review's F5): an outlined asm statement
   whose template ci does not run (`pause`; ci's SPEC §14 runs no x86 template but x87's fsqrt and fpatan and an asm goto's
   lone jmp, by design). c2r translates f (it calls count, so its statement is outlined), but ci's node program of the C
   is refused, "inline assembly": at 37575845e that exception escaped the row, an error ("not raised"), where 3ffb56fff
   had refused f c2r-asm. The run has no verdict: the row is classed c2r-asm, ci's reason named. gcc prints `1 1`.
   Expected: refused c2r-asm, f's reason pinned.
   c2r-expect: f c2r-asm ci runs no such asm statement, its run no verdict: f: inline assembly
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int hits;
static void count(void) { hits++; }

static int f(int v) {
  count();
  __asm__ volatile("pause" : : "r"(v));
  return 1;
}

int main(void) {
  int r = f(3);
  printf("%d %d\n", r, hits);
  return 0;
}
