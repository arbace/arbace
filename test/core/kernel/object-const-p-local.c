/* __builtin_constant_p of a function's own locals and constants, in ordinary code: 0, by the user's ruling of 2026-12-22 (K3-D27, doc/core/SPEC.md: 1 inside
   a compile-time assertion's condition only, K3-D4 (a) elsewhere), where gcc -O1 and up says 1. The arms here do the same, as such a question's have to, so
   the runs agree; the text shows which arm is printed. The same local handed to an always_inline function is a constant of that call, told as every
   other (§15.56): there both say 1. Judged with object-const-p-local.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-text: by_hand(k) */
/* c2r-text: by_hand(m) */
/* c2r-mutant: cp-locals */
#define ALWAYS static inline __attribute__((always_inline))
extern int by_hand(int n);
int own(void) { int k = 5; return __builtin_constant_p(k) ? k + 2 : by_hand(k); }
int sum(void) { int k = 5, m = k * 3; return __builtin_constant_p(m) ? m + 2 : by_hand(m); }
ALWAYS int told(int n) { return __builtin_constant_p(n) ? 1 : 2; }
ALWAYS int copied(int n) { int m = n + 1; return __builtin_constant_p(m) ? 3 : 4; }
int hands(int v) { int k = 5; return told(k) + 10 * told(v) + 100 * copied(k) + 1000 * copied(v); }
