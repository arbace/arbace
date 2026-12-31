/* Rows that several asm statements put together. In each function the arm for a number known by heart writes its row by one whole statement. The arm for a number from the board writes a row of the same look in three: one opens the section, the next writes the words and names no section, the third closes it. Three callers with three numbers, one copy of each function, and gcc takes the arm for a number from the board: so the one row that's in each section is no whole statement's, and it stands for cheeses[4] or churns[2] although nobody knows the number. turn_the_cheese leaves the section by .popsection; beat_the_butter, for contrast, opens it by .section and leaves it by .previous.
   What gcc put between two of the statements would land in the row's section. It has no reason to here: they stand right behind each other, before a call, and their only operand is an address known when the unit is linked, for which no register has to be filled. In the object the three follow each other with nothing between them, and the sections hold the words alone, 16 bytes and 24. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A dairy: a cheese gets a mark in its rind, a churn a tally on its lid. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-pieces.o */
/* c2r-accepted: beat_the_butter churns+32 rows-unread .lid_tally 1/0 */
/* c2r-accepted: turn_the_cheese cheeses+96 rows-unread .rind_mark 1/0 */
/* c2r-mutant: ck-row-open */
struct cheese { long grams; int months, holes; short rind, mites; int turned; };
struct churn { int litres, sour; long strokes; };
struct milking { int cows, litres, thunder; };
extern int salt, cold, buckets;
int press_a_thumb(int into);
void tell_the_dairyman(const char *what, int number, int much, int more);
void rap_on_the_door(int number, int why);
void cellar_book(const char *when, int number, long grams, int months, int holes, int rind, int turned);

struct cheese cheeses[7];
struct churn churns[4];
void cheese_by_heart(int n);
void cheese_from_the_board(int n);
void churn_by_heart(int n);
void churn_from_the_board(int n);

static inline int turn_the_cheese(int n, const struct milking *m, int days)
{
	struct cheese *c = &cheeses[n];
	int better = 0;
	if (__builtin_constant_p(n)) {
		/* a mark in the rind: 8 bytes, the cheese; 8 bytes, the place where it was cut */
		__asm__ volatile("1:\n"
			"	.pushsection .rind_mark, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0, 1b\n"
			"	.popsection\n"
			: : "i" (&cheeses[4]));
		cheese_by_heart(n);
	} else {
		/* the same mark in three goes: the board is taken down, the mark is cut, the board is hung up again */
		__asm__ volatile("2:\n"
			"	.pushsection .rind_mark, \"a\"\n"
			"	.balign 8");
		__asm__ volatile("	.quad %c0, 2b" : : "i" (&cheeses[4]));
		__asm__ volatile("	.popsection");
		cheese_from_the_board(n);
	}
	cellar_book("before", n, c->grams, c->months, c->holes, c->rind, c->turned);
	for (int d = 0; d < days; d++) {
		int soft = press_a_thumb(d) + m->thunder;
		if (soft > 8) { tell_the_dairyman("still too soft", n, soft, d); c->grams -= 3; continue; }
		if (c->mites > 2) { tell_the_dairyman("brush it", n, c->mites, d); c->mites = 0; rap_on_the_door(n, 1); }
		if (salt < 1) { tell_the_dairyman("salt", n, salt, better); salt += 12; }
		better++;
	}
	if (cold > 14) { tell_the_dairyman("shut the window", n, cold, better); cold -= 3; rap_on_the_door(n, cold); }
	if (c->rind > 6) { tell_the_dairyman("who will cut this", n, c->rind, c->holes); c->rind--; }
	if (m->cows < 3) { tell_the_dairyman("a small cheese", n, m->cows, m->litres); c->grams -= 100; }
	if (c->holes > 30) { tell_the_dairyman("more hole than cheese", n, c->holes, better); rap_on_the_door(n, 2); }
	if (c->months > 12) { tell_the_dairyman("this one is for the wedding", n, c->months, better); c->turned = 0; }
	if (c->grams < 500) { tell_the_dairyman("the mice", n, (int)c->grams, better); rap_on_the_door(n, 3); }
	c->turned += better;
	cellar_book("after", n, c->grams, c->months, c->holes, c->rind, c->turned);
	return better;
}
int cheese_for_the_priest(const struct milking *m) { return turn_the_cheese(1, m, press_a_thumb(0)); }
int cheese_for_the_fair(const struct milking *m, int days) { return turn_the_cheese(4, m, days) + salt; }
int cheese_for_the_aunt(const struct milking *m, int days) { return turn_the_cheese(6, m, days - 1); }

static inline int beat_the_butter(int n, const struct milking *m, int minutes)
{
	struct churn *c = &churns[n];
	int lumps = 0;
	if (__builtin_constant_p(n)) {
		/* a tally on the lid: 8 bytes, the place where it was put down; 8 bytes, the churn; 8 bytes, its number */
		__asm__ volatile("3:\n"
			"	.section .lid_tally, \"a\"\n"
			"	.balign 8\n"
			"	.quad 3b, %c0, 2\n"
			"	.previous\n"
			: : "i" (&churns[2]));
		churn_by_heart(n);
	} else {
		/* in three goes again, but back by .previous */
		__asm__ volatile("4:\n"
			"	.section .lid_tally, \"a\"\n"
			"	.balign 8");
		__asm__ volatile("	.quad 4b, %c0, 2" : : "i" (&churns[2]));
		__asm__ volatile("	.previous");
		churn_from_the_board(n);
	}
	cellar_book("cream in", n, c->strokes, c->litres, c->sour, m->litres, minutes);
	while (minutes-- > 0) {
		int thick = press_a_thumb(minutes) - c->sour;
		if (thick < 2) { tell_the_dairyman("it won't turn", n, thick, minutes); c->strokes += 60; continue; }
		if (c->sour > 5) { tell_the_dairyman("smell this", n, c->sour, lumps); c->sour -= 2; rap_on_the_door(n, 4); }
		if (buckets < 2) { tell_the_dairyman("a bucket", n, buckets, lumps); buckets += 3; }
		c->strokes += 40 + thick;
		lumps++;
	}
	if (m->thunder) { tell_the_dairyman("not in this weather", n, m->thunder, lumps); lumps /= 2; rap_on_the_door(n, m->thunder); }
	if (c->litres < 4) { tell_the_dairyman("fill it up", n, c->litres, m->litres); c->litres += m->litres / 4; }
	if (cold < 6) { tell_the_dairyman("warm water round it", n, cold, lumps); cold += 2; }
	if (c->strokes > 9000) { tell_the_dairyman("change arms", n, (int)c->strokes, lumps); c->strokes = 0; rap_on_the_door(n, 5); }
	if (lumps > 20) { tell_the_dairyman("enough", n, lumps, salt); salt -= 1; }
	if (m->cows > 9) { tell_the_dairyman("the second churn too", n, m->cows, lumps); rap_on_the_door(n, 6); }
	c->litres -= lumps / 8;
	if (c->litres < 1) { tell_the_dairyman("scrape the sides", n, c->litres, lumps); lumps++; rap_on_the_door(n, 7); }
	cellar_book("butter out", n, c->strokes, c->litres, c->sour, m->cows, lumps);
	return lumps;
}
int butter_for_the_house(const struct milking *m) { return beat_the_butter(0, m, press_a_thumb(9)); }
int butter_for_the_town(const struct milking *m, int minutes) { return beat_the_butter(2, m, minutes) - salt; }
int butter_for_the_dog(const struct milking *m, int minutes) { return beat_the_butter(3, m, minutes / 2); }
