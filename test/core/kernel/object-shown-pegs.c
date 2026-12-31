/* A store in another row through the same pointer (doc/core/SPEC.md §15.55): a porter counts the hats on the first peg and hangs a coat on any. Under -fno-strict-aliasing gcc 15.2 reads the hats again behind the coat, for `wall[i]` may lie across the first peg, and keeps the call in `hang`, whose peg is told, the second (-O1, -O2, -Os): the test of the hats settles nothing for what stands behind it. `look` counts nothing before: the call goes. The mutant takes any store through one pointer for one at its own place. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow -fno-strict-aliasing */
/* c2r-refused: hang: an assertion c2r cannot decide */
/* c2r-printed: look */
/* c2r-gcc-refuses: call to 'full' declared with attribute error */
/* c2r-mutant: sites-runs-row */
#define KNOWN(x) __builtin_constant_p(x)
struct peg { long coats, hats; };
void full(void) __attribute__((__error__("the peg is told")));
int ask(long);
int hang(struct peg *wall, long i)
{
	if (wall->hats != 3) return 0;
	wall[i].coats = 8;
	if (wall->hats == 3) return ask(1);
	if (i == 2 && KNOWN(i)) full();
	return ask(2);
}
int look(struct peg *wall)
{
	if (KNOWN(wall->hats)) full();
	return ask(wall->hats);
}
