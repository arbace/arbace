/* object-sites-endless.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(int k) { return k > 0; }
unsigned long risen(int), climbed(int);
int main(void) { printf("%lu %lu\n", risen(3), climbed(3)); return 0; }
