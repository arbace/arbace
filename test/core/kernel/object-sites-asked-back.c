/* A question asked the other way round (doc/core/SPEC.md §15.55): an assertion that wants its number known, and is met by one that no program's builder can know. `tide` reads a gauge that the sea moves, a volatile place; `berth` reads the file's own number of the pier that `moor` writes. gcc 15.2 has neither number and
   keeps both calls (-O1, -O2, -Os). c2r says so of each: the assertion fails. Of the file's own number that is all its rule still says without gcc's object, since a 0 has to be shown: `known && ..` of it is left to C (object-sites-static.c). Each mutant drops one of the rules, and c2r can't decide.
   A harbour's tide and its piers. Arbace's own, EPL-1.0. */
/* c2r-refused: tide: an assertion that fails */
/* c2r-refused: berth: an assertion that fails */
/* c2r-printed: moor lent */
/* c2r-gcc-refuses: call to 'unsaid' declared with attribute error: a number that nobody wrote down */
/* c2r-mutant: sites-volatile */
/* c2r-mutant: sites-static */
/* c2r-mutant-refused: an assertion c2r cannot decide */
void unsaid(void) __attribute__((__error__("a number that nobody wrote down")));
struct gauge { int mark; volatile int now; };
static int pier;
void moor(int at) { pier = at; }
int *lent(void) { return &pier; }
int tide(const struct gauge *g)
{
	int now = g->now;
	if (!__builtin_constant_p(now)) unsaid();
	return now - g->mark;
}
int berth(int boats)
{
	if (!__builtin_constant_p(pier + 1)) unsaid();
	return pier + boats;
}
