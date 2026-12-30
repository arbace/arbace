/* Our own writing: three numbers of 4 bytes copied whole, which a word of 8 may not fetch, in a unit whose processor takes no access out of line. */
/* nobj-opts-arm64: -mstrict-align */
/* nobj-refused: copied whole, aligned to 4 */
/* nobj-mutant: strict-any */
struct rgb { unsigned r, g, b; };
void paint(struct rgb *to, const struct rgb *from) { *to = *from; }
