/* object-sites-text's fault with the question in the function that calls: gcc 15.2 inlines `slow` into `by_way`, where it knows the number and never comes to the call, while the Rust, whose own __builtin_constant_p of
   the local is 0 there, does (doc/core/SPEC.md §15.55). `slow` is left to C by name. Under text-ways only the text of `slow` itself is asked, and the unit is printed whole. The number is handed to `slow` as a constant, so the text answers 1 there and would miss `past`: but by 0 and then 1 for one number, and it would give 12 where gcc's
   gives 11. Under text-away-zero nobody asks what 0 there would do, and the unit is printed so. Arbace's own, EPL-1.0. */
/* c2r-refused: slow: an assertion c2r cannot decide: the call of past, which the Rust comes to by its own answer of __builtin_constant_p in by_way */
/* c2r-mutant: text-ways */
/* c2r-mutant: text-away-zero */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
ALWAYS int slow(long n) { if (!KNOWN(n)) past(); return 12; }
int by_way(void) { long k = 3; if (KNOWN(k)) return 11; return slow(k); }
