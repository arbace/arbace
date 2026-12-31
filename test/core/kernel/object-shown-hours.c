/* An option that takes another back (doc/core/SPEC.md §15.55): a clockmaker asks whether the next hour comes after this one. `-fno-strict-overflow` lets a signed number wrap, and `-fno-wrapv` behind it takes that back, for integers: the last word counts. So gcc 15.2 knows that it does, and keeps the call in `strike` (-O1, -O2, -Os). An unsigned hour wraps whatever the options say: `chime` has its call gone. The mutant asks only whether the first option is there. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow -fno-wrapv */
/* c2r-refused: strike: an assertion c2r cannot decide */
/* c2r-printed: chime */
/* c2r-gcc-refuses: call to 'late' declared with attribute error */
/* c2r-mutant: flags-first */
#define ALWAYS static inline __attribute__((__always_inline__))
void late(void) __attribute__((__error__("the hour is known")));
int bell(int);
int strike(int hour)
{
	if (__builtin_constant_p(hour + 1 > hour)) late();
	return bell(hour);
}
int chime(unsigned hour)
{
	if (__builtin_constant_p(hour + 1 > hour)) late();
	return bell(hour & 7);
}
