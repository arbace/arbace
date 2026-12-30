/* A packed structure or union whose member's type is one of c2r's own with `align(N)` (a GNU vector's): Rust takes no such type in a `packed`
   one (E0588). Refused by name; a structure aligned over its members is §15.3's (object-packed-align.c); this is
   doc/core/SPEC.md §15.63. Arbace's own, EPL-1.0. */
/* c2r-refused: 's member in of a type with an alignment of its own, which Rust takes in no packed type (E0588) */
/* c2r-refused: the packed union's member all of a type with an alignment of its own, which Rust takes in no packed type (E0588) */
/* c2r-mutant: packed-aligned */
typedef int four __attribute__((__vector_size__(16)));
struct tight { char c; four in; } __attribute__((__packed__));
union snug { char c; four all; } __attribute__((__packed__));
int read_tight(struct tight *p) { return p->in[1] + p->c; }
int read_snug(union snug *p) { return p->all[2]; }
