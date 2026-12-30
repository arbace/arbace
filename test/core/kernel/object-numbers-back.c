/* A label that a jump below it alone comes to (doc/core/SPEC.md §15.55): the statement above it jumps away, and what the condition at the jump back says holds there, the ladder is longer than the wall is high, so
   __builtin_constant_p of that comparison is 1 for gcc 15.2, which keeps the call (-O1, -O2, -Os). The mutant reads the text once, finds nothing that comes to the label, and leaves the call out without a word.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-refused: leaned: an assertion c2r cannot decide */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-runs-once */
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
long leaned(long ladder, long wall)
{
	goto measure;
shorten:
	if (__builtin_constant_p(ladder > wall) && ladder > wall) past();
	return ladder - wall;
measure:
	if (ladder > wall) goto shorten;
	return ask(1);
}
