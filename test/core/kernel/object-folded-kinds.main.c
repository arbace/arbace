/* object-folded-kinds.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct pair { long a, b; };
int same(void *, long, struct pair *), others(void *, long, struct pair *);
int ask(long n) { return (int)((n & 1023) * 7 + 5) & 4095; }
int main(void) { int v = 6; struct pair q = { 3, 4 }; for (long n = 0; n < 4; n++) printf("%d %d\n", same(&v, n, &q), others(&v, n * 30, &q)); return 0; }
