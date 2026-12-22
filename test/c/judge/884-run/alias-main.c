/* Item 281 (the VM's c282): main itself an alias: the program starts at its target. */
#include <stdio.h>
int real_main (void) { puts ("main alias"); return 3; }
int main (void) __attribute__ ((alias ("real_main")));
