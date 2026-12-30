/* A condition kept in a flag and asked further down (doc/core/SPEC.md §15.55): where the flag is set the basket holds 9 at most, less than the 12 that go in, so __builtin_constant_p of the comparison is 1 for
   gcc 15.2, which keeps the call (-O1, -O2, -Os). The mutant does not look at what the flag was made from and leaves the call out without a word. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-refused: packed: an assertion c2r cannot decide */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-runs-flag */
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
int packed(unsigned basket)
{
	int little = basket < 10, answer = ask(3);
	if (little) {
		if (__builtin_constant_p(12 > basket) && 12 > basket) past();
		return answer;
	}
	return answer + 1;
}
