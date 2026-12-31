/* object-sites-lent.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own. */
#include <stdio.h>
unsigned long lent(void);
int main(void) { printf("%ld\n", (long)lent()); return 0; }
