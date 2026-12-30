/* a64-inlined.c's `twofold` with no object of the unit's (doc/core/SPEC.md §15.56): what gcc inlined nobody says, so the answer is 0 and `checked` is called, with 4 too, as K3-D4 (a) has it. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-no-text: c2r_ck */
/* c2r-text: twofold(a, 4) */
void checked(int);
int ask(int);
static inline __attribute__((__always_inline__)) int look(int n) { if (!__builtin_constant_p(n)) checked(n); return ask(n); }
static inline int twofold(int a, int n) { return look(n) + a; }
int fixed(int a) { return twofold(a, 4); }
