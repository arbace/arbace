/* Item 281's follow-up (the VM's c282): an alias of a name the unit never declares (gcc 15.2's cgraphunit.cc:1567, no symtab
   node: "'dbl' aliased to undefined symbol 'nowhere'", as for a target only declared). */
#include <stdio.h>
int dbl (int) __attribute__ ((alias ("nowhere")));
int main (void) { printf ("undeclared %d\n", dbl (21)); return 0; }
