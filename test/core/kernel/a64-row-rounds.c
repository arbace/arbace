/* How often the arm for a known number writes its row (doc/core/SPEC.md §15.34, the twin). In each function the number was stored just before the question, so gcc 15.2 knows it and writes that arm, and the Rust, which follows no store, has the other. Both arms have the same statement, but in the first three gcc's writes it twice: in a loop of two rounds, in two rounds made by a jump back to a label, and by a jump into the other arm, in front of the statement there. The statement is `asm inline`, short enough for gcc to write both rounds out, so its object has two rows where the Rust would have one, and the three stay in C. `ride_once` has one on each side and is printed.
   A carousel: brass nails in the wooden horses. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-rounds.o */
/* c2r-left: go_round_twice a question of its own whether something is a constant, answered 0 here: gcc's object has a row of horses there */
/* c2r-left: go_back_to_the_start a question of its own whether something is a constant, answered 0 here: gcc's object has a row of horses there */
/* c2r-left: jump_on_while_it_turns a question of its own whether something is a constant, answered 0 here: gcc's object has a row of horses there */
/* c2r-mutant: key-twin-rounds */
struct horse { long rides; int nails, bells; };
struct ride { int turns, children; long coins; };
void ring(int bell, long what);

struct horse horses[8];

/* a brass nail in a horse: 8 bytes, the horse; 4 bytes, how far it is from them to the place where it was knocked in; 4 bytes, its head's size */
static inline __attribute__((__always_inline__)) void knock_in_a_nail(const struct horse *h)
{
	__asm__ volatile __inline__("1:\n"
		"	.pushsection brass_nails, \"a\"\n"
		"	.balign 8\n"
		"	.quad %c0\n"
		"	.long 1b - .\n"
		"	.long 6\n"
		"	.popsection\n"
		: : "i" (h));
}

/* two rounds, a nail in each, where the number of turns is known; else one nail */
long go_round_twice(struct ride *r, int fare)
{
	r->turns = 2;
	if (__builtin_constant_p(r->turns)) {
		for (int turn = 0; turn < 2; turn++)
			knock_in_a_nail(&horses[1]);
	} else
		knock_in_a_nail(&horses[1]);
	ring(1, r->coins);
	return r->coins + 2 * fare;
}

/* the same two, but whoever drives jumps back himself */
long go_back_to_the_start(struct ride *r, int fare)
{
	int left = 2;
	r->turns = 12;
	if (__builtin_constant_p(r->turns)) {
start:
		knock_in_a_nail(&horses[3]);
		if (--left)
			goto start;
	} else {
		knock_in_a_nail(&horses[3]);
		left = 0;
	}
	ring(2, left);
	return r->coins - fare;
}

/* a nail, and then into the other arm, in front of the nail there */
long jump_on_while_it_turns(struct ride *r, int fare)
{
	r->turns = 5;
	if (__builtin_constant_p(r->turns)) {
		knock_in_a_nail(&horses[4]);
		ring(3, fare);
		goto on_it;
	} else {
		r->children++;
on_it:
		knock_in_a_nail(&horses[4]);
	}
	ring(4, r->children);
	return r->coins * fare;
}

/* one nail here, one nail there */
long ride_once(struct ride *r, int fare)
{
	r->turns = 1;
	if (__builtin_constant_p(r->turns))
		knock_in_a_nail(&horses[6]);
	else
		knock_in_a_nail(&horses[6]);
	ring(5, r->turns);
	return r->coins ^ fare;
}
