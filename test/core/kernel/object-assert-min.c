/* Item 226's landing (doc/core/SPEC.md §15.20, K3-D27): an assertion on a copy of a local written besides its initializer. SPAN asks __builtin_constant_p of
   `far`, which no rule decides: the answer is the set {0, 1}, and SPAN of an 8-byte number is 4 or 5. The product is 0 for no
   member, so the assertion holds whatever gcc folds and is folded away. Before, the function was refused by name ("a local
   written besides its initializer"). object-assert-either.c is the same question of 4-byte numbers, whose answer depends on the
   member. Arbace's own, EPL-1.0. */
/* c2r-no-undef: too_short */
/* c2r-no-text: too_short() */
void too_short(void) __attribute__((__error__("a span of no length")));
/* 4 bytes: 1 only of a number known and below 100; 8 bytes: 4, and 1 more of one known */
#define SPAN(w) (sizeof(w) < 8 ? __builtin_constant_p(w) && (w) < 100 : 4 + __builtin_constant_p(w))
long long reach(long long from, long long to)
{
	long long most = from;
	if (to > most) most = to;
	long long far = most, page = 1LL << 32;
	if (SPAN(far) * SPAN(page) == 0) too_short();
	return far % page + far / page;
}
