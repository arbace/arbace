/* A question of __builtin_constant_p of two parameters of which no call hands both a constant (doc/core/SPEC.md §15.56): it is no at every call, so
   the function takes no bool for either, and no call may hand one. c2r handed the known one's all the same, an argument the printed function did not
   have (E0061 to rustc: the unit was lost, loudly). The mutant does so again. Judged with object-const-p-two.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-mutant: cp-idle */
#define ALWAYS static inline __attribute__((always_inline))
#define known(x) __builtin_constant_p(x)
extern void said(long what);

/* one call, the first no constant; two calls, each with another one known; both known in one */
ALWAYS void scaled(long n, int m) { said(known(n * m + 1) ? 1 : 2); }
ALWAYS void crossed(long n, int m) { said(known(n + m) ? 1 : 2); }
ALWAYS void met(long n, int m) { said(known(n + m) ? 1 : 2); }
/* handed on, where the last asks of both; and where it asks of one of them besides */
ALWAYS void inner(long n, int m) { said(known(n - m) ? 1 : 2); }
ALWAYS void outer(long n, int m) { inner(n + 1, m); said(known(n ^ m) ? 3 : 4); }
ALWAYS void besides(long n, int m) { said(known(n | m) ? 1 : 2); said(known(m) ? 5 : 6); }
ALWAYS void through(int m, long n) { besides(n, m * 2); }

int one(int k) { scaled(k, 3); return k; }
int two(int k) { crossed(k, 3); crossed(4, k); return k; }
int both(int k) { met(k, 3); met(4, 5); return k; }
int chain(int k) { outer(k, 7); return k; }
int part(int k) { through(9, k); return k; }
