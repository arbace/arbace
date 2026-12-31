/* A question that's reached through a function in between. lead_up hands its number and the piece on to `take`, and it's `take` that asks about the number and has the row. Both callers of lead_up give 4, and gcc has one clone of it, lead_up.constprop.0 (it's long enough for that; a shorter one gcc would put into each caller). `take` is only declared inline, and it's gcc's own choice to put it into both that call it: there's neither a copy nor a clone of it in the object. So it says that the number is known, and the row in lead_up's clone names ropes[4], which is right. cut_steps calls `take` as well, with a piece of another table and the number 7 written out: known there too, and its row names axes[7]. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`. -Os does the same; at -O1 `take` goes in too, but lead_up isn't cloned and its number isn't known; at -O3 lead_up itself goes into its callers, with a row in each; at -O0 `take` stands alone, and there's no row at all.
   A hut of mountain guides: what's taken from a shelf gets an entry. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-handed-on.o */
/* c2r-left: lead_up a function no printed call gives an address (called by up_the_north_side, up_with_the_school, not printed) */
/* c2r-left: up_the_north_side gcc's object has a row of ropes in lead_up */
/* c2r-left: up_with_the_school gcc's object has a row of ropes in lead_up */
/* c2r-proof: cut_steps take 0 names gear_by_heart */
/* c2r-mutant: ck-row-between */
/* c2r-mutant: key-any-address */
struct gear { long bought; int metres, knots; int worn, lent; };
struct party { int guests, songs, blisters; };
extern int fog, tea, daylight;
int look_at_the_sky(int hour);
void call_back(const char *what, int number, int much, int more);

struct gear ropes[6];
struct gear axes[9];
void gear_by_heart(int n);
void gear_from_the_book(int n);

/* what's taken from a shelf is written down; small enough to become a part of whoever takes */
static inline void take(int n, struct gear *piece)
{
	if (__builtin_constant_p(n)) {
		/* an entry: 8 bytes, the piece; 8 bytes, how far from them the place lies where it was taken */
		__asm__ volatile("1:\n"
			"	.pushsection .shelf_entry, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.quad 1b - .\n"
			"	.popsection\n"
			: : "i" (piece));
		gear_by_heart(n);
	} else
		gear_from_the_book(n);
}

static inline int lead_up(int n, const struct party *p, int hours)
{
	struct gear *rope = &ropes[n];
	int height = 0;
	take(n, &ropes[n]);
	while (hours-- > 0) {
		int cloud = look_at_the_sky(hours);
		if (cloud > 6) { call_back("wait here", n, cloud, hours); fog++; daylight--; continue; }
		if (rope->knots < p->guests) { call_back("another knot", n, rope->knots, p->guests); rope->knots++; }
		height += 300 - 10 * p->songs;
	}
	if (p->blisters > 2) { call_back("sit down a moment", n, p->blisters, height); daylight--; height -= 50; }
	if (tea < p->guests) { call_back("half a cup each", n, tea, p->guests); tea = 0; }
	if (fog > 3) { call_back("hold on to the rope", n, fog, rope->metres); rope->worn += fog; }
	if (daylight < 2) { call_back("we sleep in the hut", n, daylight, height); height = 0; daylight = 12; }
	if (rope->lent) { call_back("whose rope is this", n, rope->lent, rope->metres); rope->lent = 0; tea++; }
	if (rope->metres < 30) { call_back("it won't reach", n, rope->metres, height); height -= 100; rope->knots--; }
	if (p->songs > 4) { call_back("mind the snow", n, p->songs, height); fog += 2; daylight--; }
	if (height > 2000) { call_back("don't look down", n, height, p->guests); rope->knots++; tea--; }
	if (rope->worn > 40) { call_back("a new one next year", n, rope->worn, (int)rope->bought); rope->worn = 0; }
	rope->worn++;
	return height;
}
int up_the_north_side(const struct party *p) { return lead_up(4, p, look_at_the_sky(5)); }
int up_with_the_school(const struct party *p, int hours) { return lead_up(4, p, hours) - tea; }

int cut_steps(int steps)
{
	take(7, &axes[7]);
	axes[7].worn += steps / 100;
	return axes[7].worn;
}
