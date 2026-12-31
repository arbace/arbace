/* Our own writing (kadv-1227): a parameter the call gives a constant, asked about by __builtin_constant_p and written in the arm that is there for the constant. What a
 * condition is has one answer: the one by which the code behind it is dead is the one its arm is built by, also where parts of the condition are still evaluated.
 * nobj-mutant: never-first
 * nobj-mutant: parts-unsaid
 * nobj-mutant: said-lost
 * nobj-mutant: ask-given
 */
#define LAID static inline __attribute__((always_inline))
extern int rings(int);

/* a baker's dozens: the arm writes what it asked about, in a statement, a loop, one way of two */
LAID int loaves(unsigned n) { if (__builtin_constant_p(n)) { n = 13; return n; } return n + 1; }
LAID int crumbs(unsigned n) { int all = 0; if (__builtin_constant_p(n)) { while (n) { all += n; n--; } return all; } return n; }
LAID int trays(unsigned n, int late) { if (__builtin_constant_p(n) && n > 5) { if (late) n = 2; return n; } return n + 100; }
int bakes(int x) { return loaves(9) * 1000 + loaves(x); }
int sweeps(int x) { return crumbs(4) * 1000 + crumbs(x); }
int evenings(int x) { return trays(9, x & 1) * 1000 + trays(4, x) + trays(x, x); }
static int alone(unsigned n) { if (__builtin_constant_p(n)) { n = 6; return n; } return 6; }
int single(int x) { return alone(40) + x; }

/* no way ends in the arm, nothing is dead behind it: the condition is what the call gives all the same */
LAID int scales(int n, int x) { if (__builtin_constant_p(n) && n == 2) { x += 40; n = x; } if (n == 2) return -5; return x; }
int weighs(int x) { return scales(2, x); }

/* the bell rings whatever the condition is by the rest of it */
LAID int doors(unsigned n, int who) { if (rings(who) || __builtin_constant_p(n)) { n = 7; return n; } return n + 1; }
LAID int gates(unsigned n, int who) { if (({ rings(who); __builtin_constant_p(n); })) { n = 8; return n; } return 8 + rings(who) * 0; }
LAID int turns(unsigned n, int who) { int k = 0; for (; k < 3; k++) { if (rings(who) || __builtin_constant_p(n)) { n += 2; continue; } n = 50; } return n * 10 + k; }
int visits(int who) { return doors(9, who) * 100 + (doors(who, 1) == 7); }
int passes(int who) { return gates(9, who); }
int rounds(int who) { return turns(1, who & 1) > 0; }
