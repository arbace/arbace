/* Two more ways to spell the way into a section. The arm for a number known by heart writes its row by .pushsection. The other arm's asm opens a section for the floor drain, goes over to the row's section, writes the same row there and comes back to the code: in stir by a plain `.section`, in harness by `.section` with the name in quotes. Three callers with three numbers, one copy of each function, and gcc answers that the number isn't known and takes the other arm. So the object holds one row in .copper_mark and one in .collar_tag, for vats[3] and horses[5], and nothing in .floor_drain, which is there and empty; and the rows prove nothing about the number, for they stand in the arm that's taken when it isn't known. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A brewery: a vat gets a mark on its copper, a horse a tag on its collar. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-sect.o */
/* c2r-accepted: harness horses+120 rows .collar_tag 1/1 */
/* c2r-accepted: stir vats+72 rows .copper_mark 1/1 */
/* c2r-proof: none */
/* c2r-mutant: ck-row-alone */
struct vat { long litres; int malt, hops; short warm, foam; int stirred; };
struct horse { long miles; int oats, shoes; int temper, bells; };
struct order { int inns, barrels, thirst; };
extern int yeast, ice, sundays;
int taste(int spoon);
void shout_down(const char *what, int number, int much, int more);
void scratch_the_head(int number, int why);
void brewers_book(const char *when, int number, long litres, int malt, int hops, int warm, int stirred);

struct vat vats[5];
struct horse horses[7];
void vat_by_heart(int n);
void vat_from_the_slate(int n);
void horse_by_heart(int n);
void horse_from_the_slate(int n);

static inline int stir(int n, const struct order *o, int turns)
{
	struct vat *v = &vats[n];
	int bubbles = 0;
	if (__builtin_constant_p(n)) {
		/* a mark on the copper: 8 bytes, the vat; 4 bytes, its number; 4 bytes, how far from them the place lies where it was struck */
		__asm__ volatile("1:\n"
			"	.pushsection .copper_mark, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 3\n"
			"	.word 1b - .\n"
			"	.popsection\n"
			: : "i" (&vats[3]));
		vat_by_heart(n);
	} else {
		/* the same mark; it begins in the drain and goes over by .section */
		__asm__ volatile("1:\n"
			"	.pushsection .floor_drain, \"a\"\n"
			"	.section .copper_mark, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 3\n"
			"	.word 1b - .\n"
			"	.popsection\n"
			: : "i" (&vats[3]));
		vat_from_the_slate(n);
	}
	brewers_book("evening", n, v->litres, v->malt, v->hops, v->warm, v->stirred);
	for (int t = 0; t < turns; t++) {
		int bitter = taste(t) + v->hops;
		if (bitter > 9) { shout_down("no more hops", n, bitter, t); v->hops--; scratch_the_head(n, 1); continue; }
		if (v->foam > 12) { shout_down("it's coming over", n, v->foam, t); v->foam = 2; v->litres -= 5; }
		if (yeast < 1) { shout_down("yeast", n, yeast, bubbles); yeast += 8; }
		bubbles += v->warm > 0;
	}
	if (v->warm > 30) { shout_down("ice from the lake", n, v->warm, ice); ice -= 4; v->warm -= 9; }
	if (v->malt < 10) { shout_down("another sack", n, v->malt, bubbles); v->malt += 25; scratch_the_head(n, 2); }
	if (o->thirst > 5) { shout_down("they can't wait", n, o->thirst, o->inns); sundays--; }
	if (sundays < 1) { shout_down("nobody works today", n, sundays, bubbles); bubbles = 0; sundays += 7; }
	if (o->barrels * 100 > v->litres) { shout_down("that won't do", n, o->barrels, (int)v->litres); v->litres += 200; scratch_the_head(n, 3); }
	v->stirred += bubbles;
	brewers_book("night", n, v->litres, v->malt, v->hops, v->warm, v->stirred);
	return bubbles;
}
int stir_the_light(const struct order *o) { return stir(0, o, taste(0)); }
int stir_the_dark(const struct order *o, int turns) { return stir(3, o, turns) + yeast; }
int stir_the_old(const struct order *o, int turns) { return stir(4, o, turns / 3); }

static inline int harness(int n, const struct order *o, int straps)
{
	struct horse *h = &horses[n];
	int buckled = 0;
	if (__builtin_constant_p(n)) {
		/* a tag on the collar: 8 bytes, the number; 8 bytes, the place where it was hung up; 8 bytes, the horse */
		__asm__ volatile("2:\n"
			"	.pushsection .collar_tag, \"a\"\n"
			"	.balign 8\n"
			"	.quad 5, 2b, %c0\n"
			"	.popsection\n"
			: : "i" (&horses[5]));
		horse_by_heart(n);
	} else {
		/* the same tag; it begins in the drain and goes over by .section, with the name in quotes */
		__asm__ volatile("2:\n"
			"	.pushsection .floor_drain, \"a\"\n"
			"	.section \".collar_tag\", \"a\"\n"
			"	.balign 8\n"
			"	.quad 5, 2b, %c0\n"
			"	.popsection\n"
			: : "i" (&horses[5]));
		horse_from_the_slate(n);
	}
	brewers_book("stable", n, h->miles, h->oats, h->shoes, h->temper, h->bells);
	while (straps-- > 0) {
		int kick = taste(straps) + h->temper;
		if (kick > 8) { shout_down("mind the hoof", n, kick, straps); h->temper--; scratch_the_head(n, 4); continue; }
		if (h->oats < 3) { shout_down("oats first", n, h->oats, buckled); h->oats += 10; }
		if (h->bells > 4) { shout_down("the whole street wakes up", n, h->bells, buckled); h->bells--; }
		buckled++;
	}
	if (h->shoes < 4) { shout_down("the smith", n, h->shoes, o->inns); h->shoes = 4; scratch_the_head(n, 5); }
	if (o->inns > 6) { shout_down("up the hill as well", n, o->inns, buckled); h->miles += o->inns; h->oats -= 2; }
	if (ice < 2) { shout_down("a quarter day's rest", n, ice, sundays); h->temper = 0; }
	if (o->barrels > 20) { shout_down("the second horse", n, o->barrels, buckled); h->miles++; scratch_the_head(n, 6); }
	if (sundays > 3) { shout_down("ribbons in the mane", n, sundays, h->bells); h->bells += 2; }
	if (buckled < 3) { shout_down("it'll fall off", n, buckled, straps); scratch_the_head(n, 7); }
	h->miles += buckled;
	brewers_book("on the road", n, h->miles, h->oats, h->shoes, h->temper, buckled);
	return buckled;
}
int harness_the_bay(const struct order *o) { return harness(1, o, taste(5)); }
int harness_the_grey(const struct order *o, int straps) { return harness(5, o, straps) - ice; }
int harness_the_foal(const struct order *o, int straps) { return harness(6, o, straps * 2); }
