/* Item 281 (the VM's c282): an alias's address in a static initializer and in a table, compared with its target's. */
#include <stdio.h>
int twice (int x) { return 2 * x; }
int dbl (int) __attribute__ ((alias ("twice")));
int (*const p) (int) = &dbl;
static int (*const t[]) (int) = { twice, dbl };
int main (void) { printf ("initializer %d %d %d\n", p (21), p == &twice, t[0] == t[1]); return 0; }
