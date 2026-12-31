/* A function whose address is taken (doc/core/SPEC.md §15.55): the toll-keeper of a bridge stands in a list that other units read, and may be called from anywhere, for any cart. But `market` calls them by name, for carts of more than six wheels alone. gcc 15.2 inlines that call at -O2, knows the wheels to be more than five and keeps the call. c2r reads such a function's callers as any other's, and the calls through each pointer that gcc may know. `ferry` says nothing of the wheels before: the call goes. The mutant has nobody call a function whose address is taken. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-refused: toll: an assertion c2r cannot decide */
/* c2r-printed: market ferry */
/* c2r-gcc-refuses: call to 'heavy' declared with attribute error */
/* c2r-mutant: sites-runs-pointed */
#define ALWAYS static inline __attribute__((__always_inline__))
void heavy(void) __attribute__((__error__("the cart is weighed")));
int pay(int);
static int toll(int wheels)
{
	if (__builtin_constant_p(wheels > 5) && wheels > 5) heavy();
	return pay(wheels);
}
int (*keepers[2])(int) = { toll };
int market(int wheels)
{
	if (wheels < 7) return 0;
	return toll(wheels);
}
int ferry(int wheels) { return pay(1) + toll(wheels); }
