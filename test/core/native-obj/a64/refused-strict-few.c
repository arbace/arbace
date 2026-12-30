/* Our own writing: a few bytes copied by a builtin from anywhere, in a unit whose processor takes no access out of line. */
/* nobj-opts-arm64: -mstrict-align */
/* nobj-refused: of a few bytes */
/* nobj-mutant: strict-any */
unsigned long pick(const char *from) { unsigned long v; __builtin_memcpy(&v, from, sizeof v); return v; }
