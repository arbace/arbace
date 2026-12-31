/* A number that stands still (doc/core/SPEC.md §15.55): a lighthouse and the way to it are two constant objects of the unit, each with its first value, and nobody writes them. gcc 15.2 follows the one to the other, knows how many lamps there are and keeps the call in `count` (-O1, -O2, -Os). c2r doesn't read that number; but an object that the unit itself has, or one that a pointer of the unit's leads to, holds no free number, so the function is left to C. `harbour` reads the same member through a pointer that another unit hands over: that is free, and the call goes. The mutant takes a number loaded from anywhere for free. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: count: an assertion c2r cannot decide */
/* c2r-printed: harbour */
/* c2r-gcc-refuses: call to 'lit' declared with attribute error */
/* c2r-mutant: witness-outside */
#define ALWAYS static inline __attribute__((__always_inline__))
void lit(void) __attribute__((__error__("the lamps are counted")));
int shine(int);
struct tower { int steps, lamps; };
static const struct tower rock = { 90, 4 };
static const struct tower *const nearest = &rock;
int count(void)
{
	if (__builtin_constant_p(nearest->lamps)) lit();
	return shine(nearest->lamps);
}
int harbour(const struct tower *t)
{
	if (__builtin_constant_p(t->lamps)) lit();
	return shine(t->lamps);
}
