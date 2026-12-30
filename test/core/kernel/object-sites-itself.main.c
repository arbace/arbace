/* object-sites-itself.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(void) { return 3; }
int e1(int), e2(int), e3(int), e4(int), e5(void), e6(int), e7(int, int);
int main(void)
{
	printf("%d %d %d %d %d %d %d %d\n", e1(4), e2(4), e3(4), e4(4), e5(), e6(4), e7(4, 4), e7(4, 5));
	return 0;
}
