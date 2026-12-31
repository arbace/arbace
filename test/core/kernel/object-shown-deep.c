/* A chain of calls longer than c2r reads (doc/core/SPEC.md §15.55): a letter goes from the cook to the clerk through nine hands, and `send` has said before that it weighs more than twenty grams. gcc 15.2 inlines all nine, knows it still and keeps the call (-O1, -O2, -Os). c2r reads a chain six calls out. That it saw nothing there is no answer: only where every call was seen does it say that none makes the assertion's, else the function goes to C, and its line says how far was read. `weigh` hands any letter to the clerk itself, but it calls the one that is left to C, and so do all nine. The mutant takes what was not seen for nothing. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: clerk: an assertion c2r cannot decide: its condition depends on __builtin_constant_p's answer, not every call seen: 6 calls deep, not read further */
/* c2r-gcc-refuses: call to 'opened' declared with attribute error */
/* c2r-mutant: sites-runs-lost */
#define ALWAYS static inline __attribute__((__always_inline__))
void opened(void) __attribute__((__error__("the letter weighs nothing")));
int stamp(int);
ALWAYS int clerk(long grams)
{
	if (__builtin_constant_p(grams > 20)) opened();
	return stamp(1);
}
ALWAYS int porter(long grams) { return clerk(grams) + stamp(2); }
ALWAYS int sorter(long grams) { return porter(grams) + stamp(3); }
ALWAYS int carter(long grams) { return sorter(grams) + stamp(4); }
ALWAYS int guard(long grams) { return carter(grams) + stamp(5); }
ALWAYS int boatman(long grams) { return guard(grams) + stamp(6); }
ALWAYS int postman(long grams) { return boatman(grams) + stamp(7); }
ALWAYS int maid(long grams) { return postman(grams) + stamp(8); }
ALWAYS int cook(long grams) { return maid(grams) + stamp(9); }
int send(long grams)
{
	if (grams < 21) return 0;
	return cook(grams);
}
int weigh(long grams) { return clerk(grams); }
