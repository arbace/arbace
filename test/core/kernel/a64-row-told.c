/* A row with a second number beside the address (doc/core/SPEC.md §15.34). In the first seven functions the number asked for was stored just before, so gcc 15.2 knows it and writes the row behind the question, and then the same row once more in plain sight: two in its object. The Rust follows no store and has the second alone. That one is missing can only be seen if each of the Rust's rows is told, and its second number can't be the address of anything: in four functions it's in the statement itself, a long number, a size, an enumerator and a number below nought, in three it's the `long` parameter of an inline function that's handed a number too large for a signed byte, one below nought and such a size. All seven stay in C, and with them `tie_a_cord`, which nobody else calls. `on_an_ordinary_day` asks nothing, has one row, and is printed.
   A lake: cords round the stakes on its shore say how high the water stood. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-told.o */
/* c2r-left: after_the_thaw a question of its own whether something is a constant, answered 0 here: gcc's object has a row of stakes there */
/* c2r-left: after_the_flood a question of its own whether something is a constant, answered 0 here: gcc's object has a row of stakes there */
/* c2r-left: when_it_is_full a question of its own whether something is a constant, answered 0 here: gcc's object has a row of stakes there */
/* c2r-left: in_a_dry_summer a question of its own whether something is a constant, answered 0 here: gcc's object has a row of stakes there */
/* c2r-left: before_the_regatta a question of its own whether something is a constant, answered 0 here: gcc's object has a row of stakes there */
/* c2r-left: before_the_frost a question of its own whether something is a constant, answered 0 here: gcc's object has a row of stakes there */
/* c2r-left: before_the_storm a question of its own whether something is a constant, answered 0 here: gcc's object has a row of stakes there */
/* c2r-left: tie_a_cord a function no printed call gives an address (called by before_the_frost, before_the_regatta, before_the_storm, not printed), a parameter of which is an address an asm immediate holds */
/* c2r-mutant: key-row-written */
/* c2r-mutant: key-row-large */
struct stake { long length; int bark, moss; };
struct flood { char rain[96]; long hours[13]; };
struct lake { int boats, ducks; long litres; };
enum mark { DRY, LOW = 7, BRIM = 2026 };
void open_the_sluice(int sluice, long litres);

struct stake stakes[12];

/* a cord round a stake, tied where it stands: 8 bytes, the stake; 8 bytes, how high; 8 bytes, how far it is from them to the place where it was tied */
#define CORD(stake, height) \
	__asm__ volatile("3:\n" \
		"	.pushsection stake_cords, \"a\"\n" \
		"	.balign 8\n" \
		"	.quad %c0\n" \
		"	.quad %c1\n" \
		"	.quad 3b - .\n" \
		"	.popsection\n" \
		: : "i" (stake), "i" (height))

/* the same, but the height is handed to a function */
static inline __attribute__((__always_inline__)) void tie_a_cord(const struct stake *stake, long height)
{
	__asm__ volatile("4:\n"
		"	.pushsection stake_cords, \"a\"\n"
		"	.balign 8\n"
		"	.quad %c0\n"
		"	.quad %c1\n"
		"	.quad 4b - .\n"
		"	.popsection\n"
		: : "i" (stake), "i" (height));
}

/* the height is a number */
long after_the_thaw(struct lake *l, int days)
{
	l->boats = 3;
	if (__builtin_constant_p(l->boats))
		CORD(&stakes[1], 300L);
	CORD(&stakes[1], 300L);
	open_the_sluice(1, l->litres);
	return l->litres + days;
}

/* the size of a type */
long after_the_flood(struct lake *l, int days)
{
	l->ducks = 9;
	if (__builtin_constant_p(l->ducks))
		CORD(&stakes[2], sizeof(struct flood));
	CORD(&stakes[2], sizeof(struct flood));
	open_the_sluice(2, l->litres);
	return l->litres - days;
}

/* an enumerator */
long when_it_is_full(struct lake *l, int days)
{
	l->boats = 0;
	if (__builtin_constant_p(l->boats))
		CORD(&stakes[4], BRIM);
	CORD(&stakes[4], BRIM);
	open_the_sluice(3, l->litres);
	return l->litres * days;
}

/* a number below nought */
long in_a_dry_summer(struct lake *l, int days)
{
	l->ducks = 2;
	if (__builtin_constant_p(l->ducks))
		CORD(&stakes[5], (long)-45);
	CORD(&stakes[5], (long)-45);
	open_the_sluice(4, l->litres);
	return l->litres ^ days;
}

/* and handed over: a number too large for a signed byte */
long before_the_regatta(struct lake *l, int days)
{
	l->boats = 14;
	if (__builtin_constant_p(l->boats))
		tie_a_cord(&stakes[7], 480);
	tie_a_cord(&stakes[7], 480);
	open_the_sluice(5, l->litres);
	return l->litres | days;
}

/* one below nought */
long before_the_frost(struct lake *l, int days)
{
	l->ducks = 0;
	if (__builtin_constant_p(l->ducks))
		tie_a_cord(&stakes[8], -6);
	tie_a_cord(&stakes[8], -6);
	open_the_sluice(6, l->litres);
	return l->litres & days;
}

/* a size */
long before_the_storm(struct lake *l, int days)
{
	l->boats = 1;
	if (__builtin_constant_p(l->boats))
		tie_a_cord(&stakes[10], sizeof(struct flood));
	tie_a_cord(&stakes[10], sizeof(struct flood));
	open_the_sluice(7, l->litres);
	return days - l->litres;
}

/* nothing is asked: one cord */
long on_an_ordinary_day(struct lake *l, int days)
{
	l->ducks = 6;
	CORD(&stakes[11], 150L);
	open_the_sluice(8, l->litres);
	return l->litres + 2 * days;
}
