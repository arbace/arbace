/* An assertion whose own condition does something behind an object's size (doc/core/SPEC.md §15.55). `outer` stays in the shim for its attribute, and there `cell` is only declared: gcc knows no size and hands the Rust none, where in the whole unit it says 8, as c2r
   does. `sized` would then store in `v` where gcc's program never does: it is left to C by name whatever c2r reads of the size, and
   `cell` beside it, for in the shim gcc would store there too without it. `bounded` only reckons behind it and is printed, for `outer` too. Under the mutant `text-size` both are, and under `shim-acts` `cell` is, and the shim's `sized` stores. Judged with
   object-sites-acts-size.main.c. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: outer: its attribute zero_call_used_regs */
/* c2r-refused: sized: an assertion c2r cannot decide: the condition of the call of past does something by an answer of __builtin_constant_p or an object's size */
/* c2r-printed: cell bounded inner */
/* c2r-left: outer sized cell */
/* c2r-mutant: text-size */
/* c2r-mutant: shim-acts */
#define LEFT __attribute__((__zero_call_used_regs__("used")))
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
static char kept[8];
static inline __attribute__((__always_inline__)) char *cell(void) { static int given; given++; return kept; }
static inline __attribute__((__always_inline__)) int sized(const char *p, int v) { static int runs; runs++; if (KNOWN(3) && __builtin_object_size(p, 0) != 8 && (v = 7) > 9) past(); return v + runs; }
static inline __attribute__((__always_inline__)) int bounded(const char *p, int v) { static int runs; runs++; if (KNOWN(3) && __builtin_object_size(p, 0) != 8 && v / 4 > 9) past(); return v - runs; }
LEFT int outer(int v) { return sized(cell(), v) * 100 + bounded(cell(), v); }
int inner(int v) { return bounded(cell(), v); }
