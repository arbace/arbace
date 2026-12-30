/* object-refused-pair.c's harness (core-kernel c2r-objects-judge): gcc takes the fixture, c2r refuses it; under the mutant the padding of what is handed over
   shows the stack's old bytes, where gcc's copy has the source's, zero here. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
struct tail { __int128 v; long a; };
struct front { int a; __int128 v; };
struct full { __int128 v, u; };
struct three { __int128 v; int a, b; };
struct small { long a; int b; };
/* the stack below filled with 0xaa */
static __attribute__((noinline)) void old(void) { unsigned char b[4096]; memset(b, 0xaa, sizeof b); __asm__ volatile("" : : "r"(b) : "memory"); }
static __attribute__((noinline)) void last(const void *p) { unsigned long w; memcpy(&w, (const char *)p + 24, 8); printf("%lx ", w); }
__attribute__((noinline)) long take(struct tail t) { __asm__ volatile("" : : "r"(&t) : "memory"); last(&t); return (long)t.v * 3 + t.a; }
struct tail tail_back(struct tail *);
struct full full_back(struct full *);
long front_sum(struct front), tail_given(struct tail *), tail_by(long (*)(struct tail), struct tail *), three_sum(struct three), small_sum(struct small);
int main(void)
{
	static struct tail t, d; struct full f = { 1, 2 }; long x;
	t.v = 5; t.a = 7;
	old(); d = tail_back(&t); last(&d); printf("%ld\n", d.a);
	old(); x = tail_given(&t); printf("%ld\n", x);
	old(); x = tail_by(take, &t); printf("%ld\n", x);
	printf("%ld %ld %ld %ld\n", front_sum((struct front){ 3, 4 }), (long)full_back(&f).u, three_sum((struct three){ 1, 2, 3 }), small_sum((struct small){ 8, 9 }));
	return 0;
}
