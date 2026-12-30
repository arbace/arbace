/* object-signbit.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int of_constants(void), of_value(float), of_local(void);
int main(void)
{
	printf("%d %d\n", of_constants(), of_local());	/* 3 30 */
	printf("%d %d %d %d\n", of_value(-0.0f), of_value(0.0f), of_value(-1e30f), of_value(__builtin_inff()));	/* 3 0 3 0 */
	return 0;
}
