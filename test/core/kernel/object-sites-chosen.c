/* An arm that ends the build where its number is no constant (doc/core/SPEC.md §15.55): gcc knows it at each call, takes the other arm and
   drops the call of too_late. The text's answer is 0, so the arm of the call is the one it would take, and without the call it would give 0
   for 5. c2r refuses the function by name. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide: the call of too_late */
/* c2r-no-undef: too_late */
/* c2r-mutant: sites-drop */
typedef unsigned long size;
void too_late(void) __attribute__((__error__("no constant")));
static inline __attribute__((__always_inline__)) size only(const size n)
{
	size r;
	if (__builtin_constant_p(n))
		r = n + 1;
	else {
		r = 0;
		too_late();
	}
	return r;
}
size chosen(void) { return only(4) * 10; }
