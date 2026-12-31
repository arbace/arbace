/* Two looks at one place (doc/core/SPEC.md §15.55): a gardener reads the rain gauge by its name, and once more as the first number of whatever he was handed. Each look alone may show anything, but both are at one place with nothing done between, so gcc 15.2 knows that they differ in no bit and keeps the call in `morning` (-O1, -O2, -Os). A number loaded shows a question open only where no second load, which may be of the same place, has a part in it. `evening` compares the gauge with a number handed over: the call goes. The mutant takes the two for two. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: morning: an assertion c2r cannot decide */
/* c2r-printed: evening */
/* c2r-gcc-refuses: call to 'dry' declared with attribute error */
/* c2r-mutant: witness-loads */
#define ALWAYS static inline __attribute__((__always_inline__))
void dry(void) __attribute__((__error__("the gauge says the same")));
int pour(int);
struct gauge { int rain, mark; };
ALWAYS int look(const struct gauge *g, const int *first)
{
	int named = g->rain, bare = *first;
	if (__builtin_constant_p((named ^ bare) > 6)) dry();
	return pour(named);
}
int morning(const struct gauge *g) { return look(g, (const int *)g); }
int evening(const struct gauge *g, int marks)
{
	if (__builtin_constant_p((g->rain ^ marks) > 6)) dry();
	return pour(marks);
}
