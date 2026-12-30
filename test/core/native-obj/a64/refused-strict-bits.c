/* Our own writing: a field of bits over two bytes, in a unit whose processor takes no access out of line. */
/* nobj-opts-arm64: -mstrict-align */
/* nobj-refused: a bit-field */
/* nobj-mutant: strict-any */
struct dial { unsigned low : 10, mid : 12, high : 10; };
unsigned turn(struct dial *d, unsigned v) { d->mid = v; return d->high; }
