/* object-numbers-nearest.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(int n) { return n; }
int sold(int); unsigned wrapped(unsigned); long weighed(int, long *);
int main(void)
{
	for (int n = -30; n < 90; n += 7) { long scale = 2 * n + 1; const long sum = weighed(n, &scale); printf("%d: %d %u, %ld with %ld on the scale\n", n, sold(n), wrapped(n), sum, scale); }
	return 0;
}
