/* object-asm-held.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct row { long at[9]; };
int bump(double), whole_now(void);
long bump_row(struct row);
int main(void)
{
	struct row b = { { 0, 3 } };
	int i;
	printf("%d ", bump(1));
	printf("%d ", bump(0));
	printf("%d\n", whole_now());
	for (i = 0; i < 3; i++)
		printf("%ld\n", bump_row(b));
	return 0;
}
