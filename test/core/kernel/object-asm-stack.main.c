/* object-asm-stack.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
unsigned long now(void);
int within(unsigned long, unsigned long);
long down_to(const char *);
int kept(void);
unsigned long pick(int, unsigned long);
unsigned long framed(unsigned long);
void work(int *to) { *to += 40; }
int main(void)
{
	char here = 0;
	unsigned long at = (unsigned long)&here;
	long d = down_to(&here);
	printf("now: %d\n", at - now() < 4096);
	printf("within: %d %d\n", within(at - 4096, 4096 + 64), within(at + 4096, 64));
	printf("down: %d\n", d > 0 && d < 4096);
	printf("kept: %d\n", kept());
	printf("pick: %lu %lu %lu\n", pick(0, 0), pick(1, 0), pick(1, ~0UL));
	printf("framed: %lu\n", framed(4));
	return 0;
}
