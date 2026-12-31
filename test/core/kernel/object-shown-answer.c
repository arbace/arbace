/* An answer that comes from elsewhere (doc/core/SPEC.md §15.55): an innkeeper has a function that says whether a number is known, `sure`, and a slate to write on what it says. gcc 15.2 follows both, knows the three beds and keeps the call in `book` and in `chalk` (-O1, -O2, -Os). The condition of each asks nothing itself; but a function it calls does, or it reads memory in a function that asks, and what can't be followed is an answer. So these two are assertions, and neither can be said. `sweep` asks nothing, and `air` hands on an answer about a number that comes from outside, which is shown to be a no: both are Rust. The mutant takes the two for plain calls, whose text goes by an answer 0. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: book: an assertion c2r cannot decide */
/* c2r-refused: chalk: an assertion c2r cannot decide */
/* c2r-printed: sure sweep open_up air */
/* c2r-gcc-refuses: call to 'full' declared with attribute error */
/* c2r-mutant: asks-through */
#define ALWAYS static inline __attribute__((__always_inline__))
void full(void) __attribute__((__error__("the beds are counted")));
int candle(int);
struct slate { int said, day; };
ALWAYS int sure(int beds) { return __builtin_constant_p(beds); }
int book(int beds)
{
	if (beds != 3) return 0;
	if (sure(beds)) full();
	return candle(beds);
}
int chalk(struct slate *s, int beds)
{
	if (beds != 3) return 0;
	s->said = __builtin_constant_p(beds);
	if (s->said) full();
	return candle(s->day);
}
int sweep(int beds)
{
	return candle(beds + 1);
}
ALWAYS int open_up(int rooms, int known)
{
	if (known && rooms > 6) full();
	return candle(rooms);
}
int air(int rooms)
{
	return open_up(rooms, __builtin_constant_p(rooms));
}
