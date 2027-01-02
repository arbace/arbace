/* Our own writing: a pair of small numbers fetched from anywhere and handed over in one register, in a unit whose processor takes no access out of line. */
/* nobj-opts-arm64: -mstrict-align */
/* nobj-refused: passed or read by words, aligned to 4 */
/* nobj-mutant: strict-any */
struct pair { int a, b; };
extern int width(struct pair);
int measure(const struct pair *p) { return width(*p); }
