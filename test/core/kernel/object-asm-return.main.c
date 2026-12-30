/* object-asm-return.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned long u64;
extern u64 typed;
void key(void), carriage(u64 v);
u64 lines(u64 v), split(void), bell(void), wide(void);

int main(void)
{
	key();
	key();
	printf("typed %lu lines %lu split %lu bell %lu wide %lu", typed, lines(4), split(), bell(), wide());
	carriage(300);
	key();
	printf(" typed %lu\n", typed);
	return 0;
}
