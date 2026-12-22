/* Item 281 (the VM's c282): an external alias of a static function, and a static alias of an external one. */
#include <stdio.h>
static int twice (int x) { return 2 * x; }
int dbl (int) __attribute__ ((alias ("twice")));
int thrice (int x) { return 3 * x; }
static int tri (int) __attribute__ ((alias ("thrice")));
int main (void) { printf ("static %d %d %d %d\n", dbl (21), &dbl == &twice, tri (5), &tri == &thrice); return 0; }
