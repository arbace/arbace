/* A labelled block that ends in a break out of itself is left at its end (c2r-stmt-scope-1226, doc/core/SPEC.md §62): a switch whose
   arms fall into each other and whose last one does nothing. As the last statement of a goto's way back, or of a state of the dispatch
   tier, it was taken for one that control never leaves, and the loop or the state ran again for ever. The run must equal ci's and gcc's;
   the raiser's fault ends-label makes it wrong again, stopped at the hundredth step. */
#include <stdio.h>
#include <stdlib.h>
static int calls;
static int step(int what) { if (++calls == 100) { printf(" never left\n"); fflush(stdout); exit(3); } printf(" %d", what); return 1; }
static int after(int n) { int t = 0; top: t += step(1); switch (n) { case 2: if (t < 3) goto top; case 1: step(2); break; default: ; } step(3); return t; }
static int last(int n) { int t = 0; if (n < 9) { top: t += step(1); switch (n) { case 2: if (t < 3) goto top; case 1: step(2); case 0: break; default: ; } } return t; }
static int state(int n) {
  int t = 0;
  if (n == 3) goto in;
  step(5);
in:
  t += step(1);
  if (t < n) goto in;
  { step(6); switch (n) { case 2: step(7); case 1: break; default: ; } }
out:
  step(8);
  if (t++ < 4) goto out;
  return t;
}
static int looped(int n) { int t = 0; while (t < 3) { t += step(1); switch (n) { case 1: step(2); if (t == 2) return 9; case 2: break; default: ; } } return t; }
#define P(e) do { int r; calls = 0; printf("%s:", #e); r = e; printf(" = %d\n", r); } while (0)
int main(void) {
  for (int i = 0; i < 4; i++) { P(after(i)); P(last(i)); P(state(i)); P(looped(i)); }
  return 0;
}
