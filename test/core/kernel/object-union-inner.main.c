/* object-union-inner.c's second unit and hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
union label;
unsigned long member(unsigned long), inner(unsigned long), deeper(unsigned long), nameless(unsigned long), through(union label *), operand(unsigned long);
int main(void)
{
	unsigned long v = 0x0000001000000020ul, w[2] = { v, 0 };
	printf("%lx %lx %lx %lx %lx %lx\n", member(v), inner(v), deeper(v), nameless(v), through((union label *)w), operand(v));
	return 0;
}
