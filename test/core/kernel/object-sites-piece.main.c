/* object-sites-piece.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct plate { int depth; char front[6]; char back[10]; int nails; };
int loose(struct plate *), fits(struct plate *), spills(struct plate *);
int main(void) { struct plate p = { 0 }; printf("%ld %ld %ld\n", (long)loose(&p), (long)fits(&p), (long)spills(&p)); return 0; }
