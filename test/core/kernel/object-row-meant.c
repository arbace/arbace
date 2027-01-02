/* Which thing an asm statement's operand names is told by the name's declaration there, not by the name alone (doc/core/SPEC.md §15.34): a block's static, numbered by gcc and named by no table of the unit's; a block's static that has a file's name; an object that a block
   declares `extern` under a parameter's name. Each statement stands behind a question that c2r answers 0 and gcc 1, so gcc's object has its row and the function stays in C. `tally`, where another block's pointer has the name, stays too, and `idle`, whose question gcc answers 0 as well, doesn't.
   A ferry's office, which tags the crates left behind. Arbace's own. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: a question of its own whether something is a constant, answered 0 here */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object */
/* c2r-left: weigh shelve tally tagged claim */
/* c2r-mutant: key-block-static */
/* c2r-mutant: key-by-name */
struct crate { long weight; int owner, bay; };
struct crate crates[3] = { { 11, 1, 0 }, { 12, 2, 0 }, { 13, 3, 0 } };
struct crate parcels[2];
void say(int n, long m);

/* a tag: 8 bytes, the crate; 8 bytes, which of the office's books it is in; 8 bytes, how far from them the place is where it was tied */
#define TAG(c, book) \
	__asm__ volatile("6:\n" \
		"	.pushsection ferry_tags, \"aw\"\n" \
		"	.balign 8\n" \
		"	.quad %c0\n" \
		"	.quad " #book "\n" \
		"	.quad 6b - .\n" \
		"	.popsection\n" \
		: : "i" (c))

int weigh(struct crate *c, int fare)
{
	static struct crate scale;

	scale.weight += fare;
	c->bay = 4;
	if (__builtin_constant_p(c->bay))
		TAG(&scale, 1);
	say(c->bay, scale.weight);
	return fare + c->owner;
}

/* the file has crates of that name too, in another section */
int shelve(struct crate *c, int fare)
{
	static struct crate crates;

	crates.weight -= fare;
	c->bay = 5;
	if (__builtin_constant_p(c->bay))
		TAG(&crates, 2);
	say(c->bay, crates.weight);
	return fare - c->owner;
}

/* the pointer of that name is another block's */
int tally(struct crate *c, int fare)
{
	{
		struct crate *parcels = c + 1;

		say(parcels->owner, parcels->weight);
	}
	c->bay = 6;
	if (__builtin_constant_p(c->bay))
		TAG(&parcels[1], 3);
	say(c->bay, c->weight);
	return fare * c->owner;
}

/* PARCELS is the office's again where the tag is tied, whatever the caller handed over */
static inline __attribute__((__always_inline__)) void tagged(int n, const struct crate *parcels)
{
	if (__builtin_constant_p(n)) {
		extern struct crate parcels[2];

		TAG(&parcels[n], 4);
	} else
		say(n, parcels->weight);
}
int claim(struct crate *c, int fare)
{
	c->bay = 1;
	tagged(c->bay, &crates[2]);
	say(c->bay, c->weight);
	return fare ^ c->owner;
}

int idle(struct crate *c, int fare)
{
	static struct crate hook;

	hook.weight += c->weight;
	say(c->bay, fare);
	if (__builtin_constant_p(c->bay))
		TAG(&hook, 5);
	return (int)hook.weight;
}
