/* What stands in a value thrown away, `(void) ({ .. });`, runs, and what it writes is written (doc/core/SPEC.md §15.55): `late`'s count is `m` after it, so gcc keeps the call of `tell` and the program makes it for 6 and more; `left` leaves by a jump there, `back` returns, and in `round` a loop ends there.
   Before 2026-12-28 the reading of a function's runs passed over it: `late`'s count was 1 to it, no run came to the call, and the Rust's text had it left out without a word. The mutant reads so again: the harness counts fewer calls. Without gcc's object a call of a `warning` is left to C where the answer isn't shown to be no: so is `left`, whose question stands behind a label. In `late` and `back` a no is shown, and the Rust makes the calls that gcc makes.
   Written from that idea alone. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an assertion c2r cannot decide: the call of tell under a condition that asks __builtin_constant_p */
/* c2r-left: left */
/* c2r-text: tell(n) */
/* c2r-mutant: sites-range-void */
/* c2r-mutant: warned-shown */
#define KNOWN(x) __builtin_constant_p(x)
extern void tell(int) __attribute__((__warning__("more than five")));
extern int next(void);
int late(int m) { int n = 1; (void)({ n = m; }); if (!KNOWN(m) && n > 5) tell(n); return n; }
int left(int m) { int n = 7; (void)({ if (m) goto out; 0; }); n = 1; out: if (!KNOWN(m) && n > 5) tell(n); return n; }
int back(int m) { int n = 7; (void)({ if (m > 6) return 3; n = m; n; }); if (!KNOWN(m) && n > 5) tell(n); return n; }
int round(int m) { int n = 1; while (next()) { (void)({ if (m) break; n = 8; n; }); n = 2; } if (!KNOWN(m) && n > 5) tell(n); return n; }
