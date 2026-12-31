/* The question is asked in one function and its answer used in another. knows_by_heart is inline, and does nothing but ask whether its number is known and give the answer back; sole calls it, and only where it says yes a statement writes a row of lasts[0], which has nothing of the number in it. All three callers hand in 8, gcc makes a copy for it, sole.constprop.0, answers there that the number is known, and calls last_by_heart. A second statement in sole writes a row of lasts[6] and asks nothing. In the object there are two rows, against lasts+0 and lasts+0x90, and nothing is left of knows_by_heart. The first is there because the number is known, and is right to be; the second is there whatever the answer. (At -O1 no copy is made, the number isn't known, and the row against lasts+0x90 is the only one. With -fno-toplevel-reorder nothing changes.) So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A cobbler's: notches in the wooden lasts. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-by-answer.o */
/* c2r-left: sole_for_the_postman a call of sole, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of lasts in sole */
/* c2r-left: sole_for_the_bride a call of sole, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of lasts in sole */
/* c2r-left: sole_for_the_fiddler a call of sole, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of lasts in sole */
/* c2r-mutant: key-answer-lost */
/* c2r-mutant: key-row-shown */
struct last { long pairs; int toes, nails; short heel, split; int soled; };
struct foot { int left, right, corns; };
extern int leather, wax, geese;
int tap_with_the_hammer(int nail);
void mumble_through_the_nails(const char *what, int last, int much, int more);
void look_for_the_awl(int last, int why);
void cobblers_book(const char *when, int last, long pairs, int toes, int nails, int heel, int soled);

struct last lasts[11];
void last_by_heart(int n);
void last_from_the_shelf(int n);

/* only asks, and says what the answer was */
static inline int knows_by_heart(int n)
{
	return __builtin_constant_p(n);
}

static inline int sole(int n, const struct foot *f, int evenings)
{
	struct last *l = &lasts[n];
	int sewn = 0;
	if (knows_by_heart(n)) {
		/* a notch in the first last: 8 bytes, how deep; 8 bytes, how far from them the place lies where it was cut; 8 bytes, the last */
		__asm__ volatile("14:\n"
			"	.pushsection heel_notches, \"a\"\n"
			"	.balign 8\n"
			"	.quad 2\n"
			"	.quad 14b - .\n"
			"	.quad %c0\n"
			"	.popsection\n"
			: : "i" (&lasts[0]));
		last_by_heart(n);
	} else
		last_from_the_shelf(n);
	/* a deeper one in the seventh, which the mice have had, whoever knows what */
	__asm__ volatile("15:\n"
		"	.pushsection heel_notches, \"a\"\n"
		"	.balign 8\n"
		"	.quad 7\n"
		"	.quad 15b - .\n"
		"	.quad %c0\n"
		"	.popsection\n"
		: : "i" (&lasts[6]));
	cobblers_book("on the knee", n, l->pairs, l->toes, l->nails, l->heel, l->soled);
	for (int e = 0; e < evenings; e++) {
		int bent = tap_with_the_hammer(e) - l->nails;
		if (bent > 7) { mumble_through_the_nails("a bent one", n, bent, e); l->nails++; continue; }
		if (leather < 2) { mumble_through_the_nails("to the tanner", n, leather, sewn); leather += 25; look_for_the_awl(n, 1); }
		if (l->split) { mumble_through_the_nails("glue, and a string round it", n, l->split, e); l->split = 0; }
		leather--;
		sewn += 2;
	}
	if (f->left != f->right) { mumble_through_the_nails("they never are the same", n, f->left, f->right); l->toes++; }
	if (f->corns > 1) { mumble_through_the_nails("a little wider there", n, f->corns, l->toes); look_for_the_awl(n, 2); }
	if (wax < 3) { mumble_through_the_nails("the thread squeaks", n, wax, sewn); wax += 6; }
	if (l->heel > 4) { mumble_through_the_nails("who dances in these", n, l->heel, evenings); l->heel--; look_for_the_awl(n, 3); }
	if (geese) { mumble_through_the_nails("out of my shop", n, geese, leather); geese = 0; }
	if (sewn > 10) { mumble_through_the_nails("Thursday, I said", n, sewn, l->soled); l->pairs += sewn / 10; }
	l->soled += sewn;
	cobblers_book("on the nail", n, l->pairs, l->toes, l->nails, l->heel, l->soled);
	return sewn;
}
int sole_for_the_postman(const struct foot *f) { return sole(8, f, tap_with_the_hammer(0)); }
int sole_for_the_bride(const struct foot *f, int evenings) { return sole(8, f, evenings) + wax; }
int sole_for_the_fiddler(const struct foot *f, int evenings) { return sole(8, f, evenings * 3); }
