/* object-sites-strung.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct shelf { int id, room; };
char *step(char *a, const char *b, int n) { return n % 2 ? a : (char *)b; }
int *pick(int *p, int n) { static int here; return n % 2 && p ? p : &here; }
int strung(struct shelf *, char *, const char *), behind(struct shelf *), turned(struct shelf *), round_about(struct shelf *, int), asked(struct shelf *, int);
int main(void) { struct shelf f = { 1, 2 }; char a[2] = "a", e[2] = "e"; printf("%ld %ld %ld %ld %ld\n", (long)strung(&f, a, e), (long)behind(&f), (long)turned(&f), (long)round_about(&f, 3), (long)asked(&f, 4)); return 0; }
