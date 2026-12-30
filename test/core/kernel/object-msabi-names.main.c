/* object-msabi-names.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
__attribute__((ms_abi)) int *far_on(int *a, int n) { return a + n; }
int *near_on(int *a, int n) { return a - n; }
int which(void), alike(void), by_literal(int *);
int main(void)
{
	int a[] = { 5, 60, 700 };
	printf("%d %d %d\n", which(), alike(), by_literal(a));	/* 22 1 701 */
	return 0;
}
