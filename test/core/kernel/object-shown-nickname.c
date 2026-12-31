/* A function called by another name (doc/core/SPEC.md §15.55): a cobbler is known in the next street by a second name, which is an `alias` of the first, and `sunday` calls them by it, for a pair of boots. gcc 15.2 follows the name, inlines the call, knows the two and keeps the call (-O1, -O2, -Os). Every name of a function leads to its callers. `monday` calls by the first name for any number: that one goes. The mutant has nobody call by the second. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: mend: an assertion c2r cannot decide */
/* c2r-printed: monday sunday */
/* c2r-gcc-refuses: call to 'paired' declared with attribute error */
/* c2r-mutant: sites-runs-renamed */
#define ALWAYS static inline __attribute__((__always_inline__))
void paired(void) __attribute__((__error__("the boots are counted")));
int hammer(int);
static int mend(int boots)
{
	if (__builtin_constant_p(boots)) paired();
	return hammer(boots);
}
static int old_leather(int) __attribute__((__alias__("mend")));
int sunday(void) { return old_leather(2); }
int monday(int boots) { return mend(boots); }
