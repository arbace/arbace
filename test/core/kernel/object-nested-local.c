/* GNU's nested functions: of no external linkage, as gcc's, so two units may each have an `add` (doc/core/SPEC.md §15.67). Arbace's own, EPL-1.0. */
/* c2r-mutant: nested-global */
/* c2r-text: extern "C" fn twice */
int sum(int x)
{
	int add(int y) { return x + y; }
	return add(2) * add(3);
}
static int apply(int (*f)(int), int x) { return f(x) + 1; }
int taken(int x)
{
	int twice(int y) { return 2 * y; }
	return apply(twice, x);
}
