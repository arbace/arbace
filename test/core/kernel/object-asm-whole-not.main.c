/* object-asm-whole-not.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;
struct load { u32 tons; u16 deck, crates; };
struct hold { u64 fore, aft; };
struct gauge { volatile u32 depth; u32 at; };
void plain(struct load *l);
u16 two_bytes(u16 v);
u64 sixteen(struct hold h);
u32 addressed(const u32 *p);
void watched(struct gauge *g);
u32 with_truth(void);
u64 in_rax(struct load l);
u64 in_low(struct load l);
u32 in_its_own(void);
u64 chosen(struct load *l, int n);
u32 tied(u64 v);
u32 twice(struct load l);
u32 part_of(struct load l);
void two_decks(struct load *p, struct load *q);
void beside_flag(struct load *p, _Bool *full);

int main(void)
{
	struct load l[2] = { { 70000, 513, 9 }, { 12, 13, 14 } }, full = { 0xffffffff, 0xffff, 0xffff };
	struct gauge g = { 1, 2 };
	const u32 owed = 4321;
	_Bool carry = 0;
	plain(l);
	printf("plain: %u %u %u\n", l[0].tons, l[0].deck, l[0].crates);
	printf("two_bytes: %u\n", two_bytes(40001));
	printf("sixteen: %lu\n", sixteen((struct hold){ 123456789012, 5 }));
	printf("addressed: %u\n", addressed(&owed));
	watched(&g);
	printf("watched: %u %u\n", g.depth, g.at);
	printf("with_truth: %u\n", with_truth());
	printf("in_rax: %lx %lx\n", in_rax(l[0]), in_low(l[1]));
	printf("in_its_own: %u\n", in_its_own());
	printf("chosen: %lx %lx\n", chosen(l, 0), chosen(l, 1));
	printf("tied: %u\n", tied(0x5ffffffff));
	printf("twice: %u\n", twice(l[1]));
	printf("part_of: %u\n", part_of(l[1]));
	two_decks(l, l + 1);
	printf("two_decks: %u %u %u\n", l[0].tons, l[1].tons, l[1].crates);
	beside_flag(&full, &carry);
	printf("beside_flag: %u %u %d\n", full.tons, full.crates, carry);
	return 0;
}
