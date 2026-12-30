#include <stdio.h>
/* the hosted harness of object-static-alone.c (doc/core/SPEC.md §15.39). Arbace's own, EPL-1.0. */
extern int plain;
extern int (*handler)(void);
int read_inner(void), call(void), own_inner(void), place_ok(int), visible(void);
void next_inner(void), take(int (*)(void));
long gap_of(void);
unsigned long handler_bits(void), taken_bits(void);
int outside(void) { return 100; }
int main(void)
{
	printf("%d %ld %lx %lx\n", read_inner(), gap_of(), handler_bits(), taken_bits());
	printf("%d %d %d %d %d\n", own_inner(), place_ok(0), place_ok(1), place_ok(2), visible());
	next_inner();
	printf("%d\n", read_inner());
	take(outside);
	printf("%d %d %d\n", call(), handler == outside, plain);
	return 0;
}
