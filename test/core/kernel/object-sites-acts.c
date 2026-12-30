/* An assertion whose own condition does something or not by an answer of __builtin_constant_p (doc/core/SPEC.md §15.55). gcc 15.2 knows the number in each function, so the right side of `&&` never runs, or the other arm; the Rust's text may answer 0 and
   would store, call or read through a pointer that may be NULL. The call of `past` is made by neither, but what the condition does is another run: each is left to C by name. `mixed` reads where
   one answer is 1 and the other 0, which gcc never has. `before` calls whatever the answer is, `plain` and
   `inside` only reckon, `handed` is told the answer: they are printed. Arbace's own, EPL-1.0. */
/* c2r-refused: stores: an assertion c2r cannot decide: the condition of the call of past does something by an answer of __builtin_constant_p */
/* c2r-refused: calls: an assertion c2r cannot decide: the condition of the call of past does something by an answer of __builtin_constant_p */
/* c2r-refused: adds: an assertion c2r cannot decide: the condition of the call of past does something by an answer of __builtin_constant_p */
/* c2r-refused: chooses: an assertion c2r cannot decide: the condition of the call of past does something by an answer of __builtin_constant_p */
/* c2r-refused: reads: an assertion c2r cannot decide: the condition of the call of past does something by an answer of __builtin_constant_p */
/* c2r-refused: tells: an assertion c2r cannot decide: the condition of the call of past does something by an answer of __builtin_constant_p */
/* c2r-refused: mixed: an assertion c2r cannot decide: the condition of the call of past does something by an answer of __builtin_constant_p */
/* c2r-printed: before plain inside given handed */
/* c2r-mutant: text-effect */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
int ask(int);
struct cell { int used; };
int stores(int v) { int n = 3; if (!KNOWN(n) && (v = 7) > 9) past(); return v; }
int calls(void) { int n = 3; if (!KNOWN(n) && ask(n) > 1000) past(); return n; }
int adds(int v) { int n = 3; if (({ v += KNOWN(n) ? 1 : 100; !KNOWN(n); })) past(); return v; }
int chooses(void) { int n = 3; if (KNOWN(n) ? 0 : ask(n)) past(); return n; }
int reads(struct cell *c) { int n = 3; if (!KNOWN(n) && c->used > 5) past(); return n; }
int tells(void) { int n = 3; if (ask(KNOWN(n) ? 1 : 2) > 1000 && !KNOWN(n)) past(); return n; }
int mixed(struct cell *c) { int m = 4; if (KNOWN(3) && !KNOWN(m) && c->used > 5) past(); return m; }
int before(int v) { int n = 3; if ((v = ask(v), !KNOWN(n))) past(); return v; }
int plain(int v) { int n = 3; if (!KNOWN(n) && v / 4 > 3) past(); return v; }
int inside(void) { int n = 3; if (({ int q = !KNOWN(n); q; })) past(); return n; }
ALWAYS int given(int n) { if (!KNOWN(n) && ask(n) > 1000) past(); return n; }
int handed(void) { return given(3); }
