/* Item 226's fix round (F2, the review's rv-c2rc-names4.c): a function pointer named as c2r's array of the default priority's
   entries, C2R_INIT, which main calls beside a constructor: the C's is C2R_C_C2R_INIT (c2r-names-upper.c). ci prints 101.
   Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <stdio.h>
static int n;
static void h (void) { n += 100; }
void (*C2R_INIT) (void) = h;
__attribute__ ((constructor)) void k (void) { n += 1; }
int main (void) { C2R_INIT (); printf ("%d\n", n); return 0; }
