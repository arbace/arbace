/* A number that a function of the unit has just put where it is loaded from (doc/core/SPEC.md §15.55): gcc 15.2 reads that function's body in this one's place, knows the 7 there, and keeps the call (-O1, -O2,
   -Os). The mutant takes what is loaded for the running program's and leaves the call out without a word. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-refused: posted: an assertion c2r cannot decide */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-runs-stored */
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
struct box { int slots, letters; };
static void empty(struct box *b) { b->letters = 0; b->slots = 7; }
int posted(struct box *b)
{
	empty(b);
	if (__builtin_constant_p(b->slots) && b->slots < 8) past();
	return ask(b->letters);
}
