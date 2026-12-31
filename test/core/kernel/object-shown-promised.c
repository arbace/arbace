/* What the text promises (doc/core/SPEC.md §15.55): a beekeeper says by GNU's `assume` that no hive has fewer than two frames. gcc 15.2 takes that for true and keeps the call in `smoke` (-O1, -O2, -Os). Such a statement is read as words alone, so after it nothing is free. `fallthrough`, in `feed`, is such a word too and says nothing of any number: the call goes. The mutant passes every such word over. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: smoke: an assertion c2r cannot decide */
/* c2r-printed: feed */
/* c2r-gcc-refuses: call to 'empty_hive' declared with attribute error */
/* c2r-mutant: witness-told */
#define ALWAYS static inline __attribute__((__always_inline__))
void empty_hive(void) __attribute__((__error__("the frames are known")));
int hum(int);
int smoke(int frames)
{
	__attribute__((__assume__(frames > 1)));
	if (__builtin_constant_p(frames > 0)) empty_hive();
	return hum(frames);
}
int feed(int month, int frames)
{
	switch (month) {
	case 11:
		hum(1);
		__attribute__((__fallthrough__));
	default:
		if (__builtin_constant_p(frames > 0)) empty_hive();
	}
	return hum(frames);
}
