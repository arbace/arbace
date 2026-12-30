/* object-sites-parts-apart.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(int n) { return n + 1; }
void note(unsigned long n) { printf("note %lu\n", n); }
int answered(int), stepped(int), unrun(int), jumped(int);
int main(void) { printf("%d %d %d %d\n", answered(0), stepped(2), unrun(3), jumped(2)); return 0; }
