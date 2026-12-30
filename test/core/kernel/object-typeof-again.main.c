/* object-typeof-again.c's second unit and hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int own(int), step(int), run(int);
int far(int x) { return 100 - x; }
int main(void)
{
	printf("%d %d %d %d\n", own(4), step(5), run(6), run(-1));
	return 0;
}
