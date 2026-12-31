/* Our own writing. nobj-refused: a call through the pointer forks, which begins as vfork
 * nobj-with: --hosted */
extern int vfork(void);
static int (*forks)(void) = vfork;
void other(int (*f)(void)) { forks = f; }
int start(void) { return forks(); }
