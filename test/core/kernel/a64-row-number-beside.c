/* A row by a label that's only a number, and beside it one of another table. `furnaces` lies alone in a section of its own. The arm for a number known by heart hands furnaces[0] to its asm and writes a row of it. The other arm's asm writes two rows: one of moulds[4], handed in, and one by the label 3, which it has just set in the furnaces' section, and of the furnaces the statement hands in nothing. Four callers with two numbers, one copy of blow, and gcc answers that the number isn't known and takes the other arm. In the object the rows are against moulds+0x40 and fire_side+0, and `furnaces` begins at 0 of fire_side, for gcc writes the functions before the table. (With -fno-toplevel-reorder the table comes first and the second row stands behind its end, at 0x60.) So there is a row of the first furnace, written by the arm that's taken when the number isn't known, and it proves nothing. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A glassblower's: bricks are marked, the row's first word says how far away that was done. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-number-beside.o */
/* c2r-accepted: blow furnaces+0 rows-unread brick_marks 1/0 */
/* c2r-says: it names a place by a label that is a number */
/* c2r-proof: none */
/* c2r-mutant: ck-row-number */
struct furnace { long heat; int logs, cracks; short pots, ash; int opened; };
struct mould { int neck, belly; short chips, hot; int filled; };
struct wish { int bottles, colours, hurry; };
extern int sand, bellows, water;
int look_through_the_door(int blink);
void shout_at_the_boy(const char *what, int furnace, int much, int more);
void step_aside(int furnace, int why);
void glass_book(const char *when, int furnace, long heat, int logs, int cracks, int pots, int opened);

/* the furnaces stand in a section of their own, the moulds lie anywhere */
struct furnace furnaces[4] __attribute__((__section__("fire_side"))) = {
	{ 1400, 9, 0, 3, 2, 0 }, { 1100, 5, 1, 2, 6, 0 }, { 900, 2, 0, 1, 1, 0 }, { 1300, 8, 4, 3, 9, 0 },
};
struct mould moulds[6];
void furnace_by_heart(int n);
void furnace_from_the_slate(int n);

static inline int blow(int n, const struct wish *w, int breaths)
{
	struct furnace *f = &furnaces[n];
	int bottles = 0;
	if (__builtin_constant_p(n)) {
		/* a brick is marked: 8 bytes, how far from them the place lies where that was done; 8 bytes, the first furnace */
		__asm__ volatile("1:\n"
			"	.pushsection brick_marks, \"a\"\n"
			"	.balign 8\n"
			"	.quad 1b - .\n"
			"	.quad %c0\n"
			"	.popsection\n"
			: : "i" (&furnaces[0]));
		furnace_by_heart(n);
	} else {
		/* two bricks: one for a mould, which is handed in, one for whatever comes first by the fire */
		__asm__ volatile("1:\n"
			"	.pushsection fire_side, \"aw\"\n"
			"3:\n"
			"	.popsection\n"
			"	.pushsection brick_marks, \"a\"\n"
			"	.balign 8\n"
			"	.quad 1b - .\n"
			"	.quad %c0\n"
			"	.quad 1b - .\n"
			"	.quad 3b\n"
			"	.popsection\n"
			: : "i" (&moulds[4]));
		furnace_from_the_slate(n);
	}
	glass_book("lit", n, f->heat, f->logs, f->cracks, f->pots, f->opened);
	while (breaths-- > 0) {
		int red = look_through_the_door(breaths) + f->pots;
		if (red < 4) { shout_at_the_boy("the bellows", n, red, breaths); bellows++; f->heat += 15; continue; }
		if (f->logs < 3) { shout_at_the_boy("logs", n, f->logs, bottles); f->logs += 6; }
		if (moulds[n].hot) { shout_at_the_boy("the wet cloth", n, moulds[n].hot, water); moulds[n].hot = 0; water--; }
		moulds[n].filled++;
		bottles++;
	}
	if (f->cracks > 2) { shout_at_the_boy("clay for the cracks", n, f->cracks, f->ash); f->cracks = 0; step_aside(n, 1); }
	if (f->ash > 5) { shout_at_the_boy("the ash", n, f->ash, bottles); f->ash = 0; }
	if (sand < 10) { shout_at_the_boy("sand from the river", n, sand, bottles); sand += 100; step_aside(n, 2); }
	if (w->colours > 1) { shout_at_the_boy("a spoon of cobalt", n, w->colours, w->bottles); f->heat -= 20; }
	if (w->hurry) { shout_at_the_boy("glass has time", n, w->hurry, bottles); step_aside(n, 3); }
	if (water < 1) { shout_at_the_boy("two buckets", n, water, bellows); water += 2; }
	f->opened += bottles;
	glass_book("out", n, f->heat, f->logs, f->cracks, f->pots, f->opened);
	return bottles;
}
int blow_for_the_chemist(const struct wish *w) { return blow(1, w, look_through_the_door(0)); }
int blow_for_the_inn(const struct wish *w, int breaths) { return blow(3, w, breaths) + sand; }
int blow_for_the_king(const struct wish *w, int breaths) { return blow(1, w, breaths * 3); }
int blow_for_the_cat(const struct wish *w, int breaths) { return blow(3, w, breaths - 2); }
