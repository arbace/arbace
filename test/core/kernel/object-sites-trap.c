/* A trap where a call that gcc never makes would stand (doc/core/SPEC.md §15.55). gcc 15.2 inlines `whole` and `within` and knows the number at each call, so `past` is called nowhere; the Rust hands the answer on, and in the place
   of the call, still in its text, one trapping instruction stands: were c2r wrong about it, the program would stop there and not go on. Two lines in the unit's .traps.tsv say `trap`. Under the mutant nothing stands in any.
   `second` is left to C: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not where one number is asked for twice, the first answer behind it. `first` is printed, with its trap. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-left: second */
/* c2r-text: asm!("ud2", options(noreturn)) */
/* c2r-mutant: trap-none */
/* c2r-mutant: trap-call */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
int ask(int);
ALWAYS int whole(int n) { if (!KNOWN(n)) past(); return ask(n); }
ALWAYS int within(int n, int top) { if (KNOWN(n)) { if (n > 8) past(); return n; } return ask(top); }
int first(void) { return whole(4); }
int second(int top) { return within(5, top) + within(top, 9); }
