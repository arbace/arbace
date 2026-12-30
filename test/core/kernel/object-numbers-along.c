/* What the condition above a call says goes into the function called (doc/core/SPEC.md §15.55): the jug is above the cup at the one call there is, so __builtin_constant_p of that comparison is 1 for gcc 15.2,
   which keeps the call (-O1, -O2, -Os). The mutant hands over the numbers without the condition and leaves the call out without a word. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-refused: spill: an assertion c2r cannot decide */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-runs-handed */
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
static int spill(long jug, long cup)
{
	if (__builtin_constant_p(jug > cup) && jug > cup) past();
	return ask((int)(jug - cup));
}
int pour(long jug, long cup)
{
	if (jug > cup) return spill(jug, cup);
	return 0;
}
