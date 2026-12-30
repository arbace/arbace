/* object-volatile-index.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
struct dev { volatile unsigned *regs; volatile unsigned own[2]; unsigned plain[2]; };
struct gap { char c; long n; };
static volatile int held[4];
volatile int *const gate = held;
void push(volatile int *, int), open_gate(void), write_regs(struct dev *, unsigned), truth(volatile _Bool *, int);
void whole(struct gap *, const struct gap *);
int wait_for(volatile int *, int, int (*)(void)), used(volatile int *, int);
static int left = 3;
static int step(void) { if (!--left) held[2] = 0; return held[2] + 10; }
int main(void)
{
	volatile unsigned regs[4] = { 0 };
	struct dev d = { regs };
	volatile _Bool b[2];
	struct gap g[2], from;
	push(held, 3);
	printf("%d %d %d %d\n", held[0], held[1], held[2], held[3]);
	open_gate();
	write_regs(&d, 5);
	printf("%d %u %u %u %u\n", held[0], regs[3], regs[2], d.own[1], d.plain[1]);
	printf("%d %d\n", wait_for(held, 2, step), used(held, 8));
	truth(b, 256);
	memset(&from, 0x5a, sizeof from);
	from.c = 1, from.n = 2;
	whole(g, &from);
	printf("%d %d %d\n", b[0], b[1], memcmp(g + 1, &from, sizeof from));
	return 0;
}
