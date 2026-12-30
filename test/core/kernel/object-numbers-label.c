/* A label that a jump above it alone comes to (doc/core/SPEC.md §15.55): what the condition at the jump says holds there, the parcel is wider than the door, so __builtin_constant_p of that comparison is 1 for
   gcc 15.2, which keeps the call (-O1, -O2, -Os). The mutant takes the label for one that the statement above it alone comes to, and leaves the call out without a word. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-refused: carried: an assertion c2r cannot decide */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-runs-label */
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
long carried(long parcel, long door)
{
	if (parcel > door) goto stuck;
	return ask(1);
stuck:
	if (__builtin_constant_p(parcel > door) && parcel > door) past();
	return parcel - door;
}
