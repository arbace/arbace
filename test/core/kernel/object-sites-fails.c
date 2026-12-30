/* An assertion that fails where gcc inlines its function (doc/core/SPEC.md §15.55): gcc refuses the unit, and c2r refuses it by name,
   the function that holds the call named. Neither halves's own body nor its other two calls show it. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion that fails where gcc inlines halves: the call of odd */
/* c2r-no-undef: odd */
/* c2r-mutant: sites-drop */
/* c2r-mutant: sites-anyway */
/* c2r-gcc-refuses: declared with attribute error: seven has no half */
int odd(void) __attribute__((__error__("seven has no half")));
/* half of N, which must not be a number known to be odd */
static inline __attribute__((__always_inline__)) int halves(int n) { return __builtin_constant_p(n) && n % 2 != 0 ? odd() : n / 2; }
int right(int n) { return halves(n) + halves(6); }
int wrong(int n) { return n - halves(7); }
