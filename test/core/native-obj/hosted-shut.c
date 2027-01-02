/* Our own writing: a library's file under -fvisibility=hidden: what it defines is its own unless it says otherwise, what it only names may be anybody's.
 * nobj-with: --hosted
 * nobj-opts: -fPIC -fvisibility=hidden
 * nobj-library: yes
 * nobj-regs: body
 * nobj-mutant: shut-open
 */
int common = 1; int asked(void) { return 10; }
extern int programs; extern int of_program(int);
__attribute__((visibility("default"))) int seen = 3;
__attribute__((visibility("default"))) int shows(int k) {
  switch (k) { case 0: return common++; case 1: return asked(); case 2: return programs++; case 3: return of_program(k); case 4: return seen++; default: { int (*volatile f)(void) = asked; return f(); } }
}
