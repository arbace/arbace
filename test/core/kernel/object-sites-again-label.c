/* A write that stands after an assertion and comes to it again (doc/core/SPEC.md §15.55) by a jump back to a label before it: 12 is too large,
   gcc knows it and keeps the call, which counts; c2r refuses the function by name. The mutant goes by the text's order alone, leaves the call
   out and counts none. (object-sites-again.c: a loop.) Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-mutant: sites-again */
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
size jumped(size s)
{
	size n = 4;
again:
	if (n > 8)
		return fits(n, 8) + s;
	n = 12;
	goto again;
}
