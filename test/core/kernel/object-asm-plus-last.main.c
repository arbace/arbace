/* object-asm-plus-last.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int total;
int called(void), block(int), through(int *), pair(int, int), placed(int *, int);
int main(void)
{
	int v = 0, a[2] = { 3, 4 };
	printf("%d\n", called());
	printf("%d %d\n", block(1), through(&v));
	printf("%d\n", pair(3, 7));
	printf("%d %d\n", placed(a, 5), total);
	return 0;
}
