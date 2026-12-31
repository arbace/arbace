/* As object-sites-each.c, where only one caller makes the call for certain (doc/core/SPEC.md §15.55): a miller asks for a sack's weight only where nobody knows it. `full` hands a hundred over; `half` hands on what it is given, behind a condition that says it is fifty; `third` goes through a function between, that adds one
   to two. gcc 15.2 knows the number in all three and refuses the unit by three errors; at `any` it knows none. c2r leaves the three to C, `full` and `third` as they fail or may, `half` because its condition may say the number. The mutant leaves the first to C and prints the others with the call gone.
   `any` is left to C too: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not for a number that `heavier` was handed just before. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-refused: full: an assertion that fails where gcc inlines weigh: the call of known_weight */
/* c2r-refused: half: an assertion c2r cannot decide: the call of known_weight */
/* c2r-refused: third: an assertion */
/* c2r-refused: any: an assertion c2r cannot decide */
/* c2r-printed: heavier */
/* c2r-gcc-refuses: declared with attribute error: */
/* c2r-mutant: sites-made-first */
/* c2r-mutant-refused: an assertion that fails where gcc inlines weigh */
void known_weight(void) __attribute__((__error__("nobody weighs a sack twice")));
long scales(long sack);
static inline __attribute__((__always_inline__)) long weigh(long sack)
{
	if (__builtin_constant_p(sack)) known_weight();
	return scales(sack);
}
static inline __attribute__((__always_inline__)) long heavier(long sack) { return weigh(sack + 1); }
long full(void) { return weigh(100); }
long half(long sack) { return sack == 50 ? weigh(sack) : 0; }
long third(void) { return heavier(2); }
long any(long sack) { return heavier(sack) - weigh(sack); }
