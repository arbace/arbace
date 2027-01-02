/* Our own writing: a structure of one vector by value, an aggregate that v0 would hold. */
/* nobj-with: --hosted */
/* nobj-refused: vector members passed by value */
typedef int v4i __attribute__((vector_size(16))); struct one { v4i v; };
int first(struct one a) { return a.v[0]; }
