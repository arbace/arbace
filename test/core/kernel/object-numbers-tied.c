/* What a condition above says of two numbers through a third (doc/core/SPEC.md §15.55): the least wanted is above the shelf, the shelf no lower than the room, so the least is above the room, whatever the three
   are, and __builtin_constant_p of that comparison is 1 for gcc 15.2, which keeps the call (-O1, -O2, -Os). The mutant takes no condition for an answer and leaves the call out without a word.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-refused: wanted: an assertion c2r cannot decide */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-runs-above */
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
long wanted(long least, long shelf, long room)
{
	if (shelf < room || least <= shelf) return ask(1);
	if (__builtin_constant_p(least > room) && least > room) past();
	return room - least;
}
