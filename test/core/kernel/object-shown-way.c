/* An open condition that chooses the way (doc/core/SPEC.md §15.55): a rower takes the long way round where the lock is shut, and turns back where that is under six miles. Whether it is shut nobody says. The two ways meet, he sets off, and where the lock is shut asks whether the long way is over five miles. gcc 15.2 follows the shut lock from the first question to the second, knows the answer and keeps the call in `spring` (-O1, -O2, -Os). c2r keeps of ways that have met only what both had asked, so a number that one of them asked something of is no free number after it, and the function goes to C. `ice` asks for a number that neither way asked for: the call goes. The mutant takes the first for free too. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: spring: an assertion c2r cannot decide */
/* c2r-printed: ice */
/* c2r-gcc-refuses: call to 'far' declared with attribute error */
/* c2r-mutant: witness-dark */
#define ALWAYS static inline __attribute__((__always_inline__))
void far(void) __attribute__((__error__("it is far either way")));
int row(long, int);
int spring(long round, int shut)
{
	int oars = 2;
	if (shut) {
		if (round < 6) return 0;
		oars = 4;
	}
	if (shut) {
		if (__builtin_constant_p(round > 5)) far();
	}
	return row(round, oars);
}
int ice(long round, long pool, int shut)
{
	int oars = 2;
	if (shut) {
		if (round < 6) return 0;
		oars = 4;
	}
	if (__builtin_constant_p(pool > 5)) far();
	return row(round, oars);
}
