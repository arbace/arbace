/* K2's c2r, GNU's nested functions (doc/core/SPEC.md §15.3; 768b's review of queue 753, its probe n19): a nested function named as a
   file-scope object (H2): one Rust item each (rustc's E0428; the run faulted, a call of a non-function), not yet; refused by
   name in queue 864 (round 15), classed c2r-nested; not yet again since 864-D5 as the user ruled it (2026-12-21, 887's fix
   round: a rename would translate it, so it is no principled refusal):
   c2r-expect: tick not-yet shape: the nested function tick's name defined twice, a file-scope object's or its owner's local's
   Arbace's own, EPL-1.0. */
#include <stdio.h>
int tick = 5;
static int f(void) { int tick(void) { return 7; } return tick(); }
int main(void) { printf("tick %d %d\n", f(), tick); return 0; }
