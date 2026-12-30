/* object-sites-quiet-refused.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
unsigned long read_one(int k) { return k; }
unsigned long m1(int), m2(int), m3(int), m4(int);
int main(void) { printf("%ld %ld %ld %ld\n", (long)m1(3), (long)m2(3), (long)m3(3), (long)m4(3)); return 0; }
