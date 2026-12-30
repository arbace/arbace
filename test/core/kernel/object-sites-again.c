/* A write that stands after an assertion and comes to it again (doc/core/SPEC.md §15.55): a loop holds both, and the local begins before it.
   In the second turn 12 is too large: gcc, unrolling the loop, knows it and keeps the call of the function of GNU's attribute `warning`, which
   counts; c2r refuses the function by name. The mutant goes by the text's order alone, leaves the call out and counts none.
   (object-sites-again-label.c: a jump back.) Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-mutant: sites-again */
/* c2r-flags: -O2 */
typedef unsigned long size;
int large;
void too_large(void) __attribute__((__noinline__, __warning__("larger than its place")));
void too_large(void) { large++; }
static inline __attribute__((__always_inline__)) size fits(size n, const size place)
{
	if (__builtin_constant_p(n - place) && n > place)
		too_large();
	return n;
}
size turned(void)
{
	size n = 4, s = 0;
	for (int i = 0; i < 2; i++) {
		s += fits(n, 8);
		n = 12;
	}
	return s;
}
