/* What c2r refuses by name of layouts: bit-fields, packed and aligned members, flexible ones, a line a reason: each stays met (doc/core/SPEC.md §15.63). Arbace's own, EPL-1.0. */
/* c2r-refused: a union's bit-field */
/* c2r-refused: a bit-field of 70 bits in i128 */
/* c2r-refused: a bit-field initialized by an empty list */
/* c2r-refused: an alignment of 16 inside a packed struct */
/* c2r-refused: a designator into a string literal's array */
/* c2r-refused: a flexible array member initialized by a string literal */
union ub { unsigned a : 3; int w; };
struct w { __int128 q : 70; };
struct b { unsigned a : 3, b : 5; int z; };
struct wide { int a; } __attribute__((__aligned__(16)));
struct tight { char c; struct wide b; } __attribute__((__packed__));
int union_bits(union ub *u) { u->a = 5; return u->w; }
int wide_bits(struct w *w) { w->q = 3; return w->q; }
int listed(void) { struct b v = { .b = {} }; return v.b; }
int packed_wide(struct tight *p) { return p->b.a; }
int in_string(void) { char s[2][4] = { "abc", [0][1] = 'x' }; return s[0][1]; }
int flexible(void) { static struct { int n; char s[]; } x = { 3, "abc" }; return x.s[1]; }
