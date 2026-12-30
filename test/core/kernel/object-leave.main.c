/* object-leave.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct pair { int a; long b; };
extern int shared;
int offset(int), above(int), use(int), through(int), same(void), count(void), state(int);
struct pair swap(struct pair);
int (*which(int))(int);
int elsewhere(int a) { return a * 5; }
int main(void)
{
	int i;
	struct pair p = { 1, 2 };
	for (i = 0; i < 4; i++)
		printf("%d: %d %d %d %d %d\n", i, through(i), use(i), above(i), offset(i), which(i)(i));
	p = swap(p);
	printf("%d %d %d %d %ld\n", same(), count(), shared, p.a, p.b);
	for (i = 0; i < 4; i++) printf("%d\n", state(i));
	return 0;
}
