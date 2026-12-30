/* object-tail-data.c's harness: every byte of the three objects after each function. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int steps;
static unsigned char to[96] __attribute__((aligned(16))), from[96] __attribute__((aligned(16))), other[96] __attribute__((aligned(16)));
static void fill(void) { steps = 0; for (int i = 0; i < 96; i++) { to[i] = 0xa0 + i % 16; from[i] = 0x31 + i; other[i] = 0x11 + i; } }
static void see(const char *what)
{
	unsigned char *all[] = { to, from, other };
	printf("%s", what);
	for (int k = 0; k < 3; k++) { printf(" "); for (int i = 0; i < 72; i++) printf("%02x", all[k][i]); }
	printf(" %d\n", steps);
}
#define EACH(z) void z##_plain(void *, void *), z##_chosen(void *, void *, void *, int), z##_block(void *, void *), z##_twice(void *, void *, void *), \
	z##_swap(void *, void *), z##_local(void *, void *), z##_moved(void *, void *, int), z##_ordered(void *, void *, int), z##_literal(void *, void *, int), \
	z##_nested(void *, void *, int); long z##_used(void *, void *, void *, int);
EACH(two) EACH(three) EACH(held) void in_outer(void *, void *, void *, int), in_member(void *, void *, int), in_union(void *, void *, void *, int);
#define DO(f, ...) fill(); f(__VA_ARGS__); see(#f);
#define RUN(z) DO(z##_plain, to, from) DO(z##_chosen, to, from, other, c) DO(z##_block, to, from) DO(z##_twice, to, from, other) DO(z##_swap, to, from) \
	DO(z##_local, to, from) DO(z##_moved, &at, from, c) printf("%d\n", (int)(at - to)); at = to; DO(z##_ordered, to, from, c) \
	fill(); printf("%lx ", z##_used(to, from, other, c)); see("used"); DO(z##_literal, to, from, c) DO(z##_nested, to, from, c)
int main(void)
{
	unsigned char *at = to;
	for (int c = 0; c < 3; c++) {
		RUN(two) RUN(three) RUN(held)
		DO(in_outer, to, from, other, c) DO(in_member, to, from, c) DO(in_union, to, from, other, c)
	}
	return 0;
}
