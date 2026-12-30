/* A unit that gcc has compiled holds no live call of a function of GNU's attribute `error`, or gcc had refused it (doc/core/SPEC.md §15.55). a64-accepted.o is gcc 15.2's object of this very text with these options, its sums
   beside it (bin/lib/kernel-gcc-objects); with it c2r leaves out the calls that it cannot decide (`counted`, `spare`, `below`'s in `filled` and `stored`) and says each in a table, of `spare` also that gcc's object holds no such function; the one that its own reading leaves out too (`asked`) is counted alone. Not in `quick` and
   in `slow`: gcc knows the number there and never comes to the call, the Rust's own __builtin_constant_p is 0 and comes to it, so with the call left out `quick` would give 0 for 8, and `slow` whatever it gives, without a word. `odd` is of
   the attribute `warning`: gcc makes such a call and takes the unit, so the table has no line of it. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-accepted.o */
/* c2r-accepted: counted past open - - */
/* c2r-accepted: below past left filled stored - */
/* c2r-accepted: spare past open - spare */
/* c2r-agreed: 1 */
/* c2r-refuses: quick an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines twice */
/* c2r-refuses: slow an assertion c2r cannot decide: the call of past, which the Rust comes to by its own answer of __builtin_constant_p */
/* c2r-printed: asked below by_size counted filled never sized spare stored twice warned */
/* c2r-mutant: accepted-text */
/* c2r-mutant: accepted-way */
#define ALWAYS static inline __attribute__((__always_inline__))
void past(void) __attribute__((__error__("past the end")));
void odd(void) __attribute__((__warning__("odd")));
int ask(int);
int counted(int n) { int k = 0; while (ask(k) < n) k++; if (__builtin_constant_p(k) && k > 0) past(); return k; }
ALWAYS int below(int n) { if (__builtin_constant_p(n) && n > 4) past(); return n; }
int filled(int n) { int m = ask(1) ? 9 : n; return below(m); }
int stored(int n) { int i = 5; while (ask(i) > n) { i--; ask(below(i - 1)); } return i; }
static __attribute__((__noinline__)) int spare(void) { int k = 0; while (ask(k)) k++; if (__builtin_constant_p(k) && k > 0) past(); return k; }
int never(void) { int k = ask(6); if (k - k) return spare(); return k; }
ALWAYS int twice(int n) { if (__builtin_constant_p(n)) return n * 2; past(); return 0; }
int quick(int n) { return twice(n - n + 4); }
static int slow(int n) { if (!__builtin_constant_p(n) && n > 3) past(); return n; }
ALWAYS int by_size(int n) { if (__builtin_constant_p(n)) return n + 1; return slow(n); }
int sized(void) { int k = 0; for (int i = 0; i < 6; i++) k++; return by_size(k); }
int asked(void) { int n = ask(7); if (__builtin_constant_p(n) && n > 4) past(); return n; }
int warned(int n) { int k = 0; while (ask(k) < n) k++; if (__builtin_constant_p(k) && k > 0) odd(); return k; }
