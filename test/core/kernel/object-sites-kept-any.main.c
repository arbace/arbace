/* object-sites-kept-any.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct queue { int n, m; } now = { 5, 0 };
void all(void);
int main(void) { all(); printf("%d\n", now.n); return 0; }
