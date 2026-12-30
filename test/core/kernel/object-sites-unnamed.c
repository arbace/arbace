/* A caller of an always_inline function that may come to its assertion is named, whichever other caller leaves it open (doc/core/SPEC.md §15.56). `stored` leaves the assertion of `fits`
   open for c2r, `two` decides it. In each of the others the conditions around the call leave one number, 9, by a range or by bits: gcc 15.2 knows it at -O1, -O2 and -Os, keeps the call of
   `past` there and refuses the unit, "inlined from" each of the six by name (asked). c2r's own __builtin_constant_p of such a number is 0. So each is left to C by its name, never printed without
   the call and without a word: a printed one is what this fixture is to catch. The mutant names none, neither the one that
   leaves it open nor those that gcc may come by. Arbace's own, EPL-1.0. */
/* c2r-refused: stored: an assertion */
/* c2r-refused: band: an assertion */
/* c2r-refused: between: an assertion */
/* c2r-refused: same: an assertion */
/* c2r-refused: masked: an assertion */
/* c2r-refused: bits: an assertion */
/* c2r-printed: fits two */
/* c2r-mutant: sites-runs-left */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
#define ALWAYS static inline __attribute__((__always_inline__))
void past(void) __attribute__((__error__("past the end")));
struct box { int n, m; };
ALWAYS int fits(int n) { if (__builtin_constant_p(n) && n > 3) past(); return n; }
int two(void) { return fits(2); }
int stored(struct box *b, int k) { if (k) b->n = 9; if (k) return fits(b->n); return 0; }
int band(int n) { if (n < 9 || n > 9) return 0; return fits(n); }
int between(int n) { if (n > 8 && n < 10) return fits(n); return 0; }
int same(int a, int b) { if (a == b && b == 9) return fits(a); return 0; }
int masked(unsigned a) { if (a < 16 && (a & 15) == 9) return fits(a); return 0; }
int bits(int n) { if (n & ~1) return 0; if (!n) return 0; return fits(n * 9); }
