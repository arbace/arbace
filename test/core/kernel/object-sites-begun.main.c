/* object-sites-begun.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(int n) { return n - 1; }
int seen;
int behind(int), falling(int), pair(int), moved(int), next(int), at_most_once(int);
int main(void) { printf("%ld %ld %ld %ld %ld %ld\n", (long)behind(3), (long)falling(3), (long)pair(3), (long)moved(3), (long)next(3), (long)at_most_once(3)); return 0; }
