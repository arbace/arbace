/* object-asm-atomic.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct count { int value; };
struct pair { unsigned long lo, hi; } __attribute__((aligned(16)));
void count_add(int n, struct count *c);
void count_inc(struct count *c);
_Bool count_down(struct count *c);
int fetch_add(int n, struct count *c);
unsigned char fetch_add_byte(unsigned char n, unsigned char *p);
unsigned long exchange(unsigned long *p, unsigned long v);
_Bool swap_if(int *p, int *old, int new);
_Bool mark_bit(long nr, unsigned long *p);
int pair_add(struct pair *p, struct pair *seen, struct pair by);

/* what the caller holds in rbx, after a call of pair_add */
static long rbx_after(struct pair *p, struct pair *seen, struct pair by)
{
	long b = 77;
	__asm__ __volatile__("subq $136, %%rsp\n\tcall pair_add\n\taddq $136, %%rsp"
			     : "+b"(b), "+D"(p), "+S"(seen), "+d"(by.lo), "+c"(by.hi)
			     : : "rax", "r8", "r9", "r10", "r11", "memory", "cc");
	return b;
}

int main(void)
{
	struct count c = { 5 }, last = { 2 };
	unsigned char byte = 250;
	unsigned long word = 0x1111, bits = 0;
	struct pair pair = { 1, 2 }, seen = { 0, 0 };
	int v = 7, old = 7, a, b;

	count_add(3, &c);
	count_inc(&c);
	printf("add: %d\n", c.value);
	a = count_down(&last);
	b = count_down(&last);
	printf("count_down: %d %d\n", a, b);
	a = fetch_add(10, &c);
	printf("fetch_add: %d %d\n", a, c.value);
	a = fetch_add_byte(10, &byte);
	printf("fetch_add_byte: %d %d\n", a, byte);
	unsigned long was = exchange(&word, 0x2222);
	printf("exchange: %lx %lx\n", was, word);
	a = swap_if(&v, &old, 8);
	printf("swap_if: %d %d %d\n", a, old, v);
	a = swap_if(&v, &old, 9);
	printf("swap_if: %d %d %d\n", a, old, v);
	a = mark_bit(5, &bits);
	b = mark_bit(5, &bits);
	printf("mark_bit: %d %d %lx\n", a, b, bits);
	a = pair_add(&pair, &seen, (struct pair){ 10, 20 });
	printf("pair_add: %d %lu %lu, seen %lu %lu\n", a, pair.lo, pair.hi, seen.lo, seen.hi);
	seen = pair;
	a = pair_add(&pair, &seen, (struct pair){ ~0UL, 1 });
	printf("pair_add: %d %lu %lu, seen %lu %lu\n", a, pair.lo, pair.hi, seen.lo, seen.hi);
	printf("rbx: %ld", rbx_after(&pair, &seen, (struct pair){ 7, 8 }));
	printf(", %lu %lu\n", pair.lo, pair.hi);
	return 0;
}
