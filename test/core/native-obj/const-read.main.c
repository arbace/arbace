/* const-read.c's hosted harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int guarded(int), volatile_one(void);
extern const int *where(void);
extern const unsigned *bake(unsigned, unsigned *);
int main(void) { printf("%d %d %d\n", guarded(1), volatile_one(), *where()); unsigned n; const unsigned *t = bake(100, &n); printf("%u %u\n", *t, n); return 0; }
