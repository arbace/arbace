/* One number twice (doc/core/SPEC.md §15.55): `y - z`, `y == z` and `y ^ z` of `h (n, n)` are known to gcc without n, by the arguments and not by the names, so it makes the
   assertion's call (15.2, -O1 and -O2); c2r took their __builtin_constant_p for 0 there and dropped it without a word. Refused by name. Through a local written
   once (`copied`) and a function between (`passed`). In `apart` the numbers are two. Arbace's own, EPL-1.0. */
/* c2r-refused: e1: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines minus */
/* c2r-refused: e2: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines equal */
/* c2r-refused: e3: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines xor */
/* c2r-refused: e4: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines most */
/* c2r-refused: e5: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines copied */
/* c2r-refused: e6: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines passed */
/* c2r-printed: minus equal xor most copied passed apart between e7 */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-itself */
int ask(void);
void past(void) __attribute__((__error__("past the end")));
#define NOT(name, t, c) static inline __attribute__((__always_inline__)) int name(t y, t z) { if (__builtin_constant_p(c) && (c)) past(); return y == z; }
NOT(minus, int, !(y - z)) NOT(equal, int, y == z) NOT(xor, unsigned, !(y ^ z)) NOT(most, long, y <= z) NOT(copied, int, !(y - z)) NOT(passed, int, !(y - z)) NOT(apart, int, !(y - z))
static inline __attribute__((__always_inline__)) int between(int y, int z) { return passed(z, y); }
int e1(int n) { return minus(n, n); }
int e2(int n) { return equal(n, n); }
int e3(int n) { return xor(n, n); }
int e4(int n) { return most(n, n); }
int e5(void) { int a = ask(), b = a; return copied(a, b); }
int e6(int n) { return between(n, n); }
int e7(int n, int m) { return apart(n, m); }
