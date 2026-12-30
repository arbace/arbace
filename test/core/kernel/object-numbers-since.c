/* A member that the caller asked about, asked about again in the function called (doc/core/SPEC.md §15.55): nothing is written between the two, so __builtin_constant_p of the comparison is 1 for gcc 15.2, which
   keeps the call (-O1, -O2, -Os). The mutant takes the member for another number in the function called and leaves the call out without a word. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-refused: crack: an assertion c2r cannot decide */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-runs-since */
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
struct bag { int nuts; long figs; };
static int crack(struct bag *b)
{
	if (__builtin_constant_p(b->nuts > 3) && b->nuts > 3) past();
	return ask((int)b->figs);
}
int open_bag(struct bag *b)
{
	ask(1);
	if (b->nuts > 3) return crack(b);
	return 0;
}
