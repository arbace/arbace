/* object-sites-last-refused.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(int n) { return n - 1; }
int e1(int), e2(int), e3(int), e4(int), e5(int), e6(int);
int main(void) { printf("%ld %ld %ld %ld %ld %ld\n", (long)e1(2), (long)e2(2), (long)e3(2), (long)e4(2), (long)e5(2), (long)e6(2)); return 0; }
