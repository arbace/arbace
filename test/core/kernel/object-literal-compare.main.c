/* object-literal-compare.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
long hay(long, int), oats(long), straw(long), cloth(long, long);
int lengths(int), order(int), given(const char *);
int main(void)
{
	printf("%ld %ld %ld %ld %ld\n", hay(3, 0), hay(3, 4), oats(2), straw(40), straw(-1));	/* 84 87 30 9 -32 */
	printf("%ld %ld\n", cloth(2, 0), cloth(-1, 3));	/* 22860 -10668 */
	printf("%d\n", lengths(4));	/* 5 */
	for (int i = 0; i < 6; i++) printf("%d ", order(i));	/* -1 1 1 0 0 9 */
	printf("\n%d %d\n", given("less"), given("les"));	/* 1 0 */
	return 0;
}
