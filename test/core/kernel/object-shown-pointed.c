/* A pointer that a condition names (doc/core/SPEC.md §15.55): the night porter is handed a bell to pull and knows one of them by sight, the unit's own `gong`, which counts its strokes. Behind the comparison gcc 15.2 calls it by its name, with three strokes, and keeps the call in `porter` at -O2. c2r reads any call through a pointer, of as many arguments, as one that may be of `gong`: so it goes to C. `ladle` is no function whose address anyone takes. The mutant reads only those that c2r can say gcc knows. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: gong: an assertion c2r cannot decide */
/* c2r-printed: ladle porter supper */
/* c2r-gcc-refuses: call to 'struck' declared with attribute error */
/* c2r-mutant: sites-pointed-any */
#define ALWAYS static inline __attribute__((__always_inline__))
void struck(void) __attribute__((__error__("the strokes are counted")));
int swing(int);
static int gong(int strokes)
{
	if (__builtin_constant_p(strokes)) struck();
	return swing(strokes);
}
static int ladle(int bowls)
{
	if (__builtin_constant_p(bowls)) struck();
	return swing(-bowls);
}
int porter(int (*bell)(int))
{
	if (bell != gong) return 0;
	return bell(3);
}
int supper(int guests)
{
	return ladle(guests);
}
