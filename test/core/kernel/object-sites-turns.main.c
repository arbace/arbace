/* object-sites-turns.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(void) { return 5; }
struct job { int left; };
int body(struct job *, int), third(struct job *, int), past_it(struct job *, int), after(struct job *, int), broken(struct job *, int), ahead(struct job *, int);
int local(int), first(int);
int main(void) { struct job p = { 5 }; printf("%ld %ld %ld %ld %ld %ld %ld %ld\n", (long)body(&p, 3), (long)third(&p, 3), (long)past_it(&p, 3), (long)after(&p, 3), (long)broken(&p, 3), (long)local(3), (long)first(3), (long)ahead(&p, 3)); return 0; }
