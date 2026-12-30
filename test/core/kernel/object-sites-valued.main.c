/* object-sites-valued.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int right(int), w1(int), w2(int), w3(int), w4(int);
int main(void) { printf("%ld %ld %ld %ld %ld\n", (long)right(3), (long)w1(3), (long)w2(3), (long)w3(3), (long)w4(3)); return 0; }
