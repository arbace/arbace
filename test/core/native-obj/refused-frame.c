/* Our own writing. nobj-refused: past 2048 */
extern void use(char *);
void large(void) { char b[4000]; use(b); }
