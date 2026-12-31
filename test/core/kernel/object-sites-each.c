/* Several callers that each make an assertion's call (doc/core/SPEC.md §15.55): a tower's bell is rung by the hour, and a peal of a number known beforehand is to be cast, not rung. `noon` and `dusk` ring twelve and six, so gcc 15.2 inlines `peal` into both, warns twice and keeps both calls; `ring` hands on what it is
   given, and there the call is left out. c2r leaves `noon` and `dusk` to C, each by its own name. The mutant names the first caller found and prints the other, which then rings the bell where gcc's program calls `cast`. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an assertion that fails where gcc inlines peal: the call of cast */
/* c2r-left: dusk noon */
/* c2r-mutant: sites-made-first */
int cast(void) __attribute__((__warning__("a peal known beforehand is cast")));
int strike(int bell, int times);
static inline __attribute__((__always_inline__)) int peal(int bell, int times)
{
	if (__builtin_constant_p(times)) cast();
	else return strike(bell, times);
	return 0;
}
int noon(int bell) { return peal(bell, 12) + bell; }
int dusk(int bell) { return peal(bell + 1, 6) - 2; }
int ring(int bell, int times) { return peal(bell, times); }
