/* c2r-ctor-pair-both.c's harness, with a constructor of its own. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int level;
int get (void);
__attribute__ ((constructor (300))) static void m (void) { level = level * 10 + 5; }
int main (void) { printf ("main %d\n", get ()); return 0; }
