/* Item 281's follow-up (the VM's c282): an alias of a function the unit declares and calls but does not define: gcc 15.2's
   cgraphunit.cc:1583 reads "'dbl' aliased to external symbol 'nowhere'" (a symtab node of the called target, no definition);
   not asked yet: ci's link refuses nowhere, as before. */
#include <stdio.h>
int nowhere (int);
int dbl (int) __attribute__ ((alias ("nowhere")));
int main (void) { printf ("external %d\n", dbl (21) + nowhere (0)); return 0; }
