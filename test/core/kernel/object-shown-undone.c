/* A number past the end of its type (doc/core/SPEC.md §15.55): a mill adds a sack to its count and asks whether there are more than before. C says nothing of a signed number that grows past its end, so without -fno-strict-overflow gcc 15.2 has it that there are always more, and keeps the call in `grind` (-O1, -O2, -Os). So a run that shows a question open must do nothing on its way that no right program does. `sweep` counts unsigned, where the count goes round to nothing: the call goes. The mutant lets the signed one go round too. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-refused: grind: an assertion c2r cannot decide */
/* c2r-printed: sweep */
/* c2r-gcc-refuses: call to 'grown' declared with attribute error */
/* c2r-mutant: witness-undone */
#define ALWAYS static inline __attribute__((__always_inline__))
void grown(void) __attribute__((__error__("there are more than before")));
int mill(long);
int grind(int sacks)
{
	if (__builtin_constant_p(sacks + 1 > sacks)) grown();
	return mill(sacks);
}
int sweep(unsigned sacks)
{
	if (__builtin_constant_p(sacks + 1 > sacks)) grown();
	return mill(sacks);
}
