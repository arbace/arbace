/* Our own writing (krev-1226). nobj-refused: the thread-local object mine */
extern __thread int mine;
int read_it(void) { return mine; }
