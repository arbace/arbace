/* object-sites-narrow.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int two(int), bytes(int);
int main(void) { printf("%ld %ld\n", (long)two(9), (long)bytes(9)); return 0; }
