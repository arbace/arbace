/* An assertion that stands unless gcc finds a number to be no less than 0 (doc/core/SPEC.md §15.55), whose call is made where gcc does not know it or knows the contrary. A condition over
   it, a type, a mask or a counter says so, and nothing writes the number between. gcc 15.2 drops each call at -O1, -O2 and -Os; where something does, or the condition says less, it keeps
   the call: object-numbers-refused.c. A theatre's cloakroom. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* The rule for these is not written yet (P: what stands unless gcc finds a number to be no less than 0): until it is, c2r leaves these functions in C by name, where gcc drops the call; then every one is printed. */
/* c2r-refused: handed_out: an assertion c2r cannot decide */
/* c2r-refused: closed: an assertion c2r cannot decide */
/* c2r-refused: on_the_list: an assertion c2r cannot decide */
/* c2r-refused: hang: an assertion c2r cannot decide */
/* c2r-refused: hung: an assertion that fails where gcc inlines hang */
/* c2r-refused: rainy: an assertion c2r cannot decide */
/* c2r-refused: noted: an assertion c2r cannot decide */
/* c2r-refused: brushed: an assertion c2r cannot decide */
/* c2r-refused: gloves: an assertion c2r cannot decide */
/* c2r-refused: ticket: an assertion c2r cannot decide */
/* c2r-refused: least: an assertion c2r cannot decide */
/* c2r-refused: hooks: an assertion c2r cannot decide */
#define SEEN(x) __builtin_constant_p(x)
#define INTO static inline __attribute__((__always_inline__))
void past(void) __attribute__((__error__("may be less than nothing"), __noreturn__));
int ask(int);
void brush(int *);
/* N coats: past () unless gcc knows that they are not less than none */
#define COATS(n) do { if (!SEEN((n) >= 0) || (n) < 0) past(); } while (0)
/* the same of a copy, and its value */
#define COUNTED(n) ({ __auto_type coats = (n); COATS(coats); coats; })
/* some at a time, till none is left or the bell rings */
long handed_out(int coats) { long log = 1; while (coats > 0) { COATS(coats); log = log * 3 + coats; if (ask(coats) == 5) return -log; coats -= 1 + coats / 3; } return log; }
long closed(int coats) { if (coats < 0) return ask(coats) * 2L; COATS(coats); return coats + 100L; }
long on_the_list(const int *list) { if (list[1] < 0) return 40; return 40L - COUNTED(list[1]) + *list; }
INTO long hang(int coats, int hook) { COATS(coats); return coats * 10L + hook; }
long hung(int hook, int coats) { return coats > 0 ? hang(coats, hook) : hook; }
long rainy(int coats, int umbrellas) { if (coats >= 0 && umbrellas != 3) { COATS(coats); return coats - umbrellas; } return 77; }
long noted(int coats) { const _Bool none = coats < 0; const int said = ask(9); if (none) return said; COATS(coats); return coats * 2L + said; }
/* another unit had the address before */
long brushed(int coats) { long log = 0; brush(&coats); for (; coats >= 1; coats -= 4) { COATS(coats); log += log + coats; } return log; }
/* a type and a mask without a sign, and no fewer than 3 */
long gloves(unsigned char pairs) { const int all = pairs + pairs; COATS(all); return all + 1L; }
long ticket(int number) { COATS(number & 0x1ff); return (number & 0x1ff) - 6L; }
long least(int coats) { int paid = coats > 3 ? coats : 3; COATS(paid); return paid * 5L; }
/* counted down to the last hook, 0 */
long hooks(int from) { long log = 7; for (int hook = from; hook >= 0; hook--) { COATS(hook); log = (log * 2 + hook) % 1013; } return log; }
