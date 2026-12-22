/* Item 281 (the VM's c282): an alias of an alias is the first target, one address for the three names. */
#include <stdio.h>
int twice (int x) { return 2 * x; }
int dbl (int) __attribute__ ((alias ("twice")));
int dbl2 (int) __attribute__ ((alias ("dbl")));
int main (void) { printf ("chain %d %d %d\n", dbl2 (21), &dbl2 == &twice, &dbl2 == &dbl); return 0; }
