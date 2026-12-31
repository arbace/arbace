/* A number that hangs on the place, given by a function that is asked over and over (doc/core/SPEC.md §15.55): `now` and `left` give what stands in memory, many
   calls ask them with the same and with other arguments, and c2r keeps an answer once made. Past `level == 4` the same call gives 4, for gcc too (15.2, -O1 and -O2),
   which makes the assertion's call in `t1`, `t2`, `t3`: an answer kept from before the condition dropped it without a word. Refused by name. In the others a
   write or an asm statement's output ends the number, or no condition stands over the call: gcc makes none, c2r keeps none.
   c2r still finds no constant in the others, and the second mutant shows it; but gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not there, for what a function of the unit gives nor for what an asm statement put out: they are left to C too. `t8` hands `calm` what another unit left in memory, asked once: shown, and printed. Arbace's own, EPL-1.0. */
/* c2r-refused: t1: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines seen1 */
/* c2r-refused: t2: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines seen2 */
/* c2r-refused: t3: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines seen3 */
/* c2r-refused: t4: an assertion c2r cannot decide */
/* c2r-refused: t5: an assertion c2r cannot decide */
/* c2r-refused: t6: an assertion c2r cannot decide */
/* c2r-refused: t7: an assertion c2r cannot decide */
/* c2r-printed: now left most seen1 seen2 seen3 calm t8 */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-kept-place */
/* c2r-mutant: sites-path */
#define ALWAYS static inline __attribute__((__always_inline__))
#define NOT4(name) ALWAYS int name(int n) { if (__builtin_constant_p(n) && n == 4) past(); return n; }
struct note { int n, m; };
int level;
int ask(void);
void past(void) __attribute__((__error__("past the end")));
ALWAYS int now(void) { return level; }
ALWAYS int left(struct note *p, int k) { return k ? p->n : p->m; }
ALWAYS int most(int a, int b) { int m = now(); return a > m ? a : b > m ? b : m; }
NOT4(seen1) NOT4(seen2) NOT4(seen3) NOT4(calm)
int t1(int a, int b) { int s = seen1(now()) + most(a, b) + most(b, a) + most(a, b); if (level == 4) s += seen1(now()); return s + most(1, 2) + now(); }
int t2(struct note *p) { int s = seen2(left(p, 1)) + left(p, 0) + left(p, 1); if (p->n == 4) s += seen2(left(p, 1)); return s; }
int t3(void) { if (level != 4) return now(); int s = now(); s += now(); return s + seen3(now()); }
int t4(void) { int s = calm(now()); if (level == 4) { level = ask(); s += calm(now()) + now(); } return s; }
int t5(int n) { int s = calm(n) + most(n, 1); if (n == 4) { __asm__("" : "=r"(n) : "0"(n + 1)); s += calm(n) + most(n, 1); } return s; }
int t6(void) { int s = calm(now()); if (level == 4) level = 5; s += calm(now()); return s + most(1, 1) + most(2, 1) + most(1, 2); }
int t8(struct note *p) { return calm(p->n) + p->m; }
int t7(struct note *p, struct note *q) { int s = calm(left(p, 1)); if (p->n == 4) s += calm(left(q, 1)) + calm(left(p, 0)); return s + left(p, 1); }
