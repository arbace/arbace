/* Our own writing (khost-1226): an assertion as choice's, broken by one arm alone, on a machine that has what is asked for: gcc says the same.
 * nobj-refused: a call of wrong is reached
 */
extern void wrong(void) __attribute__((error("more guests than coats")));
/* a bus with a trailer has 30 seats, one without 18; the driver has one and the guide has one, and there are 20 coats */
static inline __attribute__((always_inline)) _Bool trailer(void) { __asm__ goto("jmp %l[alone]" : : : : alone); return 1; alone: return 0; }
int guests(int waiting) { if ((trailer() ? 30 : 18) - 2 > 20) wrong(); return waiting * 2; }
