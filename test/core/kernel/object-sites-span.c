/* What gcc knows of a number it doesn't know (doc/core/SPEC.md §15.55): `n | -1`, `(n & 7) < 8`, `(unsigned char)n < 256` have one answer whatever n is, so gcc makes the
   assertion's call (15.2, -O1 and -O2), through a local and a second function too (`handed`). c2r took their
   __builtin_constant_p for 0 and dropped the call without a word. Refused by name. Of the others gcc has no number. (`n & 0` and `n * 0`: object-const-p-scalar.c.) Arbace's own, EPL-1.0. */
/* c2r-refused: e3: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines every */
/* c2r-refused: e4: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines left */
/* c2r-refused: e6: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines sign */
/* c2r-refused: e7: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines low */
/* c2r-refused: e8: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines byte */
/* c2r-refused: e9: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines wide */
/* c2r-refused: e10: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines top */
/* c2r-refused: e11: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines part */
/* c2r-refused: e17: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines handed */
/* c2r-printed: every left sign low byte wide top part low7 byte5 part8 sum inner handed e13 e14 e15 e16 */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-span */
int ask(void);
extern volatile int gauge;
void past(void) __attribute__((__error__("past the end")));
#define ALWAYS static inline __attribute__((__always_inline__))
#define ASKS(name, e) ALWAYS int name(int n) { if (__builtin_constant_p(e)) past(); return n; }
ASKS(every, n | -1)
ASKS(left, 0 << n)
ASKS(sign, -1 >> n)
ASKS(low, (n & 7) < 8)
ASKS(byte, (unsigned char)n < 256)
ASKS(wide, (unsigned char)n > 300)
ASKS(top, (unsigned)n >> 31 > 1)
ASKS(part, (unsigned)n / 16 >= 1u << 28)
ASKS(low7, (n & 7) < 7)
ASKS(byte5, (unsigned char)n < 255)
ASKS(part8, n % 8 < 7)
ASKS(sum, n + 1)
ALWAYS int inner(int n) { int m = n; return m % 100; }
ALWAYS int handed(int n) { int m = inner(n); if (__builtin_constant_p((m & 1) < 2)) past(); return m; }
int e3(void) { return every(ask()); }
int e4(void) { return left(ask()); }
int e6(void) { return sign(ask()); }
int e7(void) { return low(ask()); }
int e8(void) { return byte(ask()); }
int e9(void) { return wide(ask()); }
int e10(void) { return top(ask()); }
int e11(void) { return part(ask()); }
int e13(void) { return low7(ask()); }
int e14(void) { return byte5(ask()); }
int e15(void) { return part8(ask()); }
int e16(void) { return sum(gauge); }
int e17(int n) { return handed(n); }
