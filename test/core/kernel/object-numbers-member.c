/* A member whose address a function of the unit is handed (doc/core/SPEC.md §15.55): gcc 15.2 reads that function in this one's place, knows the 7 it has put there, and keeps the call (-O1, -O2, -Os). The mutant
   takes no bare pointer to lead to a member and leaves the call out without a word. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-refused: stocked: an assertion c2r cannot decide */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-runs-member */
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
struct shed { long rakes; int hoses; };
static void fill(int *n) { *n = 7; }
int stocked(struct shed *s)
{
	fill(&s->hoses);
	if (__builtin_constant_p(s->hoses) && s->hoses < 8) past();
	return ask((int)s->rakes);
}
