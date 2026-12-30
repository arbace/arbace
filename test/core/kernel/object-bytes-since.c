/* The bytes of a structure's array handed to a function that gcc folds in late, where the pointer to the structure came from memory, a call or a parameter, or was moved: the member is taken after all that, so gcc 15.2 has its bytes at -O2 (doc/core/SPEC.md §15.83), not
   the unknown. Only a pointer kept in the array itself and moved there by a number has lost it. Boxes on a cart, each with a label. Written from that idea alone, judged with object-bytes-since.main.c, against gcc 15.2's object. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-rows: wide kept_on label */
/* c2r-mutant: os-late-led */
#define PART(p) (long)__builtin_dynamic_object_size(p, 1)
typedef unsigned long size;
struct box { long weight; char label[16]; int seal; struct box *under; };
struct crate { long weight; char label[16]; };
struct tin { int kind; union { char label[16]; long number; } u; int lid; };
struct cart { struct box *load; struct crate *crate; struct tin *tin; void *any; int n; };
extern struct box *spare;
struct box *lifted(int);
void *nailed(size bytes) __attribute__((__alloc_size__(1), __malloc__));
void stuck(void *), torn(int), read_out(const char *, long);
/* its loop keeps gcc from folding it in before it has read the parts' sizes */
static inline void label(const char *s) { int gone = 0; for (int i = 0; i < 4; i++) gone += s[i] == '-'; if (gone) torn(gone); read_out(s, PART(s)); }
void loaded(struct cart *c) { struct box *b = c->load; label(b->label); }
void in_place(struct cart *c) { label(c->load->label); }
void global(void) { struct box *b = spare; label(b->label); }
void called(int k) { struct box *b = lifted(k); label(b->label); }
void either(struct cart *c, struct box *other) { struct box *b = c->n ? c->load : other; label(b->label); }
void lowest(struct cart *c) { struct box *b = c->load; while (b->under) b = b->under; label(b->label); }
/* moved: by a number, by the program's, back in front of what the pointer led to */
void next_one(struct cart *c) { struct box *b = c->load; b++; label(b->label); }
void any_one(struct cart *c) { struct box *b = c->load + c->n; label(b->label); }
void in_front(struct cart *c) { struct box *b = (struct box *)((char *)c->any - 8); label(b->label); }
/* the array last in its structure, in a union, and through a cast */
void last(struct cart *c) { struct crate *b = c->crate; label(b->label); }
void in_union(struct cart *c) { struct tin *t = c->tin; label(t->u.label); }
void cast(struct cart *c) { struct box *b = c->any; label((const char *)(void *)b->label); }
/* on by the program's number within the label */
void from_there(struct cart *c) { struct box *b = c->load; label(b->label + c->n); }
/* a block whose bytes are known, one box on: no more than the block has left */
void nailed_next(size bytes) { struct box *b = nailed(bytes); stuck(b); b++; label(b->label); }
/* a pointer kept in the label and moved by a number: gcc has forgotten the label there */
void kept_on(size bytes) { struct box *b = nailed(bytes); stuck(b); const char *s = b->label; s++; label(s); }
