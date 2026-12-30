/* A member read through its own address, that pointer cast (doc/core/SPEC.md §15.55): gcc 15.2 knows the 7 stored there by the member's name, and keeps the call (-O1, -O2, -Os). The mutant takes the place through
   the cast for another one, holds what is loaded for the running program's and leaves the call out without a word. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow -fno-strict-aliasing */
/* c2r-refused: relabelled: an assertion c2r cannot decide */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-runs-under */
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
struct crate { long eggs; int layers; };
static void pack(struct crate *c) { c->eggs = 84; c->layers = 7; }
int relabelled(struct crate *c)
{
	pack(c);
	if (__builtin_constant_p(*(unsigned *)&c->layers) && *(unsigned *)&c->layers < 8) past();
	return ask((int)c->eggs);
}
