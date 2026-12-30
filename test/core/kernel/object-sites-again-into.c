/* A write that stands after an assertion's loop and comes to it by a jump into that loop, past the assertion (doc/core/SPEC.md §15.55): the label stands
   after the assertion too, and the next turn finds the 12. gcc knows it and keeps the call, which counts; c2r refuses the function by name. The mutant
   goes by the text's order alone, leaves the call out and counts none. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion */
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
size entered(size s)
{
	size n = 4;
	for (;;) {
		if (n > 8)
			return fits(n, 8) + s;
		if (s & 1)
			break;
inside:
		s++;
	}
	n = 12;
	goto inside;
}
