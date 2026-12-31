/* A static assertion says nothing of a call at run time (doc/core/SPEC.md §15.56). A lighthouse keeper has filled a number of lamps, which gcc's optimizer knows, and gcc 15.2's object has a way to the return of `dusk` that passes no call of `trim`: the proof of the 1. `dusk` calls whom a pointer names, which would be no proof where a type of the
   unit says that such a one never comes back. None says so here: the only function that doesn't, `drown`, is declared in an expression whose size alone is asked, within `_Static_assert`. The mutant takes that for such a type, and the 0 stays. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w */
/* c2r-gcc-object: a64-once-asserted.o */
/* c2r-text: oil.wrapping_sub(50) */
/* c2r-mutant: sites-once-asserted */
#define FILLED(n) __builtin_constant_p(n)
void trim(int);
int watch(int);
int dusk(int oil, void (*signal)(int))
{
	int lamps = 7;
	_Static_assert(sizeof(({ extern void drown(void) __attribute__((__noreturn__)); 'l'; })) == 4, "a letter is a number");
	if (FILLED(lamps) && oil < 4) return oil - 50;
	if (oil > 90) signal(oil);
	trim(lamps);
	return watch(oil + lamps);
}
