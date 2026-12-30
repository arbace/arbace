/* An argument c2r cannot say gcc knows or not (doc/core/SPEC.md §15.55): a local written after its initializer, whose value gcc
   follows into the inlined assertion: 12, and it refuses the unit. c2r refuses the assertion's function by name, as in a function's own
   body (§15.22, F10). Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-no-undef: too_large */
/* c2r-mutant: sites-drop */
/* c2r-gcc-refuses: declared with attribute error: larger than its place */
typedef unsigned long size;
void too_large(void) __attribute__((__error__("larger than its place")));
static inline __attribute__((__always_inline__)) size fits(size n, const size place)
{
	if (n > place && __builtin_constant_p(n))
		too_large();
	return n;
}
size stepped(void) { size n = 4; n += 8; return fits(n, 8); }
