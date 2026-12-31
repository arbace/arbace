/* A type that says what a function does (doc/core/SPEC.md §15.55): a minter strikes a coin by a rule, a function of a `const` type, GNU's old way to say that it hangs on its arguments alone. gcc 15.2 has the two coins alike and keeps the call in `mint` (-O1, -O2, -Os). What a function gives is free only where nothing at all is said of it. `forge` calls one of a plain type: the call goes. The mutant doesn't look at the type. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: mint: an assertion c2r cannot decide */
/* c2r-printed: forge */
/* c2r-gcc-refuses: call to 'alike' declared with attribute error */
/* c2r-mutant: witness-typed */
#define ALWAYS static inline __attribute__((__always_inline__))
void alike(void) __attribute__((__error__("the coins are alike")));
typedef int rule(int);
extern const rule by_the_book;
extern rule by_hand;
int ring(int, int);
int mint(int weight)
{
	int first = by_the_book(weight), second = by_the_book(weight);
	if (__builtin_constant_p(first == second)) alike();
	return ring(first, second);
}
int forge(int weight)
{
	int first = by_hand(weight), second = by_hand(weight);
	if (__builtin_constant_p(first == second)) alike();
	return ring(first, second);
}
