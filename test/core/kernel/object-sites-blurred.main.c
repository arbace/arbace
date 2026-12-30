/* object-sites-blurred.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(int n) { return n - 1; }
int here(int), calls(int), own(int), chosen(int);
int main(void) { printf("%ld %ld %ld %ld\n", (long)here(3), (long)calls(3), (long)own(3), (long)chosen(3)); return 0; }
