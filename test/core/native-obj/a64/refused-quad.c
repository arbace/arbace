/* Our own writing: one long double in a union beside itself, given back: 16 bytes that come in q0, not in x0 and x1. */
/* nobj-without: -mgeneral-regs-only */
/* nobj-refused: floating or vector members alone passed by value */
/* nobj-mutant: aggr-floats */
union reading { long double whole; long double same[1]; };
extern union reading measure(int);
void note(union reading *to, int which) { *to = measure(which); }
