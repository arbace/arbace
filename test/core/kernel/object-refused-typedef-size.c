/* A volatile object of a typedef'd type read in the size of a parameter's array (doc/core/SPEC.md §15.60): the read is made at the
   function's entry, and no operation of the body holds it, so c2r refuses the function by name. The typedef's name stood around the type,
   the volatile under it was not seen, and the function was printed without the read. Arbace's own, EPL-1.0. */
/* c2r-refused: an effect in the array size of parameter row */
/* c2r-refused: an effect in the array size of parameter grid */
/* c2r-printed: plain */
/* c2r-mutant: type-names */
typedef volatile int port_t;
typedef port_t *port_ref;
int once(port_ref p, int row[*p]) { return row[0]; }
int inner(port_t *p, int (*grid)[*p]) { return (*grid)[0]; }
int plain(int n, int row[n]) { return n + row[0]; }
