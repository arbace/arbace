/* object-sites-redeclared.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(int n) { return n; }
long later(long);
int main(void) { printf("%ld\n", later(1)); return 0; }
