/* A static that a function of the unit is handed the address of (doc/core/SPEC.md §15.55): gcc 15.2 reads that function in this one's place, knows the 7 it has put there, and keeps the call (-O1, -O2, -Os). The
   mutant takes a static for one that no pointer leads to, and leaves the call out without a word. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-refused: started: an assertion c2r cannot decide */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-runs-taken */
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
static int lamps;
static void light(int *which) { *which = 7; }
int started(void)
{
	light(&lamps);
	if (__builtin_constant_p(lamps) && lamps < 8) past();
	return ask(lamps);
}
int more(void) { return ++lamps; }
