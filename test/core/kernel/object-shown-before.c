/* What an earlier condition leaves (doc/core/SPEC.md §15.55): a porter lets no crate through that is too heavy with its lid, nor one of the weight that is never sent. After that gcc 15.2 knows how each of the two comparisons comes out, and keeps the call in `lift` and in `weigh` (-O1, -O2, -Os). Two numbers show that a question is open only if both pass all that was asked before. `push` asks for another bound than the one it was let by, and the call goes. The first mutant forgets the way; the second asks for no such numbers at all, and takes for open what no constant was found for. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: lift: an assertion c2r cannot decide */
/* c2r-refused: weigh: an assertion c2r cannot decide */
/* c2r-printed: push */
/* c2r-gcc-refuses: call to 'heavy' declared with attribute error */
/* c2r-mutant: witness-way */
/* c2r-mutant: sites-runs-shown */
#define ALWAYS static inline __attribute__((__always_inline__))
void heavy(void) __attribute__((__error__("the scale is settled")));
int carry(unsigned);
int lift(unsigned crate)
{
	if (crate + 3 > 70) return 0;
	if (__builtin_constant_p(crate + 3 > 70)) heavy();
	return carry(crate);
}
int weigh(int crate)
{
	if (crate == 13) return 0;
	if (__builtin_constant_p(crate != 13)) heavy();
	return carry(crate);
}
int push(unsigned crate)
{
	if (crate > 70) return 0;
	if (__builtin_constant_p(crate > 30)) heavy();
	return carry(crate);
}
