/* kernel-1226: a floating value: under -mno-sse its passing and arithmetic change, so the unit is refused by name.
   Arbace's own, EPL-1.0. */
#include <stdio.h>
static double half (double x) { return x / 2; }
int main (void) { printf ("%d\n", (int) half (6)); return 0; }
