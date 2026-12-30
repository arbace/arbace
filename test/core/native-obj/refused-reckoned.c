/* Our own writing (kclean3-1228): reckoned's assertion on a week's hours where it does not hold: gcc says the same.
 * nobj-refused: a call of wrong is reached
 */
extern void wrong(void) __attribute__((error("too long a week")));
enum { EARLY = 6, MARKET = 9 };
int opens(int k) { unsigned long hours = MARKET * 3; hours += EARLY; hours += EARLY * 2; hours += 4; if (hours > 48) wrong(); return k * 2; }
