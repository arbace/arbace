/* Our own writing (expect-1228): the first operand of __builtin_expect is a const object and the second has an effect: gcc -O2 reads the object's value,
 * a constant, and drops the effect; at -O0 it keeps it.
 * nobj-refused: __builtin_expect of an operand gcc may fold
 * nobj-mutant: expect-const
 */
int ring(void);
static const int bells = 6;
int peal(int n) { return n + (int) __builtin_expect(bells, ring()); }
