/* Our own writing. nobj-refused: weak
 * nobj-opts: -fPIC */
extern __attribute__((weak)) int maybe;
int has(void) { return &maybe != 0; }
