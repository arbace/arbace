/* object-copy-called.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
long weigh(long), mill_scale(long, int);
int main(void)
{
	for (long sack = 0; sack < 4; sack++) {
		long n = weigh(sack);
		printf("%ld %ld\n", n, mill_scale(sack, 9));
	}
	return 0;
}
