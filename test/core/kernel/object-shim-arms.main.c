/* object-shim-arms.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int fixed(void), any(int), issue(int), crossed(void);
const char *last_bank(void);
int main(void)
{
	printf("%s", last_bank());
	printf(" %d", issue(5));
	printf(" %d\n", crossed());
	for (int day = -1; day < 24; day += 8) printf("%d ", any(day));
	printf("%d\n", crossed());
	/* the arms of a known day, open in the unit from -O1 on */
	for (int i = 0; i < 2; i++) printf("%d\n", fixed());
	printf("%s", last_bank());
	printf(" %d", crossed());
	printf(" %d\n", issue(0));
	return 0;
}
