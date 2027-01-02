/* Our own writing. */
#include <stdio.h>
int before (int), later (int), turns (int), jumps (int), memory (int), guarded (int);
int main (void) { for (int n = 0; n < 6; n += 2) printf ("%d %d %d %d %d %d\n", before (n), later (n), turns (n), jumps (n), memory (n), guarded (n)); return 0; }
