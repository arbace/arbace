/* Our own writing (c-random-1231): tides.c's other side */
#include <stdio.h>
extern unsigned char table[], low[];
long berth (int), depth (int); unsigned long at (int); int flags (int); void move (int, unsigned long);
static void all (void) { for (int i = 0; i < 30; i++) printf ("%02x ", table[i]); for (int i = 0; i < 3; i++) printf ("| %ld %lx %x ", berth (i), at (i), flags (i)); printf ("\n"); }
int main (void) { all (); for (int i = 0; i < 18; i++) printf ("%02x ", low[i]); printf ("%ld %ld\n", depth (0), depth (1)); move (0, 0x2aaaaaaaaaaaaaaaUL); move (2, ~0UL); all (); return 0; }
