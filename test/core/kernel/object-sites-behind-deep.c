/* An assertion that a number comes to through twelve calls of five arguments each, some of them from a function left to C (doc/core/SPEC.md §15.55). c2r reads each caller as its Rust hands the number on and as the C shim does, and carries the callers' readings from the one to
   the other: one for all the arguments of a call. One for each would be 5^12, and c2r would never end. The assertion is left out, for `outer` too, which hands less than c2r's Rust. Judged with object-sites-behind-deep.main.c. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: its attribute zero_call_used_regs */
/* c2r-flags: -O2 */
/* c2r-left: outer */
/* c2r-no-text: asm!("ud2" */
/* c2r-mutant: text-shim */
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
int ask(int);
#define LEVEL(name, next) static inline __attribute__((__always_inline__)) int name(int n, int a, int b, int c, int d) { static int runs; runs++; return next(n, b, c, d, a) + runs; }
static inline __attribute__((__always_inline__)) int last(int n, int a, int b, int c, int d) { static int runs; runs++; if (!KNOWN(n)) past(); return ask(n + a) + b * c - d + runs; }
LEVEL(l1, last)
LEVEL(l2, l1)
LEVEL(l3, l2)
LEVEL(l4, l3)
LEVEL(l5, l4)
LEVEL(l6, l5)
LEVEL(l7, l6)
LEVEL(l8, l7)
LEVEL(l9, l8)
LEVEL(l10, l9)
LEVEL(l11, l10)
static int three(void) { return 3; }
__attribute__((__zero_call_used_regs__("used"))) int outer(int v) { return l11(three(), v, 1, 2, v); }
int inner(int v) { return l11(5, v, v, 3, 4); }
