/* A number that every caller of the unit makes even (doc/core/SPEC.md §15.55): a baker counts loaves by the pair, and `shelve`, of the unit alone, asks whether gcc knows that none is left over. Read alone it is handed any number; but its callers hand over twice something, so gcc 15.2 knows and keeps the call (-O1, -O2, -Os). c2r says that a compiler cannot know a number only of one that another unit may hand over or that a call shows free, by its term: here each call is asked, and says `can't know`. `sell` is called from other units: any number, the call goes. The first mutant takes a parameter for free wherever it stands; the second takes it that a question answered yes cannot be, where no constant was found. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: noon: an assertion c2r cannot decide */
/* c2r-printed: sell shelve */
/* c2r-gcc-refuses: call to 'odd_loaf' declared with attribute error */
/* c2r-mutant: witness-free */
/* c2r-mutant: sites-runs-unfound */
#define ALWAYS static inline __attribute__((__always_inline__))
void odd_loaf(void) __attribute__((__error__("a loaf is left over")));
int oven(unsigned long);
ALWAYS int shelve(unsigned long loaves)
{
	if (__builtin_constant_p(loaves % 2) && loaves % 2 == 0) odd_loaf();
	return oven(loaves);
}
int noon(unsigned long trays) { return shelve(trays * 2); }
int sell(unsigned long loaves) { return shelve(loaves); }
