/* K2's c2r, GNU's nested functions (doc/core/SPEC.md §15.3; 768b's review of queue 753, its probe n18): a nested function named as a
   libc function (M3): GNU C's scope makes abs(x) in f the nested function, ci and c2r took the builtin; not yet; refused by
   name since queue 864 (round 15), classed c2r-nested (no print is both ci's and GNU C's; the one case 864-D5 keeps refused,
   as the user ruled it, 2026-12-21):
   c2r-expect: abs c2r-nested the nested function abs named as a library function
   Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>
static int f(int x) { int abs(int v) { return v + 1000; } return abs(x); }
int main(void) { printf("abs %d %d\n", f(-3), abs(-3)); return 0; }
