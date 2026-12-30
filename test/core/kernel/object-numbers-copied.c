/* A number whose bytes another function of the unit has just written, set all alike or copied from an object that the text gives (doc/core/SPEC.md §15.55): gcc 15.2 reads that function's body in this one's place, knows
   that a byte of 1 four times is more than 1000 and that the copy is 7, and keeps both calls (-O1, -O2, -Os). The mutant takes the byte for the whole number, and what is copied for the running
   program's, and leaves the calls out without a word. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-refused: striped: an assertion c2r cannot decide */
/* c2r-refused: copied: an assertion c2r cannot decide */
/* c2r-printed: stripe copy */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-runs-copied */
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
struct jar { int beans, lids; };
static const int seven = 7;
static void stripe(struct jar *j) { __builtin_memset(j, 1, sizeof *j); }
static void copy(struct jar *j) { __builtin_memcpy(&j->beans, &seven, sizeof seven); }
int striped(struct jar *j)
{
	stripe(j);
	if (__builtin_constant_p(j->lids) && j->lids > 1000) past();
	return ask(j->beans);
}
int copied(struct jar *j)
{
	copy(j);
	if (__builtin_constant_p(j->beans) && j->beans < 8) past();
	return ask(j->lids);
}
