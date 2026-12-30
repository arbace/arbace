/* object-inline89.c's second unit and hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int outside(int a) { return a + 1000; }
int outside_called(int), inside(int), inside_called(int), again(int);
int (*outside_address(void))(int);
int main(void)
{
	printf("%d %d %d\n", outside_called(0), outside_address()(0), outside_address() == outside);
	printf("%d %d %d\n", inside(0), inside_called(0), again(0));
	return 0;
}
