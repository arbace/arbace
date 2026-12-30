/* Our own writing: a number whose type says it may stand anywhere, in a unit whose processor takes no access out of line. */
/* nobj-opts-arm64: -mstrict-align */
/* nobj-refused: aligned to 1 */
/* nobj-mutant: strict-any */
typedef unsigned loose __attribute__((aligned(1)));
unsigned grab(const loose *p) { return *p; }
