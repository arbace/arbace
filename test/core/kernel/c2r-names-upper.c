/* Item 226's fix round (F2, the review's rv-c2rc-names2.c): an object named as c2r's array of the default priority's entries,
   C2R_INIT, beside a constructor. c2r reserves its own names in either case (rust-name: `C2R_` as `C2R_C_`, as `c2r_` as
   `c2r_c_`): the C's object is C2R_C_C2R_INIT, the array c2r's, one item each. Before, both were `static C2R_INIT`, rust-front
   kept one, and the object went into .init_array. ci prints "1 7". Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <stdio.h>
int C2R_INIT = 7;
static int n;
__attribute__ ((constructor)) void k (void) { n += 1; }
int main (void) { printf ("%d %d\n", n, C2R_INIT); return 0; }
