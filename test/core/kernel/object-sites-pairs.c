/* Two arguments that are two numbers in one call and one number in the next (doc/core/SPEC.md §15.55): neither n nor m is known, so each argument alone is the same in both
   calls, and still gcc knows `a - b` of the second (15.2, -O1 and -O2) and makes the assertion's call; c2r took the two calls for one and dropped it without a
   word, asked in the function (`far`) and of what another gives (`gap`). Refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: u1: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines far */
/* c2r-refused: u2: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines none */
/* c2r-printed: far gap none same u3 */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-told */
#define ALWAYS static inline __attribute__((__always_inline__))
int ask(void);
void past(void) __attribute__((__error__("past the end")));
ALWAYS int far(int a, int b) { if (__builtin_constant_p(a - b) && a - b == 0) past(); return a; }
ALWAYS int gap(int a, int b) { return a - b; }
ALWAYS int none(int k) { if (__builtin_constant_p(k) && k == 0) past(); return k; }
ALWAYS int same(int a, int b) { if (__builtin_constant_p(a - b) && a - b != 0) past(); return a + b; }
int u1(void) { int n = ask(), m = ask(); return far(n, m) + far(n, n); }
int u2(void) { int n = ask(), m = ask(); return none(gap(n, m)) + none(gap(n, n)); }
int u3(void) { int n = ask(), m = ask(); return same(n, n) + same(n, m); }
