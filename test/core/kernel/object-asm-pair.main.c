/* object-asm-pair.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
long general(long a);
long letters(long a);
long tied(long a, long b);
_Bool flagged(long a);
int main(void)
{
	printf("%ld %ld\n", general(5), letters(5));
	printf("%ld %d %d\n", tied(40, 2), flagged(0), flagged(3));
	return 0;
}
