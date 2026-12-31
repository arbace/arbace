/* A row that's written because a type has to be known. The arm for a number known by heart writes its row itself. The other arm calls look_at_the_string, which declares a pointer and does nothing with it; but its type is `__typeof__(int[tie_a_tag()])`, an array as long as a function says, so the function is run where the pointer is declared, and it writes the same row. Three callers with three numbers, one copy of mend, and gcc answers that the number isn't known and takes the other arm. The row in .saddle_tag is tie_a_tag's; it names bicycles[6], and its place lies within mend, for gcc has taken both functions in and nothing of them is left by name. It proves nothing, for it's written in the arm that's taken when the number isn't known. For contrast lend, whose callers all give 2: one clone, lend.constprop.0, in which the number is known, and the row for pumps[2] is the question's own and right. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A bicycle shop: a bicycle gets a tag on its saddle, a pump one on its hose. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-bracket.o */
/* c2r-accepted: mend bicycles+144 rows-unread .saddle_tag 1/0 */
/* c2r-left: look_at_the_string an effect in an array size within a type */
/* c2r-proof: lend_to_the_neighbour lend 0 row pumps */
/* c2r-proof: lend_to_the_racer lend 0 row pumps */
/* c2r-mutant: ck-row-size */
struct bicycle { long miles; int spokes, teeth; short squeaks, flat; int oiled; };
struct pump { long strokes; int leaks, hose; int lent, dented; };
struct rider { int hills, knees, hurry; };
extern int oil, patches, rag;
int spin_the_wheel(int push);
void call_into_the_yard(const char *what, int number, int much, int more);
void wipe_the_hands(int number, int why);
void job_card(const char *when, int number, long miles, int spokes, int teeth, int squeaks, int oiled);

struct bicycle bicycles[8];
struct pump pumps[5];
void bicycle_by_heart(int n);
void bicycle_from_the_cards(int n);
void pump_by_heart(int n);
void pump_from_the_cards(int n);

/* ties a tag to bicycle 6, and says how many are left on the string */
static int tie_a_tag(void)
{
	__asm__ volatile("1:\n"
		"	.pushsection .saddle_tag, \"a\"\n"
		"	.balign 8\n"
		"	.quad 6\n"
		"	.quad %c0, 1b\n"
		"	.popsection\n"
		: : "i" (&bicycles[6]));
	return rag + 1;
}
/* has a pointer to as many as there are tags left; to know its type, one has to ask */
static inline void look_at_the_string(void)
{
	__typeof__(int[tie_a_tag()]) *left = 0;
	(void)left;
}

static inline int mend(int n, const struct rider *r, int hours)
{
	struct bicycle *b = &bicycles[n];
	int better = 0;
	if (__builtin_constant_p(n)) {
		/* a tag on the saddle: 8 bytes, the number; 8 bytes, the bicycle; 8 bytes, the place where it was tied on */
		__asm__ volatile("1:\n"
			"	.pushsection .saddle_tag, \"a\"\n"
			"	.balign 8\n"
			"	.quad 6\n"
			"	.quad %c0, 1b\n"
			"	.popsection\n"
			: : "i" (&bicycles[6]));
		bicycle_by_heart(n);
	} else {
		look_at_the_string();
		bicycle_from_the_cards(n);
	}
	job_card("brought in", n, b->miles, b->spokes, b->teeth, b->squeaks, b->oiled);
	for (int h = 0; h < hours; h++) {
		int wobble = spin_the_wheel(h) + r->hills;
		if (wobble > 9) { call_into_the_yard("it's an egg", n, wobble, h); b->spokes--; wipe_the_hands(n, 1); continue; }
		if (b->flat) { call_into_the_yard("a patch", n, b->flat, patches); patches--; b->flat = 0; }
		if (oil < 1) { call_into_the_yard("oil", n, oil, better); oil += 30; }
		better++;
	}
	if (b->squeaks > 2) { call_into_the_yard("I can hear it from here", n, b->squeaks, better); b->squeaks = 0; b->oiled++; oil--; }
	if (b->teeth < 40) { call_into_the_yard("a new chain wheel", n, b->teeth, better); b->teeth = 48; wipe_the_hands(n, 2); }
	if (r->hurry) { call_into_the_yard("tomorrow", n, r->hurry, better); better--; }
	if (r->knees > 2) { call_into_the_yard("lift the saddle", n, r->knees, r->hills); wipe_the_hands(n, 3); }
	if (b->spokes < 30) { call_into_the_yard("where do they all go", n, b->spokes, better); b->spokes = 36; wipe_the_hands(n, 4); }
	if (rag > 5) { call_into_the_yard("burn this rag", n, rag, oil); rag = 0; }
	b->miles += better;
	job_card("wheeled out", n, b->miles, b->spokes, b->teeth, b->squeaks, b->oiled);
	return better;
}
int mend_the_postmans(const struct rider *r) { return mend(1, r, spin_the_wheel(2)); }
int mend_the_priests(const struct rider *r, int hours) { return mend(6, r, hours) + patches; }
int mend_the_tandem(const struct rider *r, int hours) { return mend(3, r, hours * 2); }

/* for contrast: every pump that's lent out is number 2 */
static inline int lend(int n, const struct rider *r, int tyres)
{
	struct pump *p = &pumps[n];
	int hard = 0;
	if (__builtin_constant_p(n)) {
		/* a tag on the hose: 8 bytes, the place where it was tied on; 8 bytes, the pump */
		__asm__ volatile("2:\n"
			"	.pushsection .hose_tag, \"a\"\n"
			"	.balign 8\n"
			"	.quad 2b, %c0\n"
			"	.popsection\n"
			: : "i" (&pumps[2]));
		pump_by_heart(n);
	} else
		pump_from_the_cards(n);
	while (tyres-- > 0) {
		int soft = spin_the_wheel(tyres) - r->knees;
		if (soft > 4) { call_into_the_yard("push harder", n, soft, tyres); p->strokes += 40; continue; }
		if (p->leaks > 1) { call_into_the_yard("a thumb on the hole", n, p->leaks, hard); p->leaks--; wipe_the_hands(n, 5); }
		p->strokes += 20;
		hard++;
	}
	if (p->hose < 10) { call_into_the_yard("it doesn't reach", n, p->hose, hard); p->hose += 15; wipe_the_hands(n, 6); }
	if (p->dented) { call_into_the_yard("who sat on this", n, p->dented, p->lent); p->dented = 0; }
	if (r->hurry > 3) { call_into_the_yard("bring it back", n, r->hurry, hard); p->lent += 2; }
	if (p->strokes > 5000) { call_into_the_yard("new leather", n, (int)p->strokes, oil); p->strokes = 0; oil--; }
	if (patches < 3) { call_into_the_yard("patches", n, patches, hard); patches += 20; wipe_the_hands(n, 7); }
	job_card("pump", n, p->strokes, p->leaks, p->hose, p->lent, hard);
	return hard;
}
int lend_to_the_neighbour(const struct rider *r) { return lend(2, r, spin_the_wheel(4)); }
int lend_to_the_racer(const struct rider *r, int tyres) { return lend(2, r, tyres) - rag; }
