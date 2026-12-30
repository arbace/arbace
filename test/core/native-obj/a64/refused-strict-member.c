/* Our own writing: a number that stands where its record was pressed together, in a unit whose processor takes no access out of line. */
/* nobj-opts-arm64: -mstrict-align */
/* nobj-refused: of a packed record */
/* nobj-mutant: strict-any */
struct __attribute__((packed)) stub { char row; unsigned seat; };
unsigned seat(const struct stub *s) { return s->seat; }
