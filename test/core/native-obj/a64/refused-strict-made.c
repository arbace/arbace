/* Our own writing: a pair of small numbers made on the way and lent out, in a unit whose processor takes no access out of line. */
/* nobj-opts-arm64: -mstrict-align */
/* nobj-refused: copied whole, aligned to 4 */
/* nobj-mutant: strict-any */
struct pair { int a, b; };
void lend(const struct pair *);
void give(int k) { lend(&(struct pair){ k, 2 }); }
