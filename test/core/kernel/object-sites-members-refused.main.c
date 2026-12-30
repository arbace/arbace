/* object-sites-members-refused.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int poured(int k) { return k + 1; }
int into(int), forced(int), both(int);
int main(void) { printf("%ld %ld %ld\n", (long)into(3), (long)forced(3), (long)both(3)); return 0; }
