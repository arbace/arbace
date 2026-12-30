/* An arm that ends the build, under an answer of __builtin_constant_p a local holds (doc/core/SPEC.md §15.55): object-sites-chosen.c's, the
   first condition written `if (known)`. Without the call the text would give 0 for 5; c2r refuses the function by name. The mutant
   looks for the question in the condition alone. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-no-undef: too_late */
/* c2r-mutant: sites-near */
typedef unsigned long size;
void too_late(void) __attribute__((__error__("no constant")));
static inline __attribute__((__always_inline__)) size only(const size n)
{
	const _Bool known = __builtin_constant_p(n);
	size r;
	if (known)
		r = n + 1;
	else {
		r = 0;
		if (!__builtin_constant_p(n))
			too_late();
	}
	return r;
}
size chosen(void) { return only(4) * 10; }
