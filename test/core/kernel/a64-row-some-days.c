/* The same row in both arms, but in one of them only on some days. In visit the arm for a known number writes a row of hives[0]; the other arm writes the same row through the same inline function, but behind an `if` of its own, on a field of a parameter. All three callers hand in 3, gcc makes a copy for it, visit.constprop.0, answers there that the number is known, and calls hive_by_heart. In the object there is one row, against hives+0, and its place is passed in any case. (At -O1 no copy is made and the number isn't known, and there is one row against hives+0 too; but its place is an instruction that a branch on the field jumps over. So that the row is there doesn't say which arm it is from.)
   In fill the row's statement stands within the question's own operand, and once more after the question, in any case. An operand that does something is never known, and what it would do is never done: gcc makes a copy for the one number of the callers, fill.constprop.0, and even there it answers no, and calls vat_from_the_slate. In the object there is one row, against vats+0, from the statement after the question. (At -O1 the same without a copy.) With -fno-toplevel-reorder the rows are the same, only visit comes before fill. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A beekeeper: pebbles on the lids, chalk on the vats. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-some-days.o */
/* c2r-accepted: visit hives+0 rows lid_pebbles 1/1 */
/* c2r-says: gcc's object has 1 row of hives+0 in lid_pebbles, in the code of visit, and the Rust writes 1 there: which statement gcc's come from can't be told */
/* c2r-mutant: key-any-beside */
/* c2r-mutant-ends: key-twin-way ok, whole */
struct hive { long bees; int frames, mites; short lid, wax; int honey; int visits; };
struct vat { int litres, heat; short tap, lid; int stirred; };
struct day { int warm, windy, lime_in_flower, visitors; };
extern int smoke, stings, sugar;
int listen_at_the_wall(int frame);
void say_it_softly(const char *what, int number, int much, int more);
void walk_away_slowly(int number, int why);
void bee_book(const char *when, int number, long bees, int frames, int mites, int honey, int visits);

struct hive hives[8];
struct vat vats[5];
void hive_by_heart(int n);
void hive_from_the_slate(int n);
void vat_by_heart(int n);
void vat_from_the_slate(int n);

/* a pebble on the lid of the first hive: 8 bytes, the place where it was put down, an instruction that does nothing; 8 bytes, the hive */
static inline void put_a_pebble(const struct hive *h)
{
	__asm__ volatile("8:	nop\n"
		"	.pushsection lid_pebbles, \"a\"\n"
		"	.balign 8\n"
		"	.quad 8b, %c0\n"
		"	.popsection\n"
		: : "i" (h));
}

static inline int visit(int n, const struct day *d, int frames)
{
	struct hive *h = &hives[n];
	int combs = 0;
	if (__builtin_constant_p(n)) {
		put_a_pebble(&hives[0]);
		hive_by_heart(n);
	} else {
		/* who has to look at the slate puts it down only when the lime is in flower */
		if (d->lime_in_flower)
			put_a_pebble(&hives[0]);
		hive_from_the_slate(n);
	}
	bee_book("opened", n, h->bees, h->frames, h->mites, h->honey, h->visits);
	for (int f = 0; f < frames; f++) {
		int hum = listen_at_the_wall(f) - d->warm;
		if (hum > 9) { say_it_softly("not today", n, hum, f); stings++; walk_away_slowly(n, 1); continue; }
		if (h->mites > 20) { say_it_softly("powder", n, h->mites, f); h->mites /= 2; }
		if (smoke < 1) { say_it_softly("the pipe is out", n, smoke, combs); smoke += 10; }
		if (h->honey > 3) { h->honey -= 3; combs++; }
		smoke--;
	}
	if (h->wax > 7) { say_it_softly("candles", n, h->wax, combs); h->wax = 0; }
	if (h->lid) { say_it_softly("a stone on the lid", n, h->lid, d->windy); h->lid = 0; walk_away_slowly(n, 2); }
	if (h->honey < 2) { say_it_softly("they need sugar", n, h->honey, sugar); sugar -= 2; h->honey += 2; }
	if (d->visitors > 1) { say_it_softly("stand behind me", n, d->visitors, stings); walk_away_slowly(n, 3); }
	if (h->bees < 5000) { say_it_softly("where's the queen", n, (int)h->bees, h->frames); h->frames--; }
	h->visits++;
	bee_book("closed", n, h->bees, h->frames, h->mites, h->honey, h->visits);
	return combs;
}
int visit_in_the_morning(const struct day *d) { return visit(3, d, listen_at_the_wall(0)); }
int visit_with_the_vicar(const struct day *d, int frames) { return visit(3, d, frames) + stings; }
int visit_before_the_storm(const struct day *d, int frames) { return visit(3, d, frames / 2); }

static inline int fill(int n, const struct day *d, int combs)
{
	struct vat *v = &vats[n];
	int jars = 0;
	/* a chalk mark on the first vat, made while the question is being asked. 8 bytes, the place; 8 bytes, the vat */
	if (__builtin_constant_p(({
		__asm__ volatile("6:\n"
			"	.pushsection vat_chalk, \"a\"\n"
			"	.balign 8\n"
			"	.quad 6b, %c0\n"
			"	.popsection\n"
			: : "i" (&vats[0]));
		n; })))
		vat_by_heart(n);
	else
		vat_from_the_slate(n);
	/* and once more when it has been answered */
	__asm__ volatile("6:\n"
		"	.pushsection vat_chalk, \"a\"\n"
		"	.balign 8\n"
		"	.quad 6b, %c0\n"
		"	.popsection\n"
		: : "i" (&vats[0]));
	bee_book("tap shut", n, v->litres, v->heat, v->tap, v->lid, v->stirred);
	while (combs-- > 0) {
		int drops = listen_at_the_wall(combs) + v->heat;
		if (drops < 12) { say_it_softly("warm it a little", n, drops, combs); v->heat += 4; continue; }
		if (v->litres > 60) { say_it_softly("it runs over", n, v->litres, jars); v->litres -= 10; jars += 20; walk_away_slowly(n, 4); }
		if (!v->lid) { say_it_softly("a wasp in it", n, v->litres, combs); v->lid = 1; }
		v->litres += 2;
	}
	if (v->tap) { say_it_softly("the floor", n, v->tap, v->litres); v->tap = 0; walk_away_slowly(n, 5); }
	if (v->heat > 40) { say_it_softly("too hot, that's a pity", n, v->heat, jars); v->heat = 35; }
	if (v->stirred < 3) { say_it_softly("stir it", n, v->stirred, v->litres); v->stirred++; }
	if (d->visitors) { say_it_softly("everybody gets a spoon", n, d->visitors, jars); jars -= d->visitors; }
	if (sugar < 0) { say_it_softly("who has been at the sugar", n, sugar, stings); sugar = 0; walk_away_slowly(n, 6); }
	if (d->windy > 5) { say_it_softly("shut the door", n, d->windy, v->lid); smoke = 0; }
	bee_book("labels on", n, v->litres, v->heat, v->tap, v->lid, jars);
	return jars;
}
int fill_for_the_fair(const struct day *d) { return fill(2, d, listen_at_the_wall(7)); }
int fill_for_the_aunt(const struct day *d, int combs) { return fill(2, d, combs) - stings; }
int fill_for_the_cellar(const struct day *d, int combs) { return fill(2, d, combs * 2); }
