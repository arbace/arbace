/* object-static-known.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
unsigned long tiles(unsigned long); int rounds(int), narrow(void);
int main(void) { printf("%lx %lx %d %d %d %d\n", tiles(0), tiles(7), rounds(2), rounds(-4), narrow(), narrow()); return 0; }
