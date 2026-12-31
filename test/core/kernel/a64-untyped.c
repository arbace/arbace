/* A live call of a label (doc/core/SPEC.md §15.55): `knock` is defined by the unit's own asm without a `.type`, so gcc's object has a symbol of no type for it, which is neither a function of the object nor undefined, and `door` calls it: gcc's front end answers the question 1, c2r reads 0. A call of `warning` that the object names in any way isn't settled by it, so `door` has its line `told`, without a number, as
   `gate` has for `ring`, which has a type. `hush` is named nowhere, and gcc tells of its calls: no line. Under the first mutant `door` is without one too.
   Two labels more, called where a number of hours is unknown (§15.56). The call of `ring_high`, which is `.globl`, leaves a relocation with its name, so that `noon` has none proves that gcc went the other way there: `lacks`. The call of `ring_low`, a local one, leaves none, not even in `dusk`, which does call it: that `night` has none says nothing. Under the second mutant it does. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w */
/* c2r-gcc-object: a64-untyped.o */
/* c2r-accepted: - knock told - - */
/* c2r-accepted: - ring told - - */
/* c2r-accepted: door knock told - - */
/* c2r-accepted: gate ring told - - */
/* c2r-proof: noon peal 0 lacks ring_high */
/* c2r-proof: night toll 0 copy - */
/* c2r-mutant: accepted-untyped */
/* c2r-mutant: accepted-hidden */
#define KNOWN(x) __builtin_constant_p(x)
int bell(int);
void knock(void) __attribute__((__warning__("nobody knocks")));
void ring(void) __attribute__((__warning__("nobody rings")));
void hush(void) __attribute__((__warning__("nobody hushes")));
__asm__(".text\n\t.globl knock\nknock:\n\tret\n\t.type ring, %function\n\t.globl ring\nring:\n\tret\n\t.globl ring_high\nring_high:\n\tret\nring_low:\n\tret");
int ring_high(int, int);
int ring_low(int, int);
static inline int peal(int hours, int wind) { int n = wind; if (KNOWN(hours)) n += hours; else n = ring_high(wind, hours); return n * 3; }
static inline int toll(int hours, int wind) { int n = wind; if (KNOWN(hours)) n -= hours; else n = ring_low(wind, hours); return n * 5; }
int door(int n) { if (KNOWN((long)n + 1 > (long)n)) knock(); return bell(n); }
int gate(int n) { if (KNOWN((long)n + 1 > (long)n)) ring(); return bell(n); }
int wall(int n) { if (KNOWN(n) && n > 3) hush(); return bell(n); }
int noon(int wind) { return peal(12, wind); }
int dawn(int hours, int wind) { return peal(hours, wind); }
int night(int wind) { return toll(11, wind); }
int dusk(int hours, int wind) { return toll(hours, wind); }
