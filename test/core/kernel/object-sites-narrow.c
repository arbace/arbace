/* An argument that can be fewer numbers in one call than in the one before (doc/core/SPEC.md §15.55): nobody knows n, so to c2r the two calls were one, and still gcc knows `n < 8`
   of the second (15.2, -O1 and -O2) and makes the assertion's call. Refused by name; the first mutant tells no such calls apart and drops it without a word, the second has no
   number spans. Arbace's own, EPL-1.0. */
/* c2r-refused: two: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines few */
/* c2r-printed: few most bytes */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-told */
/* c2r-mutant: sites-span */
void past(void) __attribute__((__error__("past the end")));
#define ALWAYS static inline __attribute__((__always_inline__))
ALWAYS int few(int n) { if (__builtin_constant_p(n < 8) && n < 8) past(); return n; }
ALWAYS int most(int n) { if (__builtin_constant_p(n < 256) && n >= 256) past(); return n; }
int two(int n) { return few(n + 1) + few((n + 1) & 7); }
int bytes(int n) { return most(n + 2) + most((unsigned char)(n + 2)); }
