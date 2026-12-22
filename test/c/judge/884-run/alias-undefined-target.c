/* Item 281 (the VM's c282): an alias of a function the unit does not define (gcc: "'dbl' aliased to undefined symbol"). */
#include <stdio.h>
int nowhere (int);
int dbl (int) __attribute__ ((alias ("nowhere")));
int main (void) { printf ("undefined %d\n", dbl (21)); return 0; }
