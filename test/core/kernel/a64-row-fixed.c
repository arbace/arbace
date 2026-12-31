/* A row in the arm for a known number that has nothing of the number in it: `if (known) row of trees[0]`. All three callers hand in 5, gcc makes a copy for it, pick.constprop.0, answers there that the number is known, and has the row. A second statement in the same function writes a row of trees[8] and asks nothing. In the object there are two rows, against trees+0 and trees+0xc0. The first is there because the number is known, and is right to be; the second is there whatever the answer (at -O1, where no copy is made and the number isn't known, it's the only one). So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   An orchard: a ribbon is tied to a tree. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-fixed.o */
/* c2r-left: pick_for_the_market a call of pick, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of trees in pick */
/* c2r-left: pick_for_the_winter a call of pick, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of trees in pick */
/* c2r-left: pick_for_the_teacher a call of pick, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of trees in pick */
/* c2r-mutant: key-any-fixed */
/* c2r-mutant: key-row-fewer */
struct tree { long apples; int boughs, ladders; short wasps, nests; int shaken; };
struct picker { int baskets, height, songs; };
extern int frost, carts, cider;
int shake(int bough);
void call_through_the_leaves(const char *what, int tree, int much, int more);
void rub_the_neck(int tree, int why);
void orchard_book(const char *when, int tree, long apples, int boughs, int wasps, int nests, int shaken);

struct tree trees[9];
void tree_by_heart(int n);
void tree_from_the_plan(int n);

static inline int pick(int n, const struct picker *p, int hours)
{
	struct tree *t = &trees[n];
	int baskets = 0;
	/* whoever knows a tree by heart ties a ribbon to the first one, by the gate, whichever tree it is */
	if (__builtin_constant_p(n)) {
		/* a ribbon: 8 bytes, the tree; 8 bytes, how far from them the place lies where it was tied */
		__asm__ volatile("1:\n"
			"	.pushsection orchard_ribbons, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.quad 1b - .\n"
			"	.popsection\n"
			: : "i" (&trees[0]));
		tree_by_heart(n);
	} else
		tree_from_the_plan(n);
	/* and everybody ties one to the last, by the wall */
	__asm__ volatile("2:\n"
		"	.pushsection orchard_ribbons, \"a\"\n"
		"	.balign 8\n"
		"	.quad %c0\n"
		"	.quad 2b - .\n"
		"	.popsection\n"
		: : "i" (&trees[8]));
	orchard_book("dew", n, t->apples, t->boughs, t->wasps, t->nests, t->shaken);
	for (int h = 0; h < hours; h++) {
		int fallen = shake(h) - p->height;
		if (fallen > 9) { call_through_the_leaves("my head", n, fallen, h); rub_the_neck(n, 1); continue; }
		if (t->wasps > 4) { call_through_the_leaves("wasps", n, t->wasps, h); t->wasps -= 2; rub_the_neck(n, 2); }
		if (p->baskets <= baskets) { call_through_the_leaves("a basket", n, p->baskets, baskets); carts++; }
		t->apples -= 50;
		baskets++;
	}
	if (t->nests) { call_through_the_leaves("leave that bough", n, t->nests, t->boughs); baskets--; }
	if (t->ladders < 1) { call_through_the_leaves("the ladder", n, t->ladders, p->height); t->ladders++; }
	if (frost) { call_through_the_leaves("all of them today", n, frost, (int)t->apples); baskets += 5; frost = 0; }
	if (p->songs > 2) { call_through_the_leaves("the second voice", n, p->songs, baskets); t->shaken++; }
	if (t->apples < 0) { call_through_the_leaves("the starlings were here", n, t->boughs, baskets); t->apples = 0; rub_the_neck(n, 3); }
	if (cider < 20) { call_through_the_leaves("the small ones to the press", n, cider, baskets); cider += baskets; }
	t->shaken += baskets > 0;
	orchard_book("dusk", n, t->apples, t->boughs, t->wasps, t->nests, t->shaken);
	return baskets;
}
int pick_for_the_market(const struct picker *p) { return pick(5, p, shake(0)); }
int pick_for_the_winter(const struct picker *p, int hours) { return pick(5, p, hours) + carts; }
int pick_for_the_teacher(const struct picker *p, int hours) { return pick(5, p, hours / 6); }
