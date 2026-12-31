/* What was written down (doc/core/SPEC.md §15.55): a ferryman enters the souls aboard in the log and turns back where the log has more than seven. The number that he was told is asked for after that: gcc 15.2 has it that the log says the same, and keeps the call in `cross` (-O1, -O2, -Os). A condition on what is loaded says something of all that was ever put into memory, as long as it isn't shown to say nothing. `moor` looks into the log and writes nothing: the call goes. The mutant forgets what was written. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: cross: an assertion c2r cannot decide */
/* c2r-printed: moor */
/* c2r-gcc-refuses: call to 'crowded' declared with attribute error */
/* c2r-mutant: witness-gone */
#define ALWAYS static inline __attribute__((__always_inline__))
void crowded(void) __attribute__((__error__("the souls are counted")));
int row(int);
struct log { int souls, crossings; };
int cross(struct log *l, int souls)
{
	l->souls = souls;
	if (l->souls > 7) return 0;
	if (__builtin_constant_p(souls < 8)) crowded();
	return row(l->crossings);
}
int moor(struct log *l, int souls)
{
	if (l->souls > 7) return 0;
	if (__builtin_constant_p(souls < 8)) crowded();
	return row(l->crossings);
}
