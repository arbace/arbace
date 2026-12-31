/* What gcc knows of a number by its bits (doc/core/SPEC.md §15.55), beside object-sites-span.c: a bit-field's width, the bits that `&`, `|`, `^` and a shift set or clear, a quotient, a
   count of bits, a difference that always wraps. gcc makes the call in each of the first thirteen (15.2, -O1 and -O2), and has no number for the six after. Refused by name.
  
   `b14` and `b18` are refused too: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not for a bit-field, nor for a count of bits. Arbace's own, EPL-1.0. */
/* c2r-refused: b1: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines field */
/* c2r-refused: b2: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines mark */
/* c2r-refused: b3: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines apart */
/* c2r-refused: b4: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines odd */
/* c2r-refused: b5: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines high */
/* c2r-refused: b6: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines filled */
/* c2r-refused: b7: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines flip */
/* c2r-refused: b8: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines shifted */
/* c2r-refused: b9: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines lower */
/* c2r-refused: b10: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines share */
/* c2r-refused: b11: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines count */
/* c2r-refused: b12: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines some */
/* c2r-refused: b13: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines around */
/* c2r-refused: b14: an assertion c2r cannot decide */
/* c2r-refused: b18: an assertion c2r cannot decide */
/* c2r-printed: field mark apart odd high filled flip shifted lower share count some around field7 odd3 high16 shift7 count31 around4 b15 b16 b17 b19 */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-span */
struct part { unsigned three : 3; int sign : 3; };
int ask(void);
void past(void) __attribute__((__error__("past the end")));
#define ASKS(name, e) static inline __attribute__((__always_inline__)) int name(int n, const struct part *p) { if (__builtin_constant_p(e)) past(); return n; }
ASKS(field, p->three < 8)
ASKS(mark, p->sign >= -4)
ASKS(apart, ((unsigned char)n & 256))
ASKS(odd, (n | 1) != 0)
ASKS(high, (n & 240) == 15)
ASKS(filled, ((unsigned char)n | 255))
ASKS(flip, ((unsigned char)n ^ 1) < 256)
ASKS(shifted, (1 << (n & 3)) <= 8)
ASKS(lower, ((n << 4) & 15))
ASKS(share, 100 / n <= 100)
ASKS(count, __builtin_popcount(n) <= 32)
ASKS(some, !(n | 1))
ASKS(around, ((unsigned)n & 3) - 4 > 5)
ASKS(field7, p->three < 7)
ASKS(odd3, (n | 1) != 3)
ASKS(high16, (n & 240) == 16)
ASKS(shift7, (1 << (n & 3)) <= 7)
ASKS(count31, __builtin_popcount(n) <= 31)
ASKS(around4, ((unsigned)n & 3) - 3 > 5)
int b1(const struct part *p) { return field(ask(), p); }
int b2(const struct part *p) { return mark(ask(), p); }
int b3(const struct part *p) { return apart(ask(), p); }
int b4(const struct part *p) { return odd(ask(), p); }
int b5(const struct part *p) { return high(ask(), p); }
int b6(const struct part *p) { return filled(ask(), p); }
int b7(const struct part *p) { return flip(ask(), p); }
int b8(const struct part *p) { return shifted(ask(), p); }
int b9(const struct part *p) { return lower(ask(), p); }
int b10(const struct part *p) { return share(ask(), p); }
int b11(const struct part *p) { return count(ask(), p); }
int b12(const struct part *p) { return some(ask(), p); }
int b13(const struct part *p) { return around(ask(), p); }
int b14(const struct part *p) { return field7(ask(), p); }
int b15(const struct part *p) { return odd3(ask(), p); }
int b16(const struct part *p) { return high16(ask(), p); }
int b17(const struct part *p) { return shift7(ask(), p); }
int b18(const struct part *p) { return count31(ask(), p); }
int b19(const struct part *p) { return around4(ask(), p); }
