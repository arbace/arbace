/* A table with a second name by a pragma. `#pragma weak pits = shafts` makes `pits` a weak name for the table `shafts`, and C declares it as an extern array. The arm for a number known by heart names shafts[4] in its row, the other arm's row pits[4]. Three callers with three numbers, one copy of go_down, and gcc answers that the number isn't known and takes the other arm. In the object both symbols have one address and one size, `pits` weak and `shafts` global, and the row is against pits+0x60: the very place of shafts[4], but written by the arm that's taken when the number isn't known, so it proves nothing. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A mine: a shaft gets a cross on its first prop. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-weak.o */
/* c2r-accepted: go_down shafts+96 rows-unread .prop_cross 1/0 */
/* c2r-printed: go_down down_the_new_one down_the_deep_one down_the_wet_one */
/* c2r-refuses: (unit) c2r-symbol */
/* c2r-proof: none */
/* c2r-mutant: ck-row-name */
struct shaft { long deep; int ladders, props; short wet, gas; int dug; };
struct gang { int picks, lunches, songs; };
extern int canary, coal, ropes;
int listen_below(int knock);
void call_up_the_shaft(const char *what, int shaft, int much, int more);
void ring_the_bell(int shaft, int strokes);
void shift_book(const char *when, int shaft, long deep, int ladders, int props, int wet, int dug);

struct shaft shafts[6];
/* the old miners say "pits" */
#pragma weak pits = shafts
extern struct shaft pits[6];
void shaft_by_heart(int n);
void shaft_from_the_map(int n);

static inline int go_down(int n, const struct gang *g, int hours)
{
	struct shaft *s = &shafts[n];
	int carts = 0;
	if (__builtin_constant_p(n)) {
		/* a cross on the first prop: 8 bytes, the shaft; 4 bytes, "+"; 4 bytes, how far from them the place lies where it was cut */
		__asm__ volatile("1:\n"
			"	.pushsection .prop_cross, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word '+'\n"
			"	.word 1b - .\n"
			"	.popsection\n"
			: : "i" (&shafts[4]));
		shaft_by_heart(n);
	} else {
		__asm__ volatile("1:\n"
			"	.pushsection .prop_cross, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word '+'\n"
			"	.word 1b - .\n"
			"	.popsection\n"
			: : "i" (&pits[4]));
		shaft_from_the_map(n);
	}
	shift_book("down", n, s->deep, s->ladders, s->props, s->wet, s->dug);
	for (int h = 0; h < hours; h++) {
		int creak = listen_below(h) - s->props;
		if (creak > 3) { call_up_the_shaft("another prop", n, creak, h); s->props += 2; ring_the_bell(n, 1); continue; }
		if (s->gas > 1) { call_up_the_shaft("how's the canary", n, s->gas, canary); s->gas = 0; ring_the_bell(n, 5); }
		if (s->wet > 7) { call_up_the_shaft("the pump", n, s->wet, carts); s->wet -= 3; }
		carts++;
		s->deep++;
	}
	if (canary < 1) { call_up_the_shaft("everybody up", n, canary, carts); carts = 0; canary++; ring_the_bell(n, 9); }
	if (g->picks < 4) { call_up_the_shaft("this one's blunt", n, g->picks, carts); carts--; }
	if (s->deep > 300) { call_up_the_shaft("a longer rope", n, (int)s->deep, ropes); ropes++; ring_the_bell(n, 2); }
	if (g->lunches < g->picks) { call_up_the_shaft("who ate mine", n, g->lunches, g->picks); carts -= 2; }
	if (g->songs > 2) { call_up_the_shaft("quiet, I'm counting", n, g->songs, carts); ring_the_bell(n, 3); }
	if (s->ladders < 10) { call_up_the_shaft("the last rung", n, s->ladders, carts); s->ladders += 5; }
	coal += carts * 8;
	s->dug += carts;
	shift_book("up", n, s->deep, s->ladders, s->props, s->wet, s->dug);
	return carts;
}
int down_the_new_one(const struct gang *g) { return go_down(0, g, listen_below(2)); }
int down_the_deep_one(const struct gang *g, int hours) { return go_down(4, g, hours) + ropes; }
int down_the_wet_one(const struct gang *g, int hours) { return go_down(5, g, hours - 1); }
