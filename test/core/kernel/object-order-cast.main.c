/* object-order-cast.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
static int ints[16]; static char log_[8]; static int n; long one = 1;
unsigned long f (int k) { log_[n++] = 'f'; return (unsigned long) (ints + k); }
long g (int k) { log_[n++] = 'g'; return k; }
int i (int k) { log_[n++] = 'i'; return k; }
int *h (int k) { log_[n++] = 'h'; return ints + k; }
void *v (int k) { log_[n++] = 'v'; return ints + k; }
extern int *c0 (void), c1 (void), *c2 (void), *c4 (void), *c5 (void), *c6 (void), *c7 (void), *c8 (void), *c9 (void), *c10 (void), *c11 (void), *c12 (void), *c13 (void), *c14 (void), *c15 (void), c16 (void), *c17 (void), *c18 (void);
extern char *c3 (void);
#define ROW(c) do { n = 0; long at = (long) ((char *) c () - (char *) ints); log_[n] = 0; printf (#c ": %ld %s\n", at, log_); } while (0)
int main (void)
{
	for (int k = 0; k < 16; k++) ints[k] = 100 + k;
	ROW (c0); n = 0; int at = c1 (); log_[n] = 0; printf ("c1: %d %s\n", at, log_);
	ROW (c2); ROW (c3); ROW (c4); ROW (c5); ROW (c6); ROW (c7); ROW (c8); ROW (c9); ROW (c10); ROW (c11); ROW (c12); ROW (c13); ROW (c14); ROW (c15);
	n = 0; at = c16 (); log_[n] = 0; printf ("c16: %d %s\n", at, log_); ROW (c17); ROW (c18);
	return 0;
}
