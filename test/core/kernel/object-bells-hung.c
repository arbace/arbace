// Fixture of c2r's objects: a tower's bells. Each ringing keeps a record in a section of its own, by which another part counts them all. A ringing under a
// condition that a constant settles, `n && 0`, is never reached: gcc leaves its record out with it, and so must the Rust. One that a jump enters is reached.
// SPEC: doc/core/SPEC.md §15.20. Arbace's own.
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-mutant: unreached-record */

struct bell { const char *hour; int rung; };

#define RING(HOUR, n) do { \
	static struct bell bell __attribute__((__section__("bells"), __aligned__(8))) = { HOUR, 0 }; \
	bell.rung += n; \
	heard(&bell); \
} while (0)

#define TOWER_HAS_NIGHT_BELL 0

void heard(struct bell *b);
int wind(int n);

/* always there */
void noon(int n)
{
	RING("noon", n);
}

/* reached by a number of the running program's */
void vespers(int n)
{
	int w = wind(n);

	if (w && !TOWER_HAS_NIGHT_BELL)
		RING("vespers", w);
}

/* never reached, and the wind is asked all the same */
static int midnight_rung(int n)
{
	int w = wind(n);

	if (w && TOWER_HAS_NIGHT_BELL)
		RING("midnight", w);
	return w;
}

/* the other arm */
static int matins_rung(int n)
{
	int w = wind(n);

	if (w || !TOWER_HAS_NIGHT_BELL)
		w++;
	else
		RING("matins", w);
	return w;
}

/* what the ringers go by: a table that is kept, so rustc reckons that others may come to all that it names */
static int (*rota[])(int) __attribute__((__used__)) = { midnight_rung, matins_rung };

int midnight(int n)
{
	return rota[0](n);
}

int matins(int n)
{
	return rota[1](n);
}

/* never reached by its condition, but by a jump */
int storm(int n)
{
	int w = wind(n);

	if (w > 8)
		goto blown;
	if (w && TOWER_HAS_NIGHT_BELL) {
blown:
		RING("storm", w);
	}
	return w;
}
