/* gcc's object names a function by its symbol, which an asm label tells apart from C's name (doc/core/SPEC.md §15.55, §15.56): every question of the object is asked by the symbol. (An assertion's function by its label: `a64-read-warned.c`.) `held` is `kept` there, a body of its own: no proof that gcc inlined it, so its question is 0 in the text; `sunk`, `gone`, stands nowhere
   and takes the answer. `past` has the symbol of `halt`, which `stops` calls as anyone may: that says nothing against gcc's acceptance. `sm\u00e5`'s name is UTF-8 there. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-accepted-labels.o */
/* c2r-text: sunk(n: i32, c2r_ck0: bool) */
/* c2r-no-text: held c2r_ck */
/* c2r-mutant: accepted-labels */
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __asm__("halt") __attribute__((__error__("past the end")));
void halt(void);
int ask(int);
#define STEP(k) s += ask(i + k) * 3; s ^= ask(s) + ask(i + 7 * k); s -= ask(s ^ k) / 3; s += ask(s + 1) % (k + 11)
static inline int held(int n, int m) __asm__("kept");
static inline int held(int n, int m) { int s = 0; for (int i = 0; i < m; i++) { STEP(1); STEP(2); STEP(3); STEP(5); STEP(6); STEP(8); STEP(9); STEP(10); } return KNOWN(n) ? s + 100 : s - ask(n); }
static inline int sunk(int n) __asm__("gone");
static inline int sunk(int n) { return KNOWN(n) ? n * 3 : ask(n); }
int uses(int m) { return held(4, m) + held(m, ask(m)) + held(6, m + 2); }
int sinks(int m) { return sunk(4) + sunk(m); }
int sm\u00e5(int n) { return ask(n) + 2; }
int stops(int n) { if (n == 77) halt(); if (KNOWN(n)) past(); return n; }
