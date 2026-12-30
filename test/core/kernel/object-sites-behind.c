/* What a function left to C hands an always_inline one of the Rust (doc/core/SPEC.md §15.55, §15.56): `outer` stays in the shim for its attribute, and there `three` and `cell` are only declared, so gcc answers the questions about what they give
   with 0 and with no size, where c2r, which sees their bodies, says 1 and 8. The assertions of `checked` and `sized` are never made, by gcc's own reading of the whole unit, but the Rust's text comes to their places from `outer`: a trap there would stop a run that is right, so none
   stands there. `early` does something else where the answer is 0, the call left out: it is left to C by its own name, and `three` with it, for gcc has to see its body there or it would keep the call. `inner` hands a number that stands in the call itself. Judged with object-sites-behind.main.c. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: its attribute zero_call_used_regs */
/* c2r-flags: -O2 */
/* c2r-left: outer early three */
/* c2r-no-text: asm!("ud2" */
/* c2r-mutant: text-shim */
/* c2r-mutant: shim-asks */
#define LEFT __attribute__((__zero_call_used_regs__("used")))
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
typedef unsigned long size;
void past(void) __attribute__((__error__("past the end")));
int ask(int);
static char kept[8];
static int three(void) { return 3; }
ALWAYS char *cell(void) { static int given; given++; return kept; }
ALWAYS int checked(int n) { static int runs; runs++; if (!KNOWN(n)) past(); return ask(n + runs); }
ALWAYS int sized(const char *p, size n) { static int runs; size s = __builtin_object_size(p, 0); runs++; if (KNOWN(n) && s != 8) past(); return ask(runs) + p[n]; }
ALWAYS int early(int n) { static int runs; runs++; if (KNOWN(n)) return ask(n); past(); return -runs; }
LEFT int outer(int n) { return checked(three()) + sized(cell(), 4) + early(three()) + n; }
int inner(void) { return checked(5) + three() + sized(cell(), 2); }
