/* kflags-1226 (doc/core/SPEC.md §15.43; doc/core/KERNEL-RUST-RULES.md, T1): the address of a member of an object at a pointer that may be null, asked
   for its number. Under -fno-strict-overflow `&p->link` is p plus an offset, and an item that begins as many bytes below null has a member at null; Rust's
   `&raw mut (*p).link` is never null for LLVM, so that a loop down to it has no end.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow -fno-strict-aliasing -fno-delete-null-pointer-checks -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-text: *to = &raw mut (*p).deep */
/* c2r-mutant: member-asked */
/* c2r-mutant: asked-memory */
#define NULL ((void *) 0)
/* so many bytes further down, of a whole item */
#define DOWN(p, bytes) ((struct item *) &((char *) (p))[-(long) (bytes)])
struct link { struct link *next; };
struct in { int pad; struct link deep; };
struct item { long key; struct link link; struct in in; struct link row[3]; };
enum { LINK = __builtin_offsetof(struct item, link), DEEP = __builtin_offsetof(struct item, in.deep), THIRD = __builtin_offsetof(struct item, row[2]) };
/* how many steps of so many bytes from an item down to the one whose link would stand at null, bounded so that a fault ends */
int steps(struct link *from, long by) {
  struct item *p = DOWN(from, LINK);
  int n = 0;
  while (&p->link) {
    if (n == 99) return -1;
    p = DOWN(p, by);
    n++;
  }
  return n;
}
/* the same question as a truth, by a local, of a member's member, and of an array's element */
int truth(struct link *l) { struct item *p = DOWN(l, LINK); return &p->link ? 1 : 2; }
int by_local(struct link *l) { struct item *p = DOWN(l, LINK); struct link *q; q = &p->link; if (!q) return 2; return 1; }
int deep(struct link *l) { struct item *p = DOWN(l, DEEP); return &p->in.deep == NULL; }
int row(struct link *l) { struct item *p = DOWN(l, THIRD); return &p->row[2] == NULL; }
int at(struct link *l, int i) { struct item *p = DOWN(l, LINK) - i; return !&p[i].link; }
/* through a function of the unit: what it is given, what it gives back */
static inline int is_null(const void *q) { return q == NULL; }
int given(struct link *l) { return is_null(&DOWN(l, LINK)->link); }
static inline struct link *link_of(struct item *p) { return &p->link; }
int back(struct link *l) { return link_of(DOWN(l, LINK)) ? 1 : 2; }
/* its number: a sign and an order */
int number(struct link *l) { struct item *p = DOWN(l, LINK); return (long) &p->link < 0 ? 3 : (unsigned long) &p->link < 4096 ? 2 : 1; }
/* not asked: the plain place */
struct far { int k; struct in deep; };
void put(struct far *p, struct in **to) { *to = &p->deep; }
/* put into memory and read back: a member of another object, a global, an array, a local by its address, an initializer */
struct head { struct link *first; int n; };
struct link *kept; struct head some;
int stored(struct head *h, struct link *l) { h->first = &DOWN(l, LINK)->link; h->n = 1; return h->first ? 1 : 2; }
int global(struct link *l) { kept = &DOWN(l, LINK)->link; return kept ? 1 : 2; }
int in_array(struct link *l) { struct link *a[2]; a[0] = &DOWN(l, LINK)->link; a[1] = NULL; return a[0] ? 1 : 2; }
int by_address(struct link *l) { struct link *q = NULL, **to = &q; *to = &DOWN(l, LINK)->link; return q ? 1 : 2; }
int begun(struct link *l) { struct head h = { .first = &DOWN(l, LINK)->link }; return h.first ? 1 : 2; }
