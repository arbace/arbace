/* A number that a condition over the call fixes (doc/core/SPEC.md §15.55): on the path past `n == 4`, `n != 4` that returned, `case 4:`, or `n` that is 0, gcc takes the
   number for the running program's own and makes the assertion's call (15.2, -O1 and -O2); c2r took its __builtin_constant_p for 0 there and dropped
   the call without a word. Refused by name. In `two`, `falls` and `asked` gcc makes none, nor does c2r keep one; a write on another path (`e11`) changes nothing.
   `e8` and `e9` are refused too, though gcc makes no call there: c2r has to show that without gcc's object ("0 only where it is shown"), and does not where a condition named the number on one of two ways that have met since. Arbace's own, EPL-1.0. */
/* c2r-refused: e1: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines after */
/* c2r-refused: e2: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines past_it */
/* c2r-refused: e3: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines in_case */
/* c2r-refused: e4: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines zero */
/* c2r-refused: e5: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines next */
/* c2r-refused: e6: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines both */
/* c2r-refused: e7: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines member */
/* c2r-refused: within: an assertion c2r cannot decide */
/* c2r-refused: e11: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines apart */
/* c2r-refused: e8: an assertion c2r cannot decide */
/* c2r-refused: e9: an assertion c2r cannot decide */
/* c2r-printed: after past_it in_case zero next both member two falls other apart e10 asked */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-branch */
int ask(void);
void past(void) __attribute__((__error__("past the end")));
struct note { int n; };
#define KNOWN(x) __builtin_constant_p(x)
#define NOT(name, k) static inline __attribute__((__always_inline__)) int name(int n) { if (KNOWN(n) && n == k) past(); return n; }
NOT(after, 4) NOT(past_it, 4) NOT(in_case, 4) NOT(zero, 0) NOT(next, 5) NOT(both, 4) NOT(member, 4) NOT(two, 4) NOT(falls, 4) NOT(other, 4) NOT(apart, 4)
int e1(int n) { if (n == 4) return after(n); return 0; }
int e2(int n) { if (n != 4) return 1; return past_it(n); }
int e3(int n) { switch (n) { case 3: ask(); break; case 4: return in_case(n); } return 0; }
int e4(int n) { if (n) return 0; return zero(n) + ask(); }
int e5(int n) { if (n == 4) return next(n + 1); return 0; }
int e6(int n, int k) { if (k > 2 && !(n != 4)) return both(n); return 0; }
int e7(struct note *p) { if (p->n == 4) return member(p->n); return 0; }
int within(int n) { if (n == 4) { if (KNOWN(n) && n > 3) past(); } return n; }
int e8(int n) { switch (n) { case 4: case 7: return two(n); } return 0; }
int e9(int n) { switch (n) { case 4: ask(); case 7: return falls(n); } return 0; }
int e10(int n) { if (n == 5) return other(n); return 0; }
int e11(int n, int k) { if (n == 4) { if (k) n = ask(); else apart(n); } return n; }
int asked(int n) { if (KNOWN(n)) { if (n == 4) past(); } if (KNOWN(n) && n == 4) past(); return n; }
