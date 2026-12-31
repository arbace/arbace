/* What a call gives (doc/core/SPEC.md §15.55): a bell-ringer is told the hour by a function that the unit only declares, and by one that says of itself it hangs on its arguments alone. The first may give anything each time: the call in `dawn` goes. The second gives the same twice, so gcc 15.2 knows that they are equal and keeps the call in `dusk` (-O1, -O2, -Os). The mutant takes what any function gives for a number of its own. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: dusk: an assertion c2r cannot decide */
/* c2r-printed: dawn */
/* c2r-gcc-refuses: call to 'struck' declared with attribute error */
/* c2r-mutant: witness-known */
#define ALWAYS static inline __attribute__((__always_inline__))
void struck(void) __attribute__((__error__("both strike the same")));
int hour_now(int);
int hour_by_rule(int) __attribute__((__const__));
int strike(int, int);
int dusk(int day)
{
	int first = hour_by_rule(day), second = hour_by_rule(day);
	if (__builtin_constant_p(first == second)) struck();
	return strike(first, second);
}
int dawn(int day)
{
	int first = hour_now(day), second = hour_now(day);
	if (__builtin_constant_p(first == second)) struck();
	return strike(first, second);
}
