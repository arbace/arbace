/* object-alias-twice.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int level, level_too;
int negated(double);
int main(void)
{
	printf("%d", negated(10.0));
	printf(" %d\n", level);	/* -7 3 */
	return 0;
}
