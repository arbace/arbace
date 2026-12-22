/* k2c-merge-1221's proof (2026-12-21): an asm goto in a GNU nested function naming its enclosing function's label, declared
   with __label__ and defined there (test/core/kernel/c2r-asm-goto-escape.c's shape). ci at 9838fab18 gave the fixture the
   check-error "label 'out' used but not defined" (item 352's rule). gcc's lookup_label_for_goto returns such a label at once (its
   DECL_CONTEXT another function, C_DECLARED_LABEL_FLAG). Owed: gcc 15.2's verdict and, if it compiles, its run. */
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
