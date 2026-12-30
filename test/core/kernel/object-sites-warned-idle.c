/* A call of a function of GNU's attribute `warning` that the unit defines with nothing in it (doc/core/SPEC.md §15.55): whether gcc knows the number and makes the call, or the Rust's text, whose __builtin_constant_p is 0, doesn't, no run can tell. So it is a call as any other, and no reason to leave `half`, `cut` and `three` in C.
   `count` does something: gcc makes its call in `nine`, the text wouldn't, and `tally`, which asks, stays in C with it; so does what hands the idle one a number that a call gives, `each`. Before 2026-12-28 all of them stayed; the mutant judges so again. Written from that idea alone. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: the call of count */
/* c2r-left: tally nine each eight */
/* c2r-mutant: warned-idle */
#define KNOWN(x) __builtin_constant_p(x)
#define ALWAYS static inline __attribute__((__always_inline__))
void odd(int) __attribute__((__warning__("an odd number")));
void count(int) __attribute__((__warning__("a counted number")));
int counted;
extern int next(void);
ALWAYS int half(int n) { if (KNOWN(n) && n % 2) odd(n); return n / 2; }
int cut(int a, int b) { return a == 5 ? half(a) + b : half(b); }
int three(void) { return half(7); }
void odd(int n) { }
ALWAYS int tally(int n) { if (KNOWN(n) && n % 2) count(n); return n / 2; }
int nine(void) { return tally(9); }
void count(int n) { counted += n; }
ALWAYS int each(int n) { if (KNOWN(n) && n % 2) odd(next()); return n / 2; }
int eight(void) { return each(17); }
