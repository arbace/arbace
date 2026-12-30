/* Item 226's landing (doc/core/SPEC.md §15.20, K3-D27; the companion of object-assert-min.c): SPAN of a 4-byte copy of a local written
   twice is {0, 1} && any, so {0, 1}, and SPAN of the constant 60 is 1: whether the product is 0, and the unit builds, depends on the
   member gcc folds (at -O1 and -O2, with `far` unknown, it is 0 and gcc refuses the unit). Refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion that fails for every answer */
/* c2r-no-undef: too_short */
/* c2r-mutant: assert-undecided */
/* c2r-gcc-refuses: call to 'too_short' declared with attribute error: a span of no length */
void too_short(void) __attribute__((__error__("a span of no length")));
/* 4 bytes: 1 only of a number known and below 100; 8 bytes: 4, and 1 more of one known */
#define SPAN(w) (sizeof(w) < 8 ? __builtin_constant_p(w) && (w) < 100 : 4 + __builtin_constant_p(w))
int either(int from, int to)
{
	int most = from;
	if (to > most) most = to;
	int far = most, page = 60;
	if (SPAN(far) * SPAN(page) == 0) too_short();
	return far % page + far / page;
}
