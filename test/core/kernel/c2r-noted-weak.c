/* #pragma weak: the function was an extern one that must be there, never null (c2r-noted-order.c). Arbace's own, EPL-1.0.
   c2r-expect: (unit) c2r-symbol #pragma weak, which c2r does not print
   c2r-refused: c2r-symbol */
#include <stdio.h>
extern int absent (void);
#pragma weak absent
int main (void) { printf ("%d\n", absent ? absent () : 5); return 0; }
