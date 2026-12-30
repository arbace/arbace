/* kernel-random-2-1226 (doc/core/SPEC.md §15.38): a function that only names a pointer to a structure whose layout Rust cannot give: the
   unit is printed under C2R_LEAVE, and was lost for the type (opaque-none). Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an alignment of 16 inside a packed struct */
/* c2r-left: read */
/* c2r-mutant: opaque-none */
/* c2r-mutant-refused: an alignment of 16 inside a packed struct */
struct wide { unsigned a; } __attribute__((aligned(16)));
struct odd { char a; struct wide b; } __attribute__((packed));
struct odd *give(struct odd *);
int named(int n) { return give(0) != 0; }
int read(struct odd *p) { return p->b.a; }
