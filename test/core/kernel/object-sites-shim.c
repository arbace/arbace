/* Assertions of functions that the C shim holds (doc/core/SPEC.md §15.55). `outer` and `more` stay there for their attribute. In the whole unit gcc 15.2 knows what `three` and `part` give, and what `deep` gives through `below`; in the shim the Rust's functions are
   only declared, so it would keep the calls of `past`. What gives them their numbers is left to C beside them, by name, `part` for `more` alone, and `below` for `deep`; `ask_of`, inline, is copied there as before, and `lean` for `open`, which c2r leaves to C because it can't say the number, and gcc can; and `apart`, which no assertion asks, stays in Rust.
   Under the mutant only those two are left, and gcc refuses the shim. Judged with object-sites-shim.main.c. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: its attribute zero_call_used_regs */
/* c2r-flags: -O2 */
/* c2r-left: outer more three part deep below open */
/* c2r-mutant: shim-asks */
#define LEFT __attribute__((__zero_call_used_regs__("used")))
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
int ask(int);
static int three(void) { return 3; }
static int below(void) { return 4; }
static int deep(void) { return below() + 1; }
static int part(int n) { return n / 2; }
static int apart(int n) { static int runs; return n + ++runs; }
ALWAYS int ask_of(int n) { if (!KNOWN(n)) past(); return ask(n); }
ALWAYS int lean(int n) { if (KNOWN(n) && n < 4) past(); return n; }
int open(void) { int k = 2; for (int i = 0; i < 3; i++) k++; return lean(k); }
LEFT int outer(int v) { int n = three(); if (!KNOWN(n) || n > 9) past(); return ask_of(deep()) + apart(v) + n; }
LEFT int more(int v) { int n = part(8); if (!KNOWN(n)) past(); return v + part(v); }
int inner(int v) { return three() + part(v) + deep() + apart(v); }
