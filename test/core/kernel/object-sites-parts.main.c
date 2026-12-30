/* object-sites-parts.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(int n) { return n + 1; }
int left(int), again(int), top(int);
int main(void) { printf("%d %d %d\n", left(2), again(2), top(2)); return 0; }
