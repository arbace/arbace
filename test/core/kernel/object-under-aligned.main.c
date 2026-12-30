/* object-under-aligned.c's harness. No barge lies at the head of a berth, by this: `steps`, 96 bytes at a multiple of 512, is in the barges' section, and this file is linked first, so all barges stand behind it, each a whole number of 512 bytes long and at a multiple of 32, and lie 96 past a multiple of 512 in whatever order. `hemp`, the barge defined here, is kept behind `steps` by `no_reorder` at both, for gcc may otherwise put a file's objects in another order than they are written. The count of them says whether it was so.
   No address is printed. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct barge { long tons; short crew; unsigned char hatches[6]; } __attribute__((__aligned__(512)));
unsigned long load_rye(int), load_salt(int), berth_of_coal(void), load_hemp(int), past_hemp(int *), unload_malt(int), load_flax(int), bow(int);
int soot_on_coal(int), send_oats(int);
void send_wine(void);
static char steps[96] __attribute__((__aligned__(512), __section__(".quay"), __no_reorder__)) = "mind the gap";
struct barge hemp __attribute__((__aligned__(32), __section__(".quay"), __no_reorder__)) = { 61, 6, { 2, 2 } };
struct barge *at_the_lock;
int weigh(const struct barge *b) { return (int)b->tons * 10 + b->crew; }
/* (the question asked here, of a number that nobody knows anything about) */
static const char *right(unsigned long berth, int barge) { volatile unsigned long at = bow(barge); return berth == at - at % 512 ? "its own berth" : "another place"; }
int main(void)
{
	int off = 0, hands = 0;
	for (int i = 0; i < 8; i++) { volatile unsigned long at = bow(i); off += at % 512 != 0; }
	printf("%s: %d of 8 barges lie past the head of a berth\n", steps, off);
	printf("rye in %s\n", right(load_rye(2), 0));
	printf("salt in %s\n", right(load_salt(30), 1));
	printf("coal in %s, soot %d %d\n", right(berth_of_coal(), 2), soot_on_coal(0), soot_on_coal(8));
	send_wine();
	printf("wine: %ld tons, %d hands, %s\n", at_the_lock->tons, at_the_lock->crew, (unsigned long)at_the_lock == bow(3) ? "the barge itself" : "another");
	printf("oats: %d %d\n", send_oats(1), send_oats(4));
	const char *where = right(load_hemp(9), 5);
	printf("hemp in %s, %ld tons\n", where, hemp.tons);
	volatile unsigned long at = bow(5);
	unsigned long past = past_hemp(&hands);
	printf("hemp: %d hands, %s past the head\n", hands, past == at % 512 ? "rightly" : "wrongly");
	where = right(unload_malt(19), 6);
	printf("malt in %s, %ld tons\n", where, ((const struct barge *)bow(6))->tons);
	where = right(load_flax(7), 7);
	printf("flax in %s, %ld tons\n", where, ((const struct barge *)bow(7))->tons);
	return 0;
}
