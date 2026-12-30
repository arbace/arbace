/* Our own writing (khost-1226): with avx2 a call hands vectors over in other registers.
 * nobj-refused: the attribute target
 */
__attribute__((target("bmi2,avx2"))) int seven(void) { return 7; }
