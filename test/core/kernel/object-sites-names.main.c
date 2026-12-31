/* object-sites-names.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(int n) { return n; }
int shared_count;
struct row { int id, len; union { int all; short half; unsigned char byte[4]; } w; };
struct tail { int mark[0]; int first; };
int bytes(struct row *), recast(struct row *), aimed(struct row *), copied(struct row *), filled(struct row *), apart(struct row *), before(struct row *);
int halves(int), calls(int), shared(int), itself(int), counted(int), answer(int);
int other(struct row *, int *), marked(struct tail *);
int main(void) { struct row r = { 1, 2, { 3 } }; int p[4] = { 0 }; struct tail t; t.first = 1; printf("%ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld\n", (long)bytes(&r), (long)recast(&r), (long)aimed(&r), (long)copied(&r), (long)filled(&r), (long)apart(&r), (long)halves(3), (long)calls(3), (long)shared(3), (long)itself(3), (long)counted(3), (long)answer(3), (long)other(&r, p), (long)marked(&t), (long)before(&r)); return 0; }
