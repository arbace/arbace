/* An always_inline function's assertion that one caller leaves open, while another comes to it by what gcc alone knows (doc/core/SPEC.md §15.56). `counted` hands `below` a number that a loop has counted: c2r cannot say, so
   it is left to C. `chosen` calls it in the case of 4 alone: gcc 15.2 knows n there and comes to `past`, the Rust's own __builtin_constant_p of n is 0. That one caller is open is no
   answer for the other: each is left to C by its own name, `small` and `below` are printed. Under the mutant neither is named, and both are printed without the call. Arbace's own, EPL-1.0. */
/* c2r-refused: counted: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines below */
/* c2r-refused: chosen: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines below */
/* c2r-printed: below small */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-runs-left */
#define ALWAYS static inline __attribute__((__always_inline__))
void past(void) __attribute__((__error__("past the end")));
int ask(int);
ALWAYS int below(int n) { if (__builtin_constant_p(n) && n > 3) past(); return n; }
int small(void) { return below(2); }
int counted(int k) { int i = 0; while (ask(i) < k) i++; return below(i); }
int chosen(int n) { switch (n) { case 4: return below(n); default: return ask(n); } }
