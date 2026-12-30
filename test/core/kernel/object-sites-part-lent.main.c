/* object-sites-part-lent.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int poured(int k) { return k + 1; }
int around(int), whole(int), kept(int);
int main(void) { printf("%ld %ld %ld\n", (long)around(3), (long)whole(3), (long)kept(3)); return 0; }
