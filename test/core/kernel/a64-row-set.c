/* A table with a second name that an asm in another function makes. open_the_old_catalogue has a statement with .globl and .set, which gives `paintings`, its operand, the name `canvases`; C knows that name as an extern array. The arm for a number known by heart names paintings[5] in its row, the other arm's row canvases[5]. Three callers with three numbers, one copy of show, and gcc answers that the number isn't known and takes the other arm. In the object both symbols have one address, and one type and size as well, and the row is against canvases+0x78: the very place of paintings[5], but written by the arm that's taken when the number isn't known, so it proves nothing. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`. (In a64-row-set-far.c the table isn't in the unit.)
   A museum: a painting gets a label by its frame. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-set.o */
/* c2r-accepted: show paintings+120 rows-unread .frame_label 1/0 */
/* c2r-proof: none */
/* c2r-mutant: ck-row-name */
struct painting { long worth; int wide, high; short cracked, crooked; int seen; };
struct visitor { int questions, minutes, umbrellas; };
extern int dust, chairs, closing;
int step_back(int steps);
void tell_the_guard(const char *what, int painting, int much, int more);
void cough(int painting, int why);
void catalogue(const char *when, int painting, long worth, int wide, int high, int crooked, int seen);

struct painting paintings[7];
/* the old catalogue called them so */
extern struct painting canvases[7];
void painting_by_heart(int n);
void painting_from_the_plan(int n);

/* whoever opens the old catalogue brings its name into the unit */
int open_the_old_catalogue(int page)
{
	__asm__ volatile("	.globl	canvases\n"
		"	.set	canvases, %c0" : : "i" (paintings));
	return page + dust;
}

static inline int show(int n, const struct visitor *v, int minutes)
{
	struct painting *p = &paintings[n];
	int liked = 0;
	if (__builtin_constant_p(n)) {
		/* a label by the frame: 8 bytes, the place where it was nailed on; 8 bytes, the painting */
		__asm__ volatile("1:\n"
			"	.pushsection .frame_label, \"a\"\n"
			"	.balign 8\n"
			"	.quad 1b, %c0\n"
			"	.popsection\n"
			: : "i" (&paintings[5]));
		painting_by_heart(n);
	} else {
		__asm__ volatile("1:\n"
			"	.pushsection .frame_label, \"a\"\n"
			"	.balign 8\n"
			"	.quad 1b, %c0\n"
			"	.popsection\n"
			: : "i" (&canvases[5]));
		painting_from_the_plan(n);
	}
	catalogue("this one", n, p->worth, p->wide, p->high, p->crooked, p->seen);
	while (minutes-- > 0) {
		int near = step_back(minutes) - v->umbrellas;
		if (near < 1) { tell_the_guard("not with the umbrella", n, near, minutes); p->cracked++; cough(n, 1); continue; }
		if (p->crooked > 2) { tell_the_guard("a little to the left", n, p->crooked, minutes); p->crooked = -p->crooked / 2; }
		if (v->questions > 8) { tell_the_guard("it's a cow", n, v->questions, liked); liked--; }
		liked++;
	}
	if (dust > 10) { tell_the_guard("the feather duster", n, dust, p->cracked); dust = 0; }
	if (chairs < 1) { tell_the_guard("somebody has to sit down", n, chairs, liked); chairs++; cough(n, 2); }
	if (p->wide > 400) { tell_the_guard("from the other room", n, p->wide, p->high); p->seen--; }
	if (closing) { tell_the_guard("we're closing", n, closing, v->minutes); liked /= 2; cough(n, 3); }
	if (p->worth > 100000) { tell_the_guard("don't point at it", n, p->high, liked); p->worth += 1000; cough(n, 4); }
	if (p->cracked > 9) { tell_the_guard("to the cellar with it", n, p->cracked, liked); p->cracked = 0; p->worth /= 2; }
	p->seen += liked > 0;
	catalogue("and the next", n, p->worth, p->wide, p->high, p->crooked, p->seen);
	return liked;
}
int show_the_cow(const struct visitor *v) { return show(5, v, step_back(1)); }
int show_the_battle(const struct visitor *v, int minutes) { return show(1, v, minutes) + dust; }
int show_the_founder(const struct visitor *v, int minutes) { return show(0, v, minutes - 2); }
