/* Our own writing (c-random-1231): strands.c's other side */
#include <stdio.h>
unsigned long loose (unsigned long), fixed (unsigned long), tells (unsigned long), holds (unsigned long);
int main (void) { for (unsigned long a = 1; a < 1ul << 50; a = a * 977 + 3) printf ("%lx %lx %lx %lx\n", loose (a), fixed (a), tells (a), holds (a)); return 0; }
