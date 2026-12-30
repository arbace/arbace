/* As object-sites-unsure.c, of a function of GNU's attribute `warning`, which the unit defines (doc/core/SPEC.md §15.55): gcc says so and
   calls it, where it knows the number; the text's __builtin_constant_p is 0, and the call would be left out without a word. Refused by name.
   Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide: the call of larger under a condition that asks __builtin_constant_p */
/* c2r-mutant: sites-warned */
/* c2r-mutant: sites-drop */
typedef unsigned long size;
size said;
__attribute__((__warning__("larger than its place"), __noinline__)) void larger(size n) { said = n; }
static inline __attribute__((__always_inline__)) size fits(size n, const size place)
{
	if (n > place && __builtin_constant_p(n))
		larger(n);
	return n;
}
size stepped(void) { size n = 4; n += 8; return fits(n, 8) + said; }
