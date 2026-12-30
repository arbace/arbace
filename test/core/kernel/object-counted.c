/* kernel-survey-1-1226 (doc/c/SPEC.md §5.8): gcc 15's __builtin_counted_by_ref: the address of a flexible array member's counter, of the
   counter's own type, or a null void pointer where the array has none, whose argument is not evaluated.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: counted-null */
typedef __SIZE_TYPE__ size_t;
struct counted { short tag; unsigned nr; long v[] __attribute__((__counted_by__(nr))); };
struct plain { unsigned nr; long v[]; };
struct deep { struct { union { signed char n; float f; }; int k; }; int v[] __attribute__((counted_by(n))); };
struct outer { int z; struct counted *in; };
#define REF(a) __builtin_counted_by_ref(a)
/* the counter written by the function its type chooses: none where there is no counter */
static void in_none(void *at, size_t n) { }
static void in_unsigned(unsigned *at, size_t n) { *at = n; }
static void in_byte(signed char *at, size_t n) { *at = n; }
#define COUNT(a, n) _Generic(REF(a), signed char *: in_byte, unsigned *: in_unsigned, void *: in_none)(REF(a), n)
int calls;
struct counted *next(struct counted *c) { calls++; return c; }
struct plain *next_plain(struct plain *c) { calls++; return c; }
void set_counted(struct counted *c, size_t n) { COUNT(c->v, n); }
void set_plain(struct plain *c, size_t n) { COUNT(c->v, n); }
void set_deep(struct deep *c, int n) { COUNT(c->v, n); }
void set_in(struct outer *o, int n) { COUNT(o->in->v, n); }
void once(struct counted *c, int n) { COUNT(next(c)->v, n); }
int never(struct plain *c) { return REF(next_plain(c)->v) == 0; }
int widths(struct counted *c, struct deep *d) { return sizeof *REF(c->v) * 10 + sizeof *REF(d->v); }
int types(const struct counted *c, struct plain *p) { return _Generic(REF(c->v), const unsigned *: 1, unsigned *: 2, default: 3) * 10 + _Generic(REF(p->v), void *: 1, default: 2); }
unsigned grow(struct counted **p) { __auto_type at = REF((*p)->v); at[0] += 5; return (*p)->nr; }
