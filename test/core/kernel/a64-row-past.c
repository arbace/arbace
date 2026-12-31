/* Two tables, and one place that both can name. `fiddles` and `flutes` are static, and gcc lays them one right behind the other, `fiddles` the lower: at .data+0 with 120 bytes, and `flutes` at .data+0x78. The arm for a number known by heart names the place one past the end of the fiddles, `&fiddles[5]`, which C allows; the arm for a number from the catalogue names the first flute, `&flutes[0]`. The assembler names both by their section only, .data+0x78, and with the same number beside it one row looks like the other. Three callers with three numbers, one copy of sell_a_fiddle, the arm for a number from the catalogue: the row in the object is that of the first flute. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`; where another compiler lays the tables otherwise, the two rows differ.
   A violin maker's shop: a card tells where the wall of fiddles ends. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-past.o */
/* c2r-accepted: sell_a_fiddle fiddles+120 rows .wall_card 1/1 */
/* c2r-mutant: ck-row-inside */
struct fiddle { long price; int strings, cracks; short varnish, lent; int sold; };
struct flute { long price; int holes, dents; };
struct buyer { int coins, ears, uncles; };
extern int resin, dust, visitors;
int listen_at_the_door(int bar);
void say_politely(const char *what, int fiddle, int much, int more);
void sigh(int fiddle, int why);
void ledger(const char *when, int fiddle, long price, int strings, int cracks, int varnish, int sold);

/* the fiddles hang on the wall, and right behind the last of them begin the flutes */
static struct fiddle fiddles[5] = { { 90, 4, 0, 3, 0, 0 }, { 120, 4, 1, 5, 0, 0 }, { 60, 3, 2, 1, 1, 0 }, { 400, 4, 0, 9, 0, 0 }, { 75, 4, 3, 2, 0, 0 } };
static struct flute flutes[3] = { { 30, 6, 0 }, { 45, 7, 1 }, { 20, 6, 4 } };
_Static_assert(sizeof fiddles == 120 && _Alignof(struct flute) == 8, "no room between the two");
void fiddle_by_heart(int n);
void fiddle_from_the_catalogue(int n);

static inline int sell_a_fiddle(int n, const struct buyer *b, int bars)
{
	struct fiddle *f = &fiddles[n];
	int liked = 0;
	if (__builtin_constant_p(n)) {
		/* a card where the wall ends: 8 bytes, the place behind the last fiddle; 4 bytes, how many there are; 4 bytes, how far from them the place lies where it was written */
		__asm__ volatile("1:\n"
			"	.pushsection .wall_card, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 5\n"
			"	.word 1b - .\n"
			"	.popsection\n"
			: : "i" (&fiddles[5]));
		fiddle_by_heart(n);
	} else {
		/* a card for the first flute: 8 bytes, the flute; 4 bytes, how many come before it; 4 bytes, the way back as above */
		__asm__ volatile("2:\n"
			"	.pushsection .wall_card, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 5\n"
			"	.word 2b - .\n"
			"	.popsection\n"
			: : "i" (&flutes[0]));
		fiddle_from_the_catalogue(n);
	}
	ledger("shown", n, f->price, f->strings, f->cracks, f->varnish, f->sold);
	for (int bar = 0; bar < bars; bar++) {
		int sour = listen_at_the_door(bar) - b->ears;
		if (sour > 5) { say_politely("it wants tuning", n, sour, bar); f->price -= 2; continue; }
		if (f->strings < 4) { say_politely("a string", n, f->strings, bar); f->strings++; sigh(n, 1); }
		if (resin < 1) { say_politely("resin", n, resin, liked); resin += 5; }
		liked++;
	}
	if (f->cracks > 2) { say_politely("that's only the varnish", n, f->cracks, f->varnish); f->price /= 2; sigh(n, 2); }
	if (f->lent) { say_politely("it's still at the wedding", n, f->lent, liked); f->lent = 0; }
	if (b->uncles) { say_politely("ask the uncle", n, b->uncles, b->coins); visitors += b->uncles; sigh(n, b->uncles); }
	if (b->coins < f->price) { say_politely("or a flute", n, (int)flutes[0].price, b->coins); flutes[0].dents++; liked--; }
	if (dust > 8) { say_politely("one moment, a cloth", n, dust, liked); dust = 0; f->varnish++; }
	if (visitors > 12) { say_politely("please don't all play", n, visitors, liked); sigh(n, 3); }
	f->sold += liked > 3;
	ledger("sold", n, f->price, f->strings, f->cracks, f->varnish, f->sold);
	return liked;
}
int fiddle_for_the_pupil(const struct buyer *b) { return sell_a_fiddle(0, b, listen_at_the_door(0)); }
int fiddle_for_the_dance(const struct buyer *b, int bars) { return sell_a_fiddle(2, b, bars) + visitors; }
int fiddle_for_the_master(const struct buyer *b, int bars) { return sell_a_fiddle(3, b, bars * 4); }
