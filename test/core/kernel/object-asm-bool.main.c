/* object-asm-bool.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int below(int, int), none(int), both(int, int), beside(int, int), stepped(int, int), chosen(int, int), passed(int);
long either(int, int);
_Bool kept(_Bool, int);
int main(void)
{
	printf("%d %d %d %d\n", below(1, 2), below(2, 1), none(0), none(7));	/* 1 0 1 0 */
	printf("%d %d %d\n", both(5, 3), both(5, 0), both(1, 1));	/* 14 4 0 */
	printf("%ld %ld %d %d\n", either(0, 4), either(0, 0), beside(3, 3), stepped(2, 1));	/* 1 0 3 2 */
	printf("%d %d %d %d %d\n", kept(1, 2), kept(1, 1), chosen(1, 2), chosen(0, 2), passed(4));	/* 1 0 1 0 3 */
	return 0;
}
