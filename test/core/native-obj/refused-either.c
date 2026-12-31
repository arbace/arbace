/* Our own writing (alp-cures-0102): an assertion as either's, broken by one of the two values the local may hold: gcc says the same.
 * nobj-refused: a call of wrong is reached
 */
extern void wrong(void) __attribute__((error("a stair over the roof")));
extern int tall;
int steps(int k) { int n = tall ? 14 : 9; if (n * 2 > 20) wrong(); return n * k; }
