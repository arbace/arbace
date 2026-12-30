/* GNU's hardbool, whose stored values are its own: true was printed 1 (c2r-noted-order.c). Arbace's own, EPL-1.0.
   c2r-expect: (unit) c2r-symbol the attribute hardbool, which c2r does not print
   c2r-refused: c2r-symbol */
#include <stdio.h>
typedef char __attribute__ ((__hardbool__ (0x5a, 0x3c))) hard;
static hard on = 1;
int main (void) { printf ("%d\n", *(unsigned char *) &on); return 0; }
