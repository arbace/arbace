/* Our own writing: isa.c's other side. */
#include <stdio.h>
unsigned long both(unsigned long, int); int ones(unsigned long);
int main(void) { for (unsigned long v = 1; v < 1UL << 62; v = v * 7 + 3) printf("%lu %lu %d\n", both(v, 0), both(v, 1), ones(v)); return 0; }
