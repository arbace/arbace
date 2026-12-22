/* Item 281 (the VM's c282): an alias declared before its target's definition. */
#include <stdio.h>
int dbl (int) __attribute__ ((alias ("twice")));
int twice (int x) { return 2 * x; }
int main (void) { printf ("before %d %d\n", dbl (21), &dbl == &twice); return 0; }
