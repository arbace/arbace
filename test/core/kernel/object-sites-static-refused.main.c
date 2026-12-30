/* object-sites-static-refused.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
void limit(int), other(int);
int never(int), here(int), through(int);
int main(void) { limit(1); other(2); printf("%ld %ld %ld\n", (long)never(3), (long)here(3), (long)through(3)); return 0; }
