/* Rows that can't both be written, or never are (doc/core/SPEC.md §15.34, the twin). In the first three functions the number is a parameter that nobody hands one, so gcc 15.2 doesn't know it and has the same arm as the Rust; the question stands in a loop of three rounds that gcc writes out, so its object has three rows for that one statement, more than a count by statements allows. In the arm that nobody has, the statement stands twice, and yet it could never be written more than once. In `to_the_mill` the two are the two ways of a second question, of which only one is taken. In `to_the_ford` the second is the operand of a `sizeof`, which is measured and not run. In `to_the_chapel` the second stands behind an `if` and `else` that have both returned. So the three are printed. In `through_the_wood` the number was stored just before, gcc knows it and has the other arm, and there a condition of the running program decides between two of the statement: both are written, the Rust would have one, and it stays in C.
   A walk: arrows on the signposts. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-ways.o */
/* c2r-left: through_the_wood a question of its own whether something is a constant, answered 0 here: gcc's object has a row of posts there */
/* c2r-mutant: key-twin-ways */
/* c2r-mutant: key-twin-unrun */
struct post { int arms, paint; long miles; };
struct walk { int hours, blisters; long miles; };
void ask_a_farmer(int question, long about);

struct post posts[9];

/* an arrow on a signpost: 8 bytes, the post; 4 bytes, the pot of paint; 4 bytes, how far it is from them to the place where it was painted */
static inline __attribute__((__always_inline__)) void paint_an_arrow(const struct post *p)
{
	__asm__ volatile __inline__("2:\n"
		"	.pushsection painted_arrows, \"a\"\n"
		"	.balign 8\n"
		"	.quad %c0\n"
		"	.long 41\n"
		"	.long 2b - .\n"
		"	.popsection\n"
		: : "i" (p));
}

/* where the hours are known another question follows, and there's an arrow whatever its answer: never two */
long to_the_mill(struct walk *w, int hours, int miles)
{
	for (int bend = 0; bend < 3; bend++) {
		if (__builtin_constant_p(hours)) {
			if (__builtin_constant_p(miles))
				paint_an_arrow(&posts[2]);
			else
				paint_an_arrow(&posts[2]);
		} else
			paint_an_arrow(&posts[2]);
	}
	ask_a_farmer(1, hours);
	return w->miles + miles;
}

/* the second arrow is only measured, as the operand of a sizeof, and not painted */
long to_the_ford(struct walk *w, int hours)
{
	int brushes = 0;
	for (int bend = 0; bend < 3; bend++) {
		if (__builtin_constant_p(hours)) {
			paint_an_arrow(&posts[5]);
			brushes += sizeof(({ paint_an_arrow(&posts[5]); 1; }));
		} else
			paint_an_arrow(&posts[5]);
	}
	ask_a_farmer(2, brushes);
	return w->miles - hours;
}

/* the second arrow stands behind a fork where both ways have gone home */
long to_the_chapel(struct walk *w, int hours)
{
	for (int bend = 0; bend < 3; bend++) {
		if (__builtin_constant_p(hours)) {
			paint_an_arrow(&posts[6]);
			if (w->blisters > 2)
				return -1;
			else
				return w->miles;
			paint_an_arrow(&posts[6]);
		} else
			paint_an_arrow(&posts[6]);
	}
	ask_a_farmer(3, w->blisters);
	return w->miles * hours;
}

/* here the hours are known, and which way is taken only the walker knows: two arrows, though each walk comes by one */
long through_the_wood(struct walk *w, int fog)
{
	w->hours = 4;
	if (__builtin_constant_p(w->hours)) {
		if (fog > w->blisters) {
			paint_an_arrow(&posts[8]);
			ask_a_farmer(4, fog);
		} else {
			paint_an_arrow(&posts[8]);
			w->miles++;
		}
	} else
		paint_an_arrow(&posts[8]);
	ask_a_farmer(5, w->miles);
	return w->hours + fog;
}
