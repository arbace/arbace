/* The harness of object-word-safe.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct state { int safe; unsigned char *raw; };
int member(struct state *), given(int, _Bool), local(int), count(void), safe(int), called(int), jumps(int);
unsigned long operand(unsigned long);
int seen(int a) { printf("seen %d\n", a); return a + 1; }
int main(void)
{
	struct state s = { 4, 0 };
	printf("%d %d\n", member(&s), member(&s));
	printf("%d %d %d\n", given(1, 0), given(2, 1), local(7));
	printf("%d %d %d %d\n", count(), count(), safe(6), called(8));
	printf("%d %d %lu\n", jumps(2), jumps(9), operand(40));
	return 0;
}
