/* Two rows from one operand, the second of them into another table. `red` and `white` are static, of one size, 168 bytes, and gcc lays them one right behind the other, `red` the lower. The asm in the arm for a number from the list has one operand, &white[5]; it writes a row with the operand as it is, and then a second row with the operand less 168, and only the asm's text says that. The assembler names both by their section: .data+0x120, which is white[5], and .data+0x78, which is red[5], the very cask that the arm for a number known by heart would have named. Three callers with three numbers, one copy of tap_the_red, the arm for a number from the list. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`; where another compiler lays the tables otherwise, the second row names something else.
   A wine cellar: a cask gets a chalk line. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-second-word.o */
/* c2r-accepted: tap_the_red red+120 rows-unread .chalk_line 1/0 */
/* c2r-mutant: ck-row-word */
struct cask { long litres; int year, leaks; int cork, tasted; };
struct guest { int thirst, coins, songs; };
extern int candles, spiders, sober;
int hold_against_the_light(int glass);
void murmur(const char *what, int cask, int much, int more);
void knock_on_wood(int cask, int why);
void cellar_list(const char *when, int cask, long litres, int year, int leaks, int cork, int tasted);

/* the red casks and the white ones, seven of each, in one long row */
static struct cask red[7] = { { 200, 61, 0, 1, 0 }, { 180, 64, 1, 1, 0 }, { 220, 59, 0, 2, 0 }, { 90, 45, 3, 1, 2 }, { 200, 66, 0, 1, 0 }, { 210, 66, 0, 1, 0 }, { 150, 62, 2, 2, 1 } };
static struct cask white[7] = { { 100, 67, 0, 1, 0 }, { 110, 67, 0, 1, 0 }, { 120, 68, 0, 1, 0 }, { 80, 65, 1, 1, 0 }, { 100, 66, 0, 2, 0 }, { 140, 68, 0, 1, 0 }, { 60, 58, 2, 1, 3 } };
_Static_assert(sizeof(struct cask) == 24 && sizeof red == 168, "from a white cask to the red one of the same number it is 168 bytes");
void cask_by_heart(int n);
void cask_from_the_list(int n);

static inline int tap_the_red(int n, const struct guest *g, int glasses)
{
	struct cask *c = &red[n];
	int poured = 0;
	if (__builtin_constant_p(n)) {
		/* a chalk line: 8 bytes, the cask; 8 bytes, the number; 8 bytes, how far from them the place lies where it was drawn */
		__asm__ volatile("1:\n"
			"	.pushsection .chalk_line, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.quad 5\n"
			"	.quad 1b - .\n"
			"	.popsection\n"
			: : "i" (&red[5]));
		cask_by_heart(n);
	} else {
		/* two lines from one operand: the white cask, and the one 168 bytes before it */
		__asm__ volatile("1:\n"
			"	.pushsection .chalk_line, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.quad 5\n"
			"	.quad 1b - .\n"
			"	.quad %c0 - 168\n"
			"	.quad 5\n"
			"	.quad 1b - .\n"
			"	.popsection\n"
			: : "i" (&white[5]));
		cask_from_the_list(n);
	}
	cellar_list("before", n, c->litres, c->year, c->leaks, c->cork, c->tasted);
	for (int i = 0; i < glasses; i++) {
		int cloudy = hold_against_the_light(i) + c->leaks;
		if (cloudy > 7) { murmur("let it settle", n, cloudy, i); c->tasted++; continue; }
		if (candles < 1) { murmur("a candle", n, candles, i); candles += 6; }
		if (sober < 2) { murmur("who's counting", n, sober, poured); poured++; knock_on_wood(n, 1); }
		c->litres--;
		poured++;
	}
	if (c->leaks > 2) { murmur("a bucket under it", n, c->leaks, poured); c->litres -= c->leaks; knock_on_wood(n, 2); }
	if (c->year < 60) { murmur("not for everybody", n, c->year, g->coins); poured = 0; }
	if (g->songs > 3) { murmur("not so loud", n, g->songs, poured); sober--; knock_on_wood(n, g->songs); }
	if (g->coins < poured) { murmur("on the slate, then", n, g->coins, poured); sober++; }
	if (spiders > 20) { murmur("a good sign", n, spiders, c->year); spiders += 2; }
	if (c->litres < 10) { murmur("the white instead", n, (int)white[n].litres, poured); white[n].tasted++; c->litres = 0; knock_on_wood(n, 3); }
	c->tasted += poured > 0;
	cellar_list("after", n, c->litres, c->year, c->leaks, c->cork, c->tasted);
	return poured;
}
int red_for_the_choir(const struct guest *g) { return tap_the_red(0, g, hold_against_the_light(0)); }
int red_for_the_doctor(const struct guest *g, int glasses) { return tap_the_red(2, g, glasses) + candles; }
int red_for_the_bride(const struct guest *g, int glasses) { return tap_the_red(5, g, glasses * 6); }
