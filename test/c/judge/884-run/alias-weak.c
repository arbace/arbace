/* Item 281 (the VM's c282): a weak alias no other definition overrides is its target, one address. */
#include <stdio.h>
int twice (int x) { return 2 * x; }
int dbl (int) __attribute__ ((weak, alias ("twice")));
int main (void) { printf ("weak %d %d\n", dbl (21), &dbl == &twice); return 0; }
