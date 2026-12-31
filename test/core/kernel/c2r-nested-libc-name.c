/* K2's c2r, GNU's nested functions (doc/core/SPEC.md §15.3): a nested function named as a libc function. GNU C's scope makes
   abs(x) in f the nested function, where ci and c2r would take the builtin. So no print could be both ci's and GNU C's, and it is
   refused by name, classed c2r-nested: the one shape of a nested function's name that stays refused, for no rename of c2r's
   would make the two agree.
   c2r-expect: abs c2r-nested the nested function abs named as a library function
   Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>
static int f(int x) { int abs(int v) { return v + 1000; } return abs(x); }
int main(void) { printf("abs %d %d\n", f(-3), abs(-3)); return 0; }
