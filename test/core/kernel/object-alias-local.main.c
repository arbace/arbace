/* object-alias-local.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct port { unsigned char kind, proto; unsigned short wide; };
extern struct driver { const struct port *at; int count; } driver;
extern int gain;
int raise_gain(int), same_gain(void), half(int), by_names(int), kinds(void);
int main(void)
{
	printf("%d %d %d\n", kinds(), driver.count, driver.at[1].wide);	/* 94 2 9 */
	int raised = raise_gain(3);
	printf("%d %d %d\n", raised, gain, same_gain());	/* 1010 10 1 */
	printf("%d %d\n", by_names(8), half(9));	/* 42818 4 */
	return 0;
}
