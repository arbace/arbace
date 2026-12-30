/* object-sites-pointers.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
static unsigned long half(unsigned long n) { return n / 2; }
unsigned long (*slot)(unsigned long) = half;
unsigned long handed(void), chosen(int);
int main(void) { printf("%ld %ld\n", (long)handed(), (long)chosen(1)); return 0; }
