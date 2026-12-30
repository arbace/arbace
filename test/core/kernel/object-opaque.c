/* kernel-random-2-1226 (doc/core/SPEC.md §15.38): a structure whose layout Rust cannot give, under C2R_LEAVE: the Rust holds it as bytes of
   its size and alignment and only points to it; each function that needs more of it is the C's. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an alignment of 16 inside a packed struct */
/* c2r-text: c2r_opaque: [u8; */
/* c2r-left: member shown item_of_member copied by_value local step gap field element whole tight_first set_all taken */
/* c2r-statics: odds outer skew */
/* c2r-mutant: opaque-size */
/* c2r-mutant: opaque-use */
struct link { struct link *next, *prev; };
struct odd { char a; struct { unsigned b; } __attribute__((aligned(16))); long c; struct link l; } __attribute__((packed, aligned(8)));
struct wide { long x __attribute__((aligned(16))); };
struct tight { char c; struct wide w; } __attribute__((packed));
struct outer { int n; struct odd o; int last; };
struct skew { char c; struct tight t; int last; };
struct few { struct odd *first; struct odd two[2]; };
extern void note(long);
struct odd *give(struct odd *);
struct tight *grip(struct tight *);
struct odd odds[3] = { { 1, 2, 3 }, { 4, 5, 6 }, { 7, 8, 9 } };
struct outer outer = { 10, { 11, 12, 13 }, 14 };
struct skew skew = { 1, { 2, { 3 } }, 4 };
/* the Rust's: pointers alone */
int null(int n) { return give(0) != 0; }
struct odd *same(struct odd *p) { return give(p); }
int gripped(struct tight *p) { return grip(p) == p; }
struct odd *item(struct link *q) { return (struct odd *)((char *)q - __builtin_offsetof(struct odd, l)); }
unsigned long size(void) { return sizeof(struct odd) + sizeof(struct tight) + _Alignof(struct odd); }
int ends(struct outer *p) { p->n++; return p->n * 100 + p->last; }
struct odd *inner(struct outer *p) { return &p->o; }
struct outer *next(struct outer *p) { return p + 1; }
int skewed(struct skew *p) { return p->last; }
struct odd *head(struct few *p) { return p->first; }
/* the C's */
int member(struct odd *p) { return p->b; }
void shown(struct odd *p) { note(p->a); note(p->b); note(p->c); }
struct link *item_of_member(struct odd *p) { return &p->l; }
void copied(struct odd *p, struct odd *q) { *p = *q; }
long by_value(struct odd x) { return x.c; }
int local(int n) { struct odd x = { n, n + 1, n + 2 }; return give(&x) == &x; }
struct odd *step(struct odd *p, int n) { return p + n; }
long gap(struct odd *p, struct odd *q) { return p - q; }
long field(struct outer *p) { return p->o.c; }
struct odd *element(struct few *p) { return &p->two[1]; }
void whole(struct outer *p, struct outer *q) { *p = *q; }
long tight_first(struct tight *p) { return p->w.x; }
void set_all(struct few *p) { p->first = &p->two[1]; p->two[0] = p->two[1]; }
int taken(struct skew x) { return x.last; }
