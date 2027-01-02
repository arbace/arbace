/* Our own writing: a vector by value, which goes by v0 to v7 there: x86-64 passes one, arm64 not yet. */
/* nobj-with: --hosted */
/* nobj-refused: vector members passed by value in an object */
typedef int v4i __attribute__((vector_size(16)));
v4i add(v4i a, v4i b) { return a + b; }
