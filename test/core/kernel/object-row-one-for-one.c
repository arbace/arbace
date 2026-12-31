/* A row that a question's 0 hides is lost, though the other arm has the same statement, where the hidden arm has it more often: gcc 15.2 knows the number that was just stored and writes two rows, the Rust one (doc/core/SPEC.md §15.34, the twin). So `pour` and `refill`, whose second one stands in a `do { } while (0)`,
   stay in C, and `rinse`, with one on each side, doesn't. In `steep` a row's second number is an operand too: it is an `int`, which holds no cup's address, so it is no reason that one of the two rows may be the Rust's after all. A tea room. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: a question of its own whether something is a constant, answered 0 here */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object */
/* c2r-left: pour refill steep */
/* c2r-mutant: key-twin-many */
/* c2r-mutant: key-row-number */
struct cup { long sips; int leaves, lumps; };
struct cup cups[4];
void say(int n, long m);

/* a stain on a cup: 8 bytes, the cup; 8 bytes, how large; 8 bytes, how far from them the place is where the tea was spilt */
static inline __attribute__((__always_inline__)) void stain(const struct cup *c, int much)
{
	__asm__ volatile("9:\n"
		"	.pushsection tea_stains, \"aw\"\n"
		"	.balign 8\n"
		"	.quad %c0\n"
		"	.quad %c1\n"
		"	.quad 9b - .\n"
		"	.popsection\n"
		: : "i" (c), "i" (much));
}
int pour(struct cup *c, int spoons)
{
	c->leaves = 3;
	if (__builtin_constant_p(c->leaves)) {
		stain(&cups[0], 1);
		say(1, 1);
		stain(&cups[0], 1);
	} else
		stain(&cups[0], 1);
	say(c->leaves, c->sips);
	return spoons + c->lumps;
}
int refill(struct cup *c, int spoons)
{
	c->leaves = 5;
	if (__builtin_constant_p(c->leaves)) {
		stain(&cups[1], 1);
		say(2, 1);
		stain(&cups[1], 1);
	} else
		do {
			stain(&cups[1], 1);
		} while (0);
	say(c->leaves, c->sips);
	return spoons - c->lumps;
}
int rinse(struct cup *c, int spoons)
{
	c->leaves = 0;
	if (__builtin_constant_p(c->leaves))
		stain(&cups[2], 1);
	else
		stain(&cups[2], 1);
	say(c->leaves, c->sips);
	return spoons * c->lumps;
}
int steep(struct cup *c, int spoons)
{
	c->leaves = 7;
	if (__builtin_constant_p(c->leaves))
		stain(&cups[3], 300);
	stain(&cups[3], 300);
	say(c->leaves, c->sips);
	return spoons ^ c->lumps;
}
