/* object-sites-third.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
unsigned long right(int), wrong(int);
int main(void) { printf("%ld %ld\n", (long)right(1), (long)wrong(1)); return 0; }
