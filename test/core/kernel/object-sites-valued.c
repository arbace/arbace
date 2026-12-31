/* An assertion's call whose value is used (doc/core/SPEC.md §15.55): `known odd ? odd_one () : n / 2`, returned, an argument, in a statement expression. gcc keeps each call where the
   number is known to be odd; c2r took none of them for an assertion and printed the unit without one.
   `right` is left to C too: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not for a number that three functions of the unit are handed one after another. Arbace's own, EPL-1.0. */
/* c2r-refused: w1: an assertion that fails */
/* c2r-refused: w2: an assertion that fails */
/* c2r-refused: w3: an assertion that fails */
/* c2r-refused: w4: an assertion that fails */
/* c2r-refused: right: an assertion c2r cannot decide */
/* c2r-printed: chosen returned handed inner */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-valued */
int past(void) __attribute__((__error__("past the end")));
#define ALWAYS static inline __attribute__((__always_inline__))
#define ODD(n) (__builtin_constant_p(n) && (n) % 2 != 0)
ALWAYS int chosen(int n) { return ODD(n) ? past() : n / 2; }
ALWAYS int returned(int n) { if (ODD(n)) return past(); return n / 2; }
ALWAYS int handed(int n) { return __builtin_abs(ODD(n) ? past() : n / 2); }
ALWAYS int inner(int n) { int r = ODD(n) ? ({ past(); }) : n / 2; return r; }
int right(int n) { return chosen(n) + chosen(6) + returned(8) + handed(n) + inner(4); }
int w1(int n) { return n - chosen(7); }
int w2(int n) { return n - returned(7); }
int w3(int n) { return n - handed(7); }
int w4(int n) { return n - inner(7); }
