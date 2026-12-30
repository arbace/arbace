/* seg-gs-1225 (doc/core/SPEC.md §15.35): what gcc moves in pieces of its own choice through a segment, a whole structure, a bit-field
   or 16 bytes, c2r refuses by name; such an object's address and its other members are no such access. Arbace's own, EPL-1.0. */
/* c2r-refused: in a named address space */
/* c2r-mutant: seg-plain */
struct trio { int a, b, c; };
struct mix { struct trio t; unsigned low : 5, high : 11; };
struct trio whole(struct mix __seg_gs *m) { return m->t; }
void whole_put(struct mix __seg_gs *m, struct trio t) { m->t = t; }
unsigned high(struct mix __seg_gs *m) { return m->high; }
void high_put(struct mix __seg_gs *m, unsigned v) { m->high = v; }
struct trio __seg_gs *part(struct mix __seg_gs *m) { return &m->t; }
