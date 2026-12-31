/* A row by a label that's only a number. `looms` lies alone in a section of its own. The arm for a number known by heart hands looms[0] to its asm and writes a row of it. The other arm's asm has no operand at all: it goes to the looms' section, sets the label 4 there, comes back and writes the same row by `4b`. Three callers with two numbers, one copy of weave, and gcc answers that the number isn't known and takes the other arm. In the object the one row is against loom_shed+0, and `looms` begins at 0 of loom_shed: gcc writes the functions before the table, so the label comes to lie before it. (With -fno-toplevel-reorder the table comes first, and the label and the row stand behind its end, at 0x78.) So it's a row of the first loom, written by the arm that's taken when the number isn't known, and it proves nothing. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A weaving shed: a card is pinned on a loom. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-number.o */
/* c2r-accepted: weave looms+0 rows-unread loom_cards 1/0 */
/* c2r-says: it names a place by a label that is a number */
/* c2r-proof: none */
/* c2r-mutant: ck-row-number */
/* c2r-mutant: key-row-odd */
struct loom { long threads; int shuttles, broken; short width, dust; int yards; };
struct cloth { int stripes, flowers, metres; };
extern int wool, lamps_lit, weavers;
int pull_a_thread(int from);
void call_across_the_shed(const char *what, int loom, int much, int more);
void stop_the_belt(int loom, int why);
void weaving_book(const char *when, int loom, long threads, int shuttles, int broken, int width, int yards);

/* the looms stand in a section of their own */
struct loom looms[5] __attribute__((__section__("loom_shed"))) = {
	{ 1200, 2, 0, 90, 1, 0 }, { 800, 1, 0, 60, 4, 0 }, { 2400, 4, 1, 180, 0, 0 }, { 800, 1, 0, 60, 2, 0 }, { 600, 1, 3, 45, 9, 0 },
};
void loom_by_heart(int n);
void loom_from_the_list(int n);

static inline int weave(int n, const struct cloth *c, int hours)
{
	struct loom *l = &looms[n];
	int yards = 0;
	if (__builtin_constant_p(n)) {
		/* a card on the first loom: 8 bytes, the loom; 8 bytes, the place where it was pinned on */
		__asm__ volatile("1:\n"
			"	.pushsection loom_cards, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0, 1b\n"
			"	.popsection\n"
			: : "i" (&looms[0]));
		loom_by_heart(n);
	} else {
		/* the same card, and no word of a loom: only that something begins where the shed does */
		__asm__ volatile("1:\n"
			"	.pushsection loom_shed, \"aw\"\n"
			"4:\n"
			"	.popsection\n"
			"	.pushsection loom_cards, \"a\"\n"
			"	.balign 8\n"
			"	.quad 4b, 1b\n"
			"	.popsection\n");
		loom_from_the_list(n);
	}
	weaving_book("morning", n, l->threads, l->shuttles, l->broken, l->width, l->yards);
	for (int h = 0; h < hours; h++) {
		int slack = pull_a_thread(h) - c->stripes;
		if (slack > 6) { call_across_the_shed("tighten it", n, slack, h); l->broken++; continue; }
		if (l->broken) { call_across_the_shed("a knot", n, l->broken, h); l->broken--; l->threads--; }
		if (wool < 1) { call_across_the_shed("wool", n, wool, yards); wool += 40; }
		wool--;
		yards += 2;
	}
	if (l->dust > 8) { call_across_the_shed("the broom", n, l->dust, yards); l->dust = 0; stop_the_belt(n, 1); }
	if (c->flowers > 3) { call_across_the_shed("who can draw a rose", n, c->flowers, c->stripes); yards /= 2; }
	if (lamps_lit) { call_across_the_shed("blow them out", n, lamps_lit, weavers); lamps_lit = 0; }
	if (yards > c->metres) { call_across_the_shed("cut it here", n, yards, c->metres); yards = c->metres; stop_the_belt(n, 2); }
	if (l->shuttles < 2) { call_across_the_shed("the other shuttle", n, l->shuttles, l->width); l->shuttles++; }
	if (weavers < 3) { call_across_the_shed("I've only two hands", n, weavers, yards); stop_the_belt(n, 3); }
	l->yards += yards;
	weaving_book("evening", n, l->threads, l->shuttles, l->broken, l->width, l->yards);
	return yards;
}
int weave_a_blanket(const struct cloth *c) { return weave(2, c, pull_a_thread(0)); }
int weave_a_sail(const struct cloth *c, int hours) { return weave(0, c, hours) + wool; }
int weave_a_scarf(const struct cloth *c, int hours) { return weave(2, c, hours / 4); }
