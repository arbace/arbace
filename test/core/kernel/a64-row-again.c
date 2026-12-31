/* The same row twice: once in the arm for a known number, and once more after the question, in any case, both times through one inline function that has the table's first element handed in. In gaze it's tubes[0]. Three callers with two numbers, one copy of gaze; gcc answers that the number isn't known and calls tube_from_the_catalogue. In the object there is one row, against tubes+0, and it's the one that asks nothing: that it's there says nothing about the answer. In wind it's clocks[0]. All three callers hand in 3, gcc makes a copy for it, wind.constprop.0, answers there that the number is known, and calls clock_by_heart. In the object there are two rows, both against clocks+0, with two places, 8 bytes apart: the first is there because the number is known, the second in any case. (At -O1 no copy is made and neither number is known, and each table has one row, against tubes+0 and against clocks+0. With -fno-toplevel-reorder the copies, the answers and the elements are the same, only the places of the clocks' rows are others.) So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   An observatory: paper stars on the telescopes, wax on the clocks. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-again.o */
/* c2r-accepted: gaze tubes+0 rows paper_stars 1/1 */
/* c2r-left: wind_at_dusk a call of wind, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of clocks in wind */
/* c2r-left: wind_at_midnight a call of wind, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of clocks in wind */
/* c2r-left: wind_on_sundays a call of wind, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of clocks in wind */
/* c2r-says: gcc's object has 1 row of tubes+0 in paper_stars, in the code of gaze, and the Rust writes 1 there: which statement gcc's come from can't be told */
/* c2r-mutant: key-any-beside */
/* c2r-mutant: key-row-fewer */
struct tube { long nights; int lenses, scratches; short dew, tilt; int comets; };
struct clock { long seconds; int weights, cogs; short late, oil; int struck; };
struct night { int clouds, moon, cold, guests; };
extern int candles, ink, owls;
int count_to_ten(int from);
void whisper_in_the_dark(const char *what, int number, int much, int more);
void go_down_the_stairs(int number, int why);
void night_book(const char *when, int number, long much, int one, int two, int three, int four);

struct tube tubes[7];
struct clock clocks[6];
void tube_by_heart(int n);
void tube_from_the_catalogue(int n);
void clock_by_heart(int n);
void clock_from_the_catalogue(int n);

/* a paper star on a tube: 8 bytes, its points; 8 bytes, the tube; 8 bytes, how far from them the place lies where it was glued on */
static inline void glue_a_star(const struct tube *t)
{
	__asm__ volatile("9:\n"
		"	.pushsection paper_stars, \"a\"\n"
		"	.balign 8\n"
		"	.quad 5\n"
		"	.quad %c0\n"
		"	.quad 9b - .\n"
		"	.popsection\n"
		: : "i" (t));
}
/* a drop of wax on a clock: 8 bytes, how far from them the place lies where it fell; 8 bytes, the hour; 8 bytes, the clock */
static inline void drop_some_wax(const struct clock *c)
{
	__asm__ volatile("12:\n"
		"	.pushsection wax_drops, \"a\"\n"
		"	.balign 8\n"
		"	.quad 12b - .\n"
		"	.quad 23\n"
		"	.quad %c0\n"
		"	.popsection\n"
		: : "i" (c));
}

/* its callers have two numbers: nobody knows it by heart */
static inline int gaze(int n, const struct night *s, int hours)
{
	struct tube *t = &tubes[n];
	int seen = 0;
	if (__builtin_constant_p(n)) {
		glue_a_star(&tubes[0]);
		tube_by_heart(n);
	} else
		tube_from_the_catalogue(n);
	/* and one more for the same tube, known or not */
	glue_a_star(&tubes[0]);
	night_book("cap off", n, t->nights, t->lenses, t->scratches, t->tilt, t->comets);
	for (int h = 0; h < hours; h++) {
		int blur = count_to_ten(h) + s->clouds;
		if (blur > 11) { whisper_in_the_dark("a cloud", n, blur, h); t->tilt++; continue; }
		if (t->dew > 2) { whisper_in_the_dark("a dry cloth", n, t->dew, seen); t->dew = 0; }
		if (candles > 1) { whisper_in_the_dark("put that light out", n, candles, h); candles--; go_down_the_stairs(n, 1); }
		t->nights++;
		seen += 3;
	}
	if (t->scratches > 4) { whisper_in_the_dark("that's no canal", n, t->scratches, t->lenses); t->scratches = 0; }
	if (s->moon > 20) { whisper_in_the_dark("too bright", n, s->moon, seen); seen /= 2; }
	if (ink < 1) { whisper_in_the_dark("the ink is frozen", n, ink, s->cold); ink += 3; go_down_the_stairs(n, 2); }
	if (seen > 30) { whisper_in_the_dark("one has a tail", n, seen, t->comets); t->comets++; }
	if (s->guests) { whisper_in_the_dark("don't lean on it", n, s->guests, t->tilt); t->tilt = 0; }
	if (owls) { whisper_in_the_dark("only an owl", n, owls, hours); owls = 0; }
	night_book("cap on", n, t->nights, t->lenses, t->scratches, t->tilt, t->comets);
	return seen;
}
int gaze_at_the_moon(const struct night *s) { return gaze(1, s, count_to_ten(0)); }
int gaze_at_saturn(const struct night *s, int hours) { return gaze(4, s, hours) + owls; }
int gaze_at_nothing(const struct night *s, int hours) { return gaze(1, s, hours / 2); }

/* and this one's have one: a copy is made that does */
static inline int wind(int n, const struct night *s, int turns)
{
	struct clock *c = &clocks[n];
	int clicks = 0;
	if (__builtin_constant_p(n)) {
		drop_some_wax(&clocks[0]);
		clock_by_heart(n);
	} else
		clock_from_the_catalogue(n);
	/* the hand shakes on the way back too, known or not */
	drop_some_wax(&clocks[0]);
	night_book("door open", n, c->seconds, c->weights, c->cogs, c->late, c->struck);
	while (turns-- > 0) {
		int stiff = count_to_ten(turns) - c->oil;
		if (stiff > 6) { whisper_in_the_dark("a drop of oil", n, stiff, turns); c->oil += 3; continue; }
		if (c->weights < 2) { whisper_in_the_dark("the other weight", n, c->weights, clicks); c->weights++; go_down_the_stairs(n, 3); }
		c->seconds += 3600;
		clicks += 8;
	}
	if (c->late > 1) { whisper_in_the_dark("we've missed the eclipse", n, c->late, clicks); c->late = 0; go_down_the_stairs(n, 4); }
	if (c->cogs < 12) { whisper_in_the_dark("something fell", n, c->cogs, owls); c->cogs++; }
	if (s->cold > 15) { whisper_in_the_dark("the pendulum is shorter", n, s->cold, c->late); c->late--; }
	if (candles < 1) { whisper_in_the_dark("I can't see the dial", n, candles, clicks); candles += 2; }
	if (s->guests > 5) { whisper_in_the_dark("yes, it strikes", n, s->guests, c->struck); c->struck++; }
	if (c->seconds > 86400) { whisper_in_the_dark("tomorrow already", n, (int)c->seconds, clicks); c->seconds -= 86400; }
	night_book("door shut", n, c->seconds, c->weights, c->cogs, c->late, c->struck);
	return clicks;
}
int wind_at_dusk(const struct night *s) { return wind(3, s, count_to_ten(5)); }
int wind_at_midnight(const struct night *s, int turns) { return wind(3, s, turns) + candles; }
int wind_on_sundays(const struct night *s, int turns) { return wind(3, s, turns * 7); }
