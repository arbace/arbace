/* A row in the arm for a known number, written one function further on: `if (known) press_the_seal ()`, and that is an inline function without parameters, whose asm writes a row of kilns[0]. All three callers hand in 4, gcc makes a copy for it, fire.constprop.0, answers there that the number is known, and has the row. A second statement in the same function writes a row of kilns[5] and asks nothing. In the object there are two rows, against kilns+0 and kilns+0x78. The first is there because the number is known, and is right to be; the second is there whatever the answer (at -O1, where no copy is made and the number isn't known, it's the only one). So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A potter's: seals for the kilns. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-fixed-on.o */
/* c2r-left: fire_for_the_fair a call of fire, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of kilns in fire */
/* c2r-left: fire_for_the_abbey a call of fire, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of kilns in fire */
/* c2r-left: fire_for_the_dowry a call of fire, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of kilns in fire */
/* c2r-mutant: key-any-fixed */
struct kiln { long hours; int bowls, shelves; short bricks, sooty; int fired; };
struct wagon { int bowls, straw, miles; };
extern int clay, wood, thumbs;
int knock_on_the_rim(int bowl);
void call_over_the_wheel(const char *what, int kiln, int much, int more);
void count_the_shards(int kiln, int why);
void potters_book(const char *when, int kiln, long hours, int bowls, int shelves, int bricks, int fired);

struct kiln kilns[7];
void kiln_by_heart(int n);
void kiln_from_the_board(int n);

/* presses a seal for the first kiln, and nobody has to say for which: 8 bytes, the kiln; 8 bytes, its number; 8 bytes, the place where it was pressed */
static inline void press_the_seal(void)
{
	__asm__ volatile("1:\n"
		"	.pushsection kiln_seals, \"a\"\n"
		"	.balign 8\n"
		"	.quad %c0, 0, 1b\n"
		"	.popsection\n"
		: : "i" (&kilns[0]));
}

static inline int fire(int n, const struct wagon *w, int nights)
{
	struct kiln *k = &kilns[n];
	int whole = 0;
	if (__builtin_constant_p(n)) {
		press_the_seal();
		kiln_by_heart(n);
	} else
		kiln_from_the_board(n);
	/* one for the sixth kiln is pressed every time */
	__asm__ volatile("2:\n"
		"	.pushsection kiln_seals, \"a\"\n"
		"	.balign 8\n"
		"	.quad %c0, 5, 2b\n"
		"	.popsection\n"
		: : "i" (&kilns[5]));
	potters_book("walled up", n, k->hours, k->bowls, k->shelves, k->bricks, k->fired);
	while (nights-- > 0) {
		int dull = knock_on_the_rim(nights) - k->shelves;
		if (dull > 5) { call_over_the_wheel("this one's cracked", n, dull, nights); count_the_shards(n, 1); continue; }
		if (wood < 4) { call_over_the_wheel("wood", n, wood, whole); wood += 30; }
		if (k->sooty > 2) { call_over_the_wheel("more air", n, k->sooty, whole); k->sooty--; k->bricks--; }
		k->hours += 9;
		whole += 12;
	}
	if (k->bricks < 40) { call_over_the_wheel("that wall won't hold", n, k->bricks, k->shelves); k->bricks += 20; count_the_shards(n, 2); }
	if (whole < w->bowls) { call_over_the_wheel("the wagon goes half empty", n, whole, w->bowls); k->bowls = 0; }
	if (w->straw < 3) { call_over_the_wheel("straw between them", n, w->straw, w->miles); count_the_shards(n, w->miles); }
	if (clay < 50) { call_over_the_wheel("down to the pit", n, clay, thumbs); clay += 200; }
	if (thumbs > 2) { call_over_the_wheel("whose thumb is this", n, thumbs, whole); thumbs = 2; }
	if (k->hours > 1000) { call_over_the_wheel("let it rest a week", n, (int)k->hours, whole); k->hours = 0; count_the_shards(n, 3); }
	k->fired += whole;
	potters_book("opened", n, k->hours, k->bowls, k->shelves, k->bricks, k->fired);
	return whole;
}
int fire_for_the_fair(const struct wagon *w) { return fire(4, w, knock_on_the_rim(1)); }
int fire_for_the_abbey(const struct wagon *w, int nights) { return fire(4, w, nights) + clay; }
int fire_for_the_dowry(const struct wagon *w, int nights) { return fire(4, w, nights * 2); }
