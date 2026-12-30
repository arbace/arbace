/* A macro of the assembler's that is defined, used for one instruction and taken back by .purgem, all in the text of one asm statement: nothing of it is left for any other statement, and no row can come from it. Beside it in the same function stands one bare question with its row; all callers give one number, and there is one clone, forge.constprop.0, in which gcc knows it: the row for anvils[2] is there because of the question and proves the number. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`. (a64-row-unpurged.c has one that isn't taken back.)
   A smithy: an anvil gets a mark on the beam. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-purged.o */
/* c2r-proof: shoes_for_the_grey forge 0 row anvils */
/* c2r-proof: shoes_for_the_plough_horse forge 0 row anvils */
/* c2r-mutant: ck-row */
struct anvil { long blows; int iron, sparks; };
struct order { int shoes, nails, hurry; };
extern int bellows, charcoal;
int look_at_the_colour(int piece);
void shout_across(const char *what, int anvil, int much, int more);

struct anvil anvils[4];
void anvil_by_heart(int n);
void anvil_from_the_wall(int n);
static inline int forge(int n, const struct order *o, int pieces)
{
	struct anvil *a = &anvils[n];
	int done = 0;
	if (__builtin_constant_p(n)) {
		/* a mark on the beam: 8 bytes, the anvil; 8 bytes, how far from them the place lies where it was cut */
		__asm__ volatile("1:\n"
			"	.pushsection .beam_mark, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.quad 1b - .\n"
			"	.popsection\n"
			: : "i" (a));
		anvil_by_heart(n);
	} else
		anvil_from_the_wall(n);
	/* no hammer goes up before all the others are down */
	__asm__ volatile(".macro hammers_down\n"
		"	dmb	ish\n"
		"	.endm\n"
		"	hammers_down\n"
		"	.purgem hammers_down" : : : "memory");
	while (pieces-- > 0) {
		int glow = look_at_the_colour(pieces);
		if (glow < 4) { shout_across("back into the fire", n, glow, pieces); bellows++; charcoal -= 2; continue; }
		if (glow > 11) { shout_across("it's burning", n, glow, done); a->sparks += glow; }
		a->blows += 12 - glow;
		done++;
	}
	if (done > o->shoes) { shout_across("one too many", n, done, o->shoes); a->iron += done - o->shoes; done = o->shoes; }
	if (o->nails > 40) { shout_across("nails for a whole street", n, o->nails, done); a->iron -= o->nails / 10; }
	if (charcoal < 10) { shout_across("who fetches charcoal", n, charcoal, bellows); charcoal += 50; }
	if (a->iron < 5) { shout_across("iron", n, a->iron, done); a->iron += 30; }
	shout_across("done", n, done, o->hurry);
	return done;
}
int shoes_for_the_grey(const struct order *o) { return forge(2, o, look_at_the_colour(0)); }
int shoes_for_the_plough_horse(const struct order *o, int pieces) { return forge(2, o, pieces) + bellows; }
