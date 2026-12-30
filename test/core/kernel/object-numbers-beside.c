/* One place under the names of two structures (doc/core/SPEC.md §15.55): the function handed a bare pointer writes 7 into one structure's member, and it is read as the other's at the same distance; gcc 15.2 knows
   the 7 with -fno-strict-aliasing and keeps the call (-O1, -O2, -Os). The mutant takes a store by one member's name to say nothing of another's and leaves the call out without a word. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow -fno-strict-aliasing */
/* c2r-refused: counted: an assertion c2r cannot decide */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-runs-beside */
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
struct herd { long owner; int sheep; };
struct flock { long keeper; int geese; };
static void land(void *there) { struct flock *f = there; f->geese = 7; }
int counted(struct herd *h)
{
	land(h);
	if (__builtin_constant_p(h->sheep) && h->sheep < 8) past();
	return ask((int)h->owner);
}
