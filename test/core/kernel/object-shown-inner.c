/* A function within a function (doc/core/SPEC.md §15.55): the leader of a choir has a cue of their own that reads how many voices stand there, and gives it only where they are four. gcc 15.2 inlines it there, knows the four and keeps the call (-O1, -O2, -Os). The inner body stands before the condition in the text, so nothing is free in a function that holds another. `solo` holds none: the call goes. The mutant reads the inner body where it stands. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: sing: an assertion c2r cannot decide */
/* c2r-printed: solo */
/* c2r-gcc-refuses: call to 'in_tune' declared with attribute error */
/* c2r-mutant: witness-nested */
#define ALWAYS static inline __attribute__((__always_inline__))
void in_tune(void) __attribute__((__error__("the voices are counted")));
int breathe(int);
int sing(int voices)
{
	int cue(void)
	{
		if (__builtin_constant_p(voices)) in_tune();
		return breathe(voices);
	}
	if (voices != 4) return 0;
	return cue();
}
int solo(int voices)
{
	if (__builtin_constant_p(voices)) in_tune();
	return breathe(voices);
}
