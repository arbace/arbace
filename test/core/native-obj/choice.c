/* Our own writing (khost-1226): an assertion that compares a constant with a choice between two constants, the condition not known when the unit is read: a feature of
 * the machine that an asm goto asks for. It holds whichever arm is chosen, so its call is no code. An assertion that one arm breaks: refused-choice.
 * nobj-no-undef: wrong
 * nobj-mutant: choice-arm
 * nobj-mutant: choice-effect
 */
extern void wrong(void) __attribute__((error("a tray too many")));
#define IN static inline __attribute__((always_inline))
#ifdef __x86_64__
#define NEVER "jmp %l[single]"
#else
#define NEVER "b %l[single]"
#endif
/* whether an oven has the plate of that number: the text says it, and every oven has one alone */
IN _Bool plate(const int nth) { __asm__ goto(NEVER : : "i"(nth) : : single); return 1; single: return 0; }
#define TRAYS (plate(2) ? 9 : 5)
/* a product, a difference, equality, a choice in a choice, a shift: no oven has room for more than 40 loaves, four on a tray */
int below(int k) { if (40 < TRAYS * 4) wrong(); return k * 10 + TRAYS; }
int above_it(int k) { if (TRAYS - 3 >= 7) wrong(); return k * 2; }
int equal(int k) { if (TRAYS == 7) wrong(); return k + 3; }
int twice(int k) { if ((plate(2) ? (plate(3) ? 14 : 9) : 5) > 14) wrong(); return k - 1; }
int shifted(int k) { if ((1UL << (TRAYS + 28)) - 1 < 0x1ffffffffUL) wrong(); return k ^ 5; }
/* in a function put in the place of its calls: the loaves left over play no part, and a plate whose number is known to be the first isn't asked for;
   one that is there makes room for one loaf more */
IN int over(int loaves, const int nth) { if (!(((nth > 1 && __builtin_constant_p(nth) ? plate(nth) : 0) ? 41 : 40) >= TRAYS * 4)) wrong(); return loaves % 20; }
int outer(int k) { return over(k, 1) * 100 + over(k / 20, 2); }
/* the same told by two negations, in a loop that is none: a double batch and seven loaves more stay under 80 */
int halves(int k) { do { if (!(!(TRAYS * 8 + 7 >= 80))) wrong(); } while (0); return k / 2 - TRAYS; }
/* where the arms differ the condition is asked; where they don't, what it does is done all the same, once and in order */
int picks(int k) { if ((k > 50 ? 9 : 5) > 6) return 1; return 2; }
int count(int k, int *n) { *n = *n * 3 + k; return *n & 1; }
int asks(int k, int *n) { if ((count(k, n) ? 3 : 4) > 2 && (count(k + 1, n) ? 5 : 9) != 7) k += *n; else k = 0; if ((count(k, n) ? 3 : 4) > 9) k = -1; return k; }
int divides(int k) { if (100 / (k > 50 ? 5 : 4) > 30) return 1; return k; }
int apart(int k, int *n) { if ((count(k, n) ? 0 : 0) || (count(k, n) ? 2 : 1)) return 7; return 8; }
