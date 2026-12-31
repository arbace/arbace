/* What an assertion's own condition does in an arm that the Rust's text never comes to (doc/core/SPEC.md §15.55): it answers the question before it 0, or gcc and the text both do at once, for the question's operand calls a function. A read through a pointer there, which gcc's program may do or not
   by the question in between, a call that only reads or reckons, and a division are no act of the text's. gcc 15.2 drops each call at -O1, -O2 and -Os. A barn's sacks.
   (Where the number stands behind a pointer, a call or a division it is cut to five bits, so that no answer makes the call: the other way round c2r could not show it open, and would leave the function to C.) Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-mutant: text-never */
/* c2r-mutant: text-none */
#define KNOWN(x) __builtin_constant_p(x)
#define ALWAYS static inline __attribute__((__always_inline__))
void past(void) __attribute__((__error__("more than the barn holds")));
struct bin { long year; unsigned sacks; };
extern int tally;
ALWAYS __attribute__((__const__)) int half(unsigned n) { return n / 2 + 1; }
ALWAYS int twice(unsigned n) { return n + n; }
int weigh(const struct bin *) __attribute__((__pure__));
ALWAYS int counted(unsigned n) { tally++; return n + n; }
#define SHARE(n, by) ((KNOWN(n) ? 7 : by(n)) + 1)
/* the outer question is 0 in the text, 1 in gcc's program where the bin is one that it knows */
ALWAYS int shared(const struct bin *b) { if (KNOWN(SHARE(b->sacks & 31, half)) && SHARE(b->sacks & 31, half) > 40) past(); return SHARE(b->sacks & 31, half); }
int by_const(const struct bin *b) { return shared(b); }
int no_call(const struct bin *b) { if (KNOWN(KNOWN(b->sacks) ? 1 : b->sacks + 2) && (KNOWN(b->sacks) ? 1 : b->sacks + 2) > 40) past(); return b->sacks; }
int weighed(const struct bin *b, unsigned n) { if (KNOWN(KNOWN(n) ? 1 : weigh(b) & 31) && (KNOWN(n) ? 1 : weigh(b) & 31) > 40) past(); return n; }
/* two questions before the read: the text's first is 0, whatever the second's */
int first_off(const struct bin *b) { int n = 3, m = 4; if (KNOWN(n) && !KNOWN(m) && b->sacks > 5) past(); return n; }
int divided(unsigned n, unsigned m) { if (KNOWN(KNOWN(n) ? 1 : (n & 31) / m) && (KNOWN(n) ? 1 : (n & 31) / m) > 40) past(); return n; }
/* 0 at once: the operand calls what is no `const` function */
int by_call(const struct bin *b) { if (KNOWN(SHARE(b->sacks, twice)) && SHARE(b->sacks, twice) > 40) past(); return SHARE(b->sacks, twice); }
int by_store(unsigned n) { if (KNOWN(SHARE(n, counted)) && SHARE(n, counted) > 40) past(); return n; }
