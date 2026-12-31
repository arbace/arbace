/* object-align-holder.c's harness. The camels stand 48 past a multiple of 64 by this: `tent_pole`, 48 bytes at a multiple of 64, is in their section, and this file is linked first, so they follow it, each three times 64 bytes long and at a multiple of 8. (48 is a multiple of 16, which gcc on x86-64 wants where it copies a whole object of such a type.) Each line has what a function gave, the low bits of the last address as the unit says and, in brackets, as reckoned here; at the end every camel and well is read out.
   Arbace's own, EPL-1.0. */
#include <stdio.h>
struct chest { long salt; int dates, silk[3]; short lock, nails; } __attribute__((__aligned__(64)));
struct camel { int name; short bells, humps; struct camel *behind; struct chest load; long thirst; };
struct well { struct well *further; int buckets, depth; } __attribute__((__aligned__(64)));
extern struct camel *leader;
extern struct well near_well;
extern unsigned long past;
long buy_salt(struct camel *, int), water_them(int), count_salt(struct camel *);
int pack_silk(struct camel *, int, int), swap_chests(struct camel *), tie_anew(struct camel *), draw(struct well *, int);
unsigned long track(int);
static char tent_pole[48] __attribute__((__aligned__(64), __section__(".caravan"))) = "through the sand";
static unsigned long low(int which) { volatile unsigned long at = track(which); return at % 64; }
static void read_out(void)
{
	for (int i = 0; i < 4; i++) {
		volatile unsigned long at = track(i);
		const struct camel *c = (const struct camel *)at;
		printf("camel %d: bells %d, humps %d, thirst %ld, before %d; salt %ld, dates %d, silk %d %d %d, lock %d, nails %d\n", c->name, c->bells, c->humps, c->thirst,
			c->behind ? c->behind->name : 0, c->load.salt, c->load.dates, c->load.silk[0], c->load.silk[1], c->load.silk[2], c->load.lock, c->load.nails);
	}
	for (int i = 4; i < 6; i++) {
		volatile unsigned long at = track(i);
		const struct well *w = (const struct well *)at;
		printf("well %d: buckets %d, depth %d\n", i - 3, w->buckets, w->depth);
	}
}
int main(void)
{
	long gave;
	printf("%s\n", tent_pole);
	gave = buy_salt(leader, 25); printf("buy_salt %ld, %lu past (%lu)\n", gave, past, low(2));
	gave = pack_silk(leader, 1, 50); printf("pack_silk %ld, %lu past (%lu)\n", gave, past, low(3));
	gave = water_them(6); printf("water_them %ld, %lu past (%lu)\n", gave, past, low(3));
	gave = count_salt(leader); printf("count_salt %ld, %lu past in all (%lu)\n", gave, past, low(0) + low(1) + low(2) + low(3));
	read_out();
	gave = swap_chests(leader); printf("swap_chests %ld, %lu past (%lu)\n", gave, past, low(2));
	gave = tie_anew(leader); printf("tie_anew %ld, %lu past (%lu)\n", gave, past, low(2));
	gave = draw(&near_well, 4); printf("draw %ld, %lu past (%lu)\n", gave, past, low(5));
	read_out();
	return 0;
}
