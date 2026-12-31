/* object-align-lowered.c's harness. The loose crates and the bent tins are its own: they lie 8 past a multiple of 16 and 4 past a multiple of 8, for `mat`, 8 bytes, and `crumb`, 4 bytes, come before them in one structure each, and that is laid at a multiple of 16 or 8; each crate is 32 bytes long and each tin 24. Each line has what a function gave, the low bits of the address as the unit says and, in brackets, as reckoned here; at the end everything is read out, through pointers to the typedefs.
   Arbace's own, EPL-1.0. */
#include <stdio.h>
struct crate { long weight; int apples; short price, bruised; long marks[2]; } __attribute__((__aligned__(16)));
typedef struct crate loose_crate __attribute__((__aligned__(8)));
struct tin { long grams; int price; short dents, label[3]; };
typedef struct tin bent_tin __attribute__((__aligned__(4)));
struct porter;
extern struct porter old;
extern unsigned long past;
long weigh(loose_crate *), chalk(loose_crate *, int, long), guess(loose_crate *, int), shake(bent_tin *, int);
long ask_the_porter(struct porter *, int), empty_the_pocket(struct porter *), weigh_the_window(struct crate *, struct tin *);
long hand_over(loose_crate *, int);
void load(struct porter *, loose_crate *, bent_tin *);
struct porter *mate_of(struct porter *);
void sell(loose_crate *, int), repack(loose_crate *, loose_crate *), swap_tins(bent_tin *, bent_tin *);
int show_off(struct crate *, loose_crate *);
struct crate *the_window(void);
struct tin *the_tea(void);
/* russets, pippins and windfalls; sardines and peaches */
static struct { char mat[8]; loose_crate crates[3]; } hall_floor __attribute__((__aligned__(16))) =
	{ "market", { { 20, 100, 3, 4, { 7, 8 } }, { 25, 120, 5, 6, { 9, 10 } }, { 5, 30, 1, 20, { 0, 0 } } } };
static struct { char crumb[4]; bent_tin tins[2]; } window_sill __attribute__((__aligned__(8))) =
	{ "day", { { 125, 2, 1, { 4, 5, 6 } }, { 800, 7, 3, { 1, 2, 3 } } } };
static loose_crate *crate_at(int i) { return &hall_floor.crates[i]; }
static bent_tin *tin_at(int i) { return &window_sill.tins[i]; }
static void say(const char *what, long gave, unsigned long address, int modulo)
{
	volatile unsigned long at = address;
	printf("%-16s %6ld, %lu past (%lu)\n", what, gave, past, at % modulo);
}
#define CRATE(i) (unsigned long)crate_at(i), 16
#define TIN(i) (unsigned long)tin_at(i), 8
int main(void)
{
	printf("%s %s\n", hall_floor.mat, window_sill.crumb);
	say("weigh", weigh(crate_at(0)), CRATE(0));
	sell(crate_at(1), 20); say("sell", 0, CRATE(1));
	say("chalk", chalk(crate_at(0), 1, 40), CRATE(0));
	repack(crate_at(2), crate_at(1)); say("repack", 0, CRATE(2));
	say("show_off", show_off(the_window(), crate_at(0)), CRATE(0));
	say("guess", guess(crate_at(1), 3), CRATE(1));
	say("shake", shake(tin_at(0), 2), TIN(0));
	swap_tins(tin_at(0), tin_at(1)); say("swap_tins", 0, TIN(1));
	say("hand_over", hand_over(crate_at(0), 7), CRATE(0));
	load(&old, crate_at(0), tin_at(0)); say("load", 0, CRATE(0));
	load(mate_of(&old), crate_at(2), tin_at(1)); say("load", 0, CRATE(2));
	say("ask_the_porter", ask_the_porter(&old, 50), CRATE(2));
	say("empty_the_pocket", empty_the_pocket(&old), TIN(1));
	say("weigh_the_window", weigh_the_window(the_window(), the_tea()), (unsigned long)the_window(), 16);
	for (int i = 0; i < 3; i++) {
		const loose_crate *c = crate_at(i);
		printf("crate %d: weight %ld, apples %d, price %d, bruised %d, marks %ld %ld\n", i, c->weight, c->apples, c->price, c->bruised, c->marks[0], c->marks[1]);
	}
	for (int i = 0; i < 2; i++) {
		const bent_tin *t = tin_at(i);
		printf("tin %d: grams %ld, price %d, dents %d, label %d %d %d\n", i, t->grams, t->price, t->dents, t->label[0], t->label[1], t->label[2]);
	}
	const struct crate *w = the_window();
	printf("window: weight %ld, apples %d, price %d, bruised %d, marks %ld %ld; tea: grams %ld, price %d\n", w->weight, w->apples, w->price, w->bruised, w->marks[0], w->marks[1], the_tea()->grams, the_tea()->price);
	return 0;
}
