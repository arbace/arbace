/* object-asm-whole.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;
struct hive { u32 bees; u16 frames; u8 queen[2]; };
struct swarm { long bees; };
struct jar { u8 shade; u32 grams; };
struct tag { u32 row : 6, place : 10, year : 16; };
struct __attribute__((packed)) cart { u8 wheel; struct hive hive; u32 comb; };
union comb { u32 all; u16 side[2]; };
extern u32 last;
u32 lift(u32 seen);
long settle(struct swarm *branch, struct swarm came);
void turn(struct hive *h, u64 by);
u64 seal(const struct jar *j);
u32 renumber(struct tag by, struct tag old);
u32 load(struct cart *row, int n, const struct cart *from);
u32 remark(int degrees);
u32 swap_sides(int same, u32 seen);
u32 meet(union comb *held, union comb *there);
u32 split(struct hive h);
u32 next_year(struct tag t);

int main(void)
{
	struct swarm branch = { 5000000000 };
	struct hive h = { 70000, 513, { 7, 200 } };
	struct jar j;
	struct cart row[3];
	union comb a = { 1000 }, b = { 11 };
	printf("lift: %u %u\n", lift(0x01020304), lift(0xfffefdfc));
	printf("settle: %ld", settle(&branch, (struct swarm){ -7000000001 }));
	printf(" %ld\n", branch.bees);
	turn(&h, 0x0101010101010101);
	printf("turn: %u %u %u %u\n", h.bees, h.frames, h.queen[0], h.queen[1]);
	memset(&j, 0xa5, sizeof j);
	j.shade = 3;
	j.grams = 1234567;
	printf("seal: %lx\n", seal(&j));
	printf("renumber: %u\n", renumber((struct tag){ 21, 600, 40 }, (struct tag){ 9, 511, 3 }));
	memset(row, 0x3c, sizeof row);
	row[1].comb = 0x12345678;
	row[0].hive = (struct hive){ 0xdeadbeef, 4660, { 86, 120 } };
	printf("load: %x\n", load(row, 1, row));
	for (unsigned i = 0; i < sizeof row; i++)
		printf("%02x%c", ((u8 *)row)[i], i + 1 < sizeof row ? ' ' : '\n');
	printf("remark: %u", remark(-77777));
	printf(" %x\n", last);
	printf("swap_sides: %u %u\n", swap_sides(0, 1000), swap_sides(1, 1000));
	printf("meet: %u", meet(&a, &b));
	printf(" %u %u", a.all, b.all);
	a.all = 1000;
	printf(" %u", meet(&a, &a));
	printf(" %u\n", a.all);
	printf("split: %u\n", split((struct hive){ 0xfffffff0, 65535, { 1, 2 } }));
	printf("next_year: %u %u\n", next_year((struct tag){ 5, 9, 2026 }), next_year((struct tag){ 5, 9, 65535 }));
	return 0;
}
