/* A row that an asm statement writes into a section of its own only where gcc knows a number, in a `static inline` function that gcc doesn't take into its callers: it keeps one clone for the number they all hand on, answers `__builtin_constant_p` with 1 there, and the clone's code has the row, with the address of the element that number chooses. Seven families, each with an array, a section and callers of its own; in the first six the operand is a local pointer, made of the number before it is asked about, in 7 the number itself stands in the operand. By gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`: 1, 2, 3, 5 and 7 have a clone, NAME.constprop.0, and its one row, which in 5 names the element after the one the callers gave; in 3 a second function has the same row again, unasked. 4 (another number in the unit) and 6 (the address taken) have no clone: the function is taken into each caller, a row in each, and in 6 it stands beside them as itself, without a row.
   The plots of a kitchen garden: a plot whose number is known beforehand gets a plate on the wall. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-proof.o */
/* c2r-left: roses_in_may gcc's object has a row of roses in spray_rose */
/* c2r-left: roses_in_june gcc's object has a row of roses in spray_rose */
/* c2r-left: herbs_at_dawn gcc's object has a row of herbs in water_herbs */
/* c2r-left: herbs_until gcc's object has a row of herbs in water_herbs */
/* c2r-left: apples_for_pie gcc's object has a row of apples there */
/* c2r-left: apples_for_cider gcc's object has a row of apples there */
/* c2r-left: apples_for_the_school gcc's object has a row of apples there */
/* c2r-left: air_melons gcc may have a number for it in melons_in_the_evening, which stays in C and calls it there */
/* c2r-left: melons_in_the_morning gcc's object has a row of melons there */
/* c2r-left: melons_in_the_evening gcc's object has a row of melons there */
/* c2r-left: net_currants gcc's object has no function net_currants */
/* c2r-left: currants_in_june gcc's object has a row of currants in net_currants */
/* c2r-left: currants_in_july gcc's object has a row of currants in net_currants */
/* c2r-proof: beans_after_noon hoe_beans 0 row beans */
/* c2r-proof: beans_before_noon hoe_beans 0 row beans */
/* c2r-proof: vines_after_frost prune_vine 0 row vines */
/* c2r-proof: vines_in_march prune_vine 0 row vines */
/* c2r-text: o0 = sym beans, o0_at = const { C2R_ROW.wrapping_add(1) as i64 } */
/* c2r-text: >(w, cuts, true) */
/* c2r-text: >(w, hours, true) */
/* c2r-mutant: ck-row */
/* c2r-mutant: ck-row-alone */
/* c2r-mutant: ck-row-sight */
/* c2r-mutant: ck-by-names */
/* a plate on a wall: 8 bytes, which plot; 4 bytes, how far from them the place lies where it was asked for; 4 bytes left blank */
#define PLATE(wall, plot) \
	__asm__ volatile("1:\n" \
		"	.pushsection " wall ", \"a\"\n" \
		"	.balign 8\n" \
		"	.quad %c0\n" \
		"	.word 1b - .\n" \
		"	.word 0\n" \
		"	.popsection\n" \
		: : "i" (plot))

struct plot { int water, weeds; short stems, fruit; int spent; };
struct weather { int rain, heat, wind; };
extern int well, compost, barrow;
int ask_the_almanac(int day);
void ring_the_gardener(int plot, int why);
void write_in_the_book(const char *what, int plot, int much);

/* 1. the herb beds, three to a terrace: two callers, one bed */
struct plot herbs[9];
static inline int water_herbs(int terrace, int place, const struct weather *w, int days)
{
	struct plot *herb = &herbs[terrace * 3 + place];
	int bed = terrace * 3 + place, given = 0;
	if (__builtin_constant_p(bed))
		PLATE(".herb_wall", herb);
	for (int day = 0; day < days; day++) {
		int need = 12 + w->heat / 3 - w->rain * 2 + ask_the_almanac(day);
		if (w->wind > 6) need += need / 4;
		if (need <= 0) { write_in_the_book("herbs left dry", bed, day); continue; }
		if (need > well) { ring_the_gardener(bed, 1); need = well; }
		well -= need;
		herb->water += need;
		if (herb->water > 90) { ring_the_gardener(bed, 2); herb->water = 90; herb->weeds++; }
		if (herb->weeds > 5) { write_in_the_book("herbs weeded", bed, herb->weeds); compost += herb->weeds; herb->weeds = 0; }
		given += need;
	}
	if (herb->stems < 4 && given > 60) { ring_the_gardener(bed, 9); herb->stems += 2; barrow -= 2; }
	if (herb->fruit > 10) { write_in_the_book("herbs cut", bed, herb->fruit); barrow += herb->fruit; herb->fruit = 0; }
	herb->spent += given;
	write_in_the_book("herbs watered", bed, given);
	return given;
}
int herbs_at_dawn(const struct weather *w) { return water_herbs(1, 2, w, ask_the_almanac(0)); }
int herbs_until(const struct weather *w, int day) { return water_herbs(1, 2, w, day) + well; }

/* 2. the vines: one number, and all the work goes through the pointer */
struct plot vines[8];
static inline int prune_vine(int post, const struct weather *w, int cuts)
{
	struct plot *vine = &vines[post];
	int carried = 0;
	if (__builtin_constant_p(post))
		PLATE(".vine_wall", vine);
	while (cuts-- > 0 && vine->stems > 3) {
		int length = ask_the_almanac(cuts) + w->heat / 5;
		if (w->wind > 8) { ring_the_gardener(post, 3); length /= 2; }
		if (length < 2) { write_in_the_book("vine too short", post, length); break; }
		vine->stems--;
		if (vine->fruit > vine->stems * 4) { vine->fruit -= 2; barrow += 2; write_in_the_book("grapes taken", post, 2); }
		if (carried + length > 40) { compost += carried; write_in_the_book("cuttings carried", post, carried); carried = 0; }
		carried += length;
	}
	if (vine->weeds > 6) { write_in_the_book("vine weeded", post, vine->weeds); compost += vine->weeds; vine->weeds = 0; }
	if (vine->water < 10 && well > 25) { well -= 25; vine->water += 25; ring_the_gardener(post, 10); }
	compost += carried;
	vine->spent += carried;
	write_in_the_book("vine pruned", post, vine->stems);
	return vine->stems;
}
int vines_in_march(const struct weather *w) { return prune_vine(6, w, ask_the_almanac(60)); }
int vines_after_frost(const struct weather *w, int cuts) { return prune_vine(6, w, cuts) - barrow; }

/* 3. the roses: one of them gets a second plate, from a function that asks nothing */
struct plot roses[6];
static inline int spray_rose(int bush, const struct weather *w, int rounds)
{
	int *soil = &roses[bush].water;
	int used = 0;
	if (__builtin_constant_p(bush))
		PLATE(".rose_wall", soil);
	for (int r = 0; r < rounds; r++) {
		int dose = 5 + ask_the_almanac(r) % 7 + w->rain;
		if (w->wind > 4) { write_in_the_book("rose too windy", bush, w->wind); dose += 3; }
		if (dose > well / 2) { ring_the_gardener(bush, 4); dose = well / 2; }
		well -= dose * 2;
		*soil += dose;
		if (roses[bush].weeds > dose) { compost += dose; roses[bush].weeds -= dose; } else roses[bush].weeds = 0;
		if (roses[bush].fruit < roses[bush].stems) { roses[bush].fruit++; write_in_the_book("rose in bud", bush, roses[bush].fruit); }
		used += dose;
	}
	if (roses[bush].stems > 12) { write_in_the_book("rose thinned", bush, roses[bush].stems); compost += roses[bush].stems - 12; roses[bush].stems = 12; }
	if (*soil > 80) { ring_the_gardener(bush, 11); *soil -= 15; }
	roses[bush].spent += used;
	write_in_the_book("rose sprayed", bush, used);
	return used;
}
int roses_in_may(const struct weather *w) { return spray_rose(4, w, ask_the_almanac(121)); }
int roses_in_june(const struct weather *w, int rounds) { return spray_rose(4, w, rounds) + 1; }
void name_the_rose(void) { PLATE(".rose_wall", &roses[4]); write_in_the_book("rose named", 4, roses[4].stems); }

/* 4. the apple trees: two callers for one tree and one for another */
struct plot apples[10];
static inline int pick_apples(int tree, const struct weather *w, int baskets)
{
	struct plot *trunk = apples + tree;
	int picked = 0;
	if (__builtin_constant_p(tree))
		PLATE(".apple_wall", trunk);
	while (baskets-- > 0) {
		int full = 20 + ask_the_almanac(baskets) % 9 - w->rain;
		if (w->wind > 7) { compost += 4; trunk->fruit -= 4; write_in_the_book("apples blown down", tree, 4); }
		if (trunk->fruit < full) { ring_the_gardener(tree, 5); full = trunk->fruit; }
		if (full <= 0) { write_in_the_book("apples all gone", tree, picked); break; }
		trunk->fruit -= full;
		barrow += full;
		if (barrow > 200) { write_in_the_book("barrow emptied", tree, barrow); barrow = 0; }
		picked += full;
	}
	trunk->spent += picked;
	write_in_the_book("apples picked", tree, picked);
	return picked;
}
int apples_for_pie(const struct weather *w) { return pick_apples(2, w, 1); }
int apples_for_cider(const struct weather *w, int baskets) { return pick_apples(2, w, baskets) / 3; }
int apples_for_the_school(const struct weather *w, int baskets) { return pick_apples(7, w, baskets + 1); }

/* 5. the bean rows: the plate is for the row behind the one that is hoed */
struct plot beans[8];
static inline int hoe_beans(int row, const struct weather *w, int hours)
{
	const struct plot *behind = &beans[row + 1];
	int pulled = 0;
	if (__builtin_constant_p(row))
		PLATE(".bean_wall", behind);
	for (int h = 0; h < hours; h++) {
		int pace = 9 - w->heat / 6 + ask_the_almanac(h) % 3;
		if (w->rain > 3) { write_in_the_book("beans too wet", row, w->rain); pace /= 2; }
		if (pace <= 0) { ring_the_gardener(row, 6); break; }
		if (beans[row].weeds < pace) pace = beans[row].weeds;
		beans[row].weeds -= pace;
		compost += pace;
		if (beans[row].stems > 30 && pace > 5) { beans[row].stems--; write_in_the_book("bean cut by mistake", row, beans[row].stems); }
		if (compost > 500) { ring_the_gardener(row, 7); compost -= 100; barrow += 100; }
		pulled += pace;
	}
	if (beans[row].fruit > 40) { write_in_the_book("beans picked", row, beans[row].fruit); barrow += beans[row].fruit; beans[row].fruit = 0; }
	if (beans[row].water < 12 && well > 30) { well -= 30; beans[row].water += 30; ring_the_gardener(row, 12); }
	beans[row].spent += pulled;
	write_in_the_book("beans hoed", row, pulled);
	return pulled;
}
int beans_before_noon(const struct weather *w) { return hoe_beans(3, w, 12 - ask_the_almanac(200)); }
int beans_after_noon(const struct weather *w, int hours) { return hoe_beans(3, w, hours) + compost; }

/* 6. the melon frames: whoever has the address may ask for any of them */
struct plot melons[5];
static inline int air_melons(int frame, const struct weather *w, int hours)
{
	struct plot *first = &melons[0], *glass = first + frame;
	int open = 0;
	if (__builtin_constant_p(frame))
		PLATE(".melon_wall", glass);
	for (int h = 0; h < hours; h++) {
		int warmth = w->heat + ask_the_almanac(h) - glass->water / 8;
		if (w->wind > 5) { write_in_the_book("melons shut for wind", frame, w->wind); continue; }
		if (warmth < 14) { ring_the_gardener(frame, 8); break; }
		if (warmth > 30) { int drink = warmth - 30; if (drink > well) drink = well; well -= drink; glass->water += drink; write_in_the_book("melons given a drink", frame, drink); }
		if (glass->fruit > 2 && glass->weeds > 0) { glass->weeds--; compost++; }
		glass->water--;
		open++;
	}
	glass->spent += open;
	write_in_the_book("melons aired", frame, open);
	return open;
}
int melons_in_the_morning(const struct weather *w) { return air_melons(1, w, 3); }
int melons_in_the_evening(const struct weather *w, int hours) { return air_melons(1, w, hours) * 2; }
int (*const melons_on_request)(int, const struct weather *, int) = air_melons;

/* 7. the currant bushes: no pointer, the number itself stands in the operand */
struct plot currants[4];
static inline int net_currants(int bush, const struct weather *w, int nets)
{
	int spread = 0;
	if (__builtin_constant_p(bush))
		PLATE(".currant_wall", &currants[bush]);
	while (nets-- > 0) {
		int birds = ask_the_almanac(nets) - w->rain;
		if (w->wind > 6) { write_in_the_book("net blown off", bush, w->wind); birds += 2; }
		if (birds > 9) { ring_the_gardener(bush, 13); currants[bush].fruit -= birds; }
		if (currants[bush].fruit <= 0) { write_in_the_book("currants eaten", bush, birds); currants[bush].fruit = 0; break; }
		if (currants[bush].weeds > 3) { compost += 3; currants[bush].weeds -= 3; }
		spread += 2;
	}
	if (currants[bush].stems > 15) { write_in_the_book("currant thinned", bush, currants[bush].stems); compost += 5; currants[bush].stems -= 5; }
	if (currants[bush].water < 8 && well > 20) { well -= 20; currants[bush].water += 20; ring_the_gardener(bush, 14); }
	if (currants[bush].fruit > 50) { write_in_the_book("currants picked", bush, 50); barrow += 50; currants[bush].fruit -= 50; }
	currants[bush].spent += spread;
	write_in_the_book("currants netted", bush, spread);
	return spread;
}
int currants_in_june(const struct weather *w) { return net_currants(2, w, ask_the_almanac(160)); }
int currants_in_july(const struct weather *w, int nets) { return net_currants(2, w, nets) + barrow; }
