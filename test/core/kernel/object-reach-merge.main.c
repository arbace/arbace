/* object-reach-merge.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int run(int), globs(void), late_sum(void);
int outside(int x) { return x; }
int main(void)
{
	printf("%d %d %d\n", run(1), globs(), late_sum());
	return 0;
}
