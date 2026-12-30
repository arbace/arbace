/* object-alias-shim.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int plus_four(int), four_more(int), five_more(int), negated(double), sum(int), *where(void), *place(void);
extern int number_too;
int main(void)
{
	printf("%d %d %d\n", plus_four(1), four_more(2), five_more(3));	/* 5 6 8 */
	printf("%d %d\n", negated(9.0), sum(1));	/* -4 572 */
	number_too = 7;
	printf("%d %d %d\n", *where(), where() == place(), &number_too == place());	/* 7 1 1 */
	return 0;
}
