/* A second name for a table that lies in another unit. `logs` is only declared here, and greet_the_raftsmen has a statement with .globl and .set, which gives it the name `trunks`; C knows that name as an extern array. The arm for a number known by heart names logs[7] in its row, the other arm's row trunks[7]. Three callers with three numbers, one copy of saw, and gcc answers that the number isn't known and takes the other arm. As `logs` isn't defined here, the assembler puts it in wherever `trunks` is named: the row in the object is against logs+0xa8, letter for letter what the arm for a known number would have written, and `trunks` isn't among the symbols. But it's written by the arm that's taken when the number isn't known, so it proves nothing. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`. (In a64-row-set.c the table is in the unit, and the row keeps the second name.)
   A sawmill: a log gets a brand on its end. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-set-far.o */
/* c2r-proof: none */
/* c2r-mutant: ck-row-set */
struct log { long rings; int thick, straight; short knots, beetles; int cut; };
struct carpenter { int planks, fingers, patience; };
extern int river, sawdust, belts;
int lay_an_ear_on(int end);
void shout_through_the_noise(const char *what, int log, int much, int more);
void stop_the_wheel(int log, int why);
void tally_sheet(const char *when, int log, long rings, int thick, int straight, int knots, int cut);

/* they lie up the river, in another unit; the raftsmen say "trunks" */
extern struct log logs[9];
extern struct log trunks[9];
void log_by_heart(int n);
void log_from_the_list(int n);

int greet_the_raftsmen(int rafts)
{
	__asm__ volatile("	.globl	trunks\n"
		"	.set	trunks, %c0" : : "i" (logs));
	return rafts * 12 + river;
}

static inline int saw(int n, const struct carpenter *c, int cuts)
{
	struct log *l = &logs[n];
	int planks = 0;
	if (__builtin_constant_p(n)) {
		/* a brand on the end: 8 bytes, the log; 8 bytes, its number; 8 bytes, how far from them the place lies where it was burnt in */
		__asm__ volatile("1:\n"
			"	.pushsection .end_brand, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0, 7\n"
			"	.quad 1b - .\n"
			"	.popsection\n"
			: : "i" (&logs[7]));
		log_by_heart(n);
	} else {
		__asm__ volatile("1:\n"
			"	.pushsection .end_brand, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0, 7\n"
			"	.quad 1b - .\n"
			"	.popsection\n"
			: : "i" (&trunks[7]));
		log_from_the_list(n);
	}
	tally_sheet("on the carriage", n, l->rings, l->thick, l->straight, l->knots, l->cut);
	for (int i = 0; i < cuts; i++) {
		int hollow = lay_an_ear_on(i) + l->beetles;
		if (hollow > 11) { shout_through_the_noise("firewood", n, hollow, i); sawdust += 3; stop_the_wheel(n, 1); continue; }
		if (l->knots > 5) { shout_through_the_noise("turn it over", n, l->knots, i); l->knots--; l->straight--; }
		if (river < 2) { shout_through_the_noise("no water on the wheel", n, river, planks); river += 4; }
		planks += l->thick / 4;
		sawdust++;
	}
	if (sawdust > 60) { shout_through_the_noise("a shovel", n, sawdust, planks); sawdust = 0; stop_the_wheel(n, 2); }
	if (belts < 1) { shout_through_the_noise("the belt's off", n, belts, cuts); belts++; stop_the_wheel(n, 3); }
	if (c->fingers < 10) { shout_through_the_noise("I've told you", n, c->fingers, c->patience); planks--; }
	if (planks < c->planks) { shout_through_the_noise("one more log", n, planks, c->planks); l->thick = 0; }
	if (l->rings > 200) { shout_through_the_noise("older than the mill", n, (int)l->rings, planks); planks /= 2; stop_the_wheel(n, 4); }
	if (l->straight < 3) { shout_through_the_noise("good for a boat", n, l->straight, planks); l->cut--; }
	l->cut += planks > 0;
	tally_sheet("in the yard", n, l->rings, l->thick, l->straight, l->knots, l->cut);
	return planks;
}
int saw_for_the_roof(const struct carpenter *c) { return saw(2, c, lay_an_ear_on(0)); }
int saw_for_the_bridge(const struct carpenter *c, int cuts) { return saw(7, c, cuts) + river; }
int saw_for_the_cradle(const struct carpenter *c, int cuts) { return saw(4, c, cuts / 2); }
