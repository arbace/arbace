/* A local whose last write before the read is not the one every run comes from (doc/core/SPEC.md §15.55): the known 9 is the last (`known`), one of two (`either`), in the
   other way to a label (`joined`) or a case (`fallen`), known by a sum (`added`), or a loop's turn before (`counted`). gcc 15.2 makes the call in `known` and `added` at -O1 and
   -O2; c2r refuses all by name: which of the others gcc follows is its optimizer's. Arbace's own, EPL-1.0. */
/* c2r-refused: known: an assertion c2r cannot decide */
/* c2r-refused: e2: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines either */
/* c2r-refused: e3: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines joined */
/* c2r-refused: e4: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines fallen */
/* c2r-refused: e5: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines added */
/* c2r-refused: e6: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines counted */
/* c2r-refused: e1: an assertion that fails where gcc inlines known */
/* c2r-printed: either joined fallen added counted */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-drop */
void past(void) __attribute__((__error__("past the end")));
int ask(int);
#define ASKS(name) static inline __attribute__((__always_inline__)) int name(int n) { if (__builtin_constant_p(n) && n > 8) past(); return n; }
ASKS(known) ASKS(either) ASKS(joined) ASKS(fallen) ASKS(added) ASKS(counted)
int e1(int k) { int n = ask(k); k += n; n = 9; return known(n) + k; }
int e2(int k) { int n = 9; if (k) n = ask(k); return either(n); }
int e3(int k) { int n = 9; if (k) goto on; n = ask(k); on: return joined(n); }
int e4(int k) { int n = 9; switch (k) { case 1: n = ask(k); case 2: return fallen(n); } return n; }
int e5(int k) { int n = ask(k); k += n; n = 4; n += 5; return added(n) + k; }
int e6(int k) { int n = 9, s = 0; while (k--) { s += counted(n); n = ask(k); } return s; }
