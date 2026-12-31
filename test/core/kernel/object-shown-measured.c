/* A size that runs (doc/core/SPEC.md §15.55): a surveyor lays out a rope of so many knots, and the `sizeof` of it gives up where there are more than four, by a `return` in the size itself. Behind it gcc 15.2 knows that there are fewer than five and keeps the call in `rope` (-O1, -O2, -Os). `chain` measures as many knots and gives up nowhere: the call goes. The mutant passes over what stands in a `sizeof`. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: rope: an assertion c2r cannot decide */
/* c2r-printed: chain */
/* c2r-gcc-refuses: call to 'knotted' declared with attribute error */
/* c2r-mutant: sites-range-measured */
#define ALWAYS static inline __attribute__((__always_inline__))
void knotted(void) __attribute__((__error__("the knots are counted")));
int walk(unsigned long);
int rope(unsigned knots)
{
	unsigned long far = sizeof(char[({ if (knots > 4) return 0; knots + 1; })]);
	if (__builtin_constant_p(knots < 5)) knotted();
	return walk(far);
}
int chain(unsigned knots)
{
	unsigned long far = sizeof(char[({ unsigned one = knots + 1; one; })]);
	if (__builtin_constant_p(knots < 5)) knotted();
	return walk(far);
}
