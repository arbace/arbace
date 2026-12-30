/* The bytes of an array that another member counts, GNU's counted_by (doc/core/SPEC.md §15.83), asked for by __builtin_dynamic_object_size: the count as it stands when the array's address is
   reckoned, times an element's bytes, none for a negative count; what the block was allocated with says nothing against it, though it be less. The static question has no answer.
   The address of the array itself, `&s->books`, asks the same of gcc 15.2, through a cast and handed on too.
   Judged with object-bytes-counted.main.c, against gcc's object. Arbace's own, EPL-1.0. */
/* c2r-mutant: run-counted */
/* c2r-mutant: run-offset */
/* c2r-mutant: os-counted-at */
typedef unsigned long size;
void *fetch(size n) __attribute__((alloc_size(1)));
void note(void *p, size n);
struct shelf { int held; short tag; int books[] __attribute__((counted_by(held))); };
struct drawer { long id; unsigned char held; char pens[] __attribute__((counted_by(held))); };
struct chest { char lid[8]; struct { int held; int kind; long coats[] __attribute__((counted_by(held))); }; };
#define LEFT(p) (long)__builtin_dynamic_object_size(p, 0)
#define PART(p) (long)__builtin_dynamic_object_size(p, 1)
static inline __attribute__((__always_inline__)) long ask(const void *p) { return LEFT(p); }

long books(struct shelf *s) { return LEFT(s->books) * 1000 + PART(s->books); }
long book(struct shelf *s, int i) { return LEFT(s->books + i) * 1000 + LEFT(&s->books[1]); }
long still(struct shelf *s) { return __builtin_object_size(s->books, 0); }
long pens(struct drawer *d) { return LEFT(d->pens); }
long coats(struct chest *c) { return LEFT(c->coats); }
long made(size n, int held) { struct shelf *s = fetch(n); s->held = held; return LEFT(s->books) * 1000 + LEFT(s); }
long kept(struct shelf *s) { int *b = s->books; note(b, 1); s->held = 2; return LEFT(b) * 1000 + LEFT(s->books); }
long given(struct shelf *s) { return ask(s->books); }
long fill(struct shelf *s, int n) { if (LEFT(s->books) < n) return -1; __builtin_memset(s->books, 1, n); return n; }
long known(int held) { struct shelf *s = fetch(28); s->held = held; return LEFT(s->books) * 1000 + LEFT(s->books + 1) + __builtin_object_size(s->books, 0); }
long whole(struct shelf *s) { return LEFT(&s->books) * 1000 + PART((const void *)&s->books); }
long beyond(struct shelf *s, int n) { s->held = n; return ask(&s->books) * 1000 + __builtin_object_size(&s->books, 0); }
long apiece(struct chest *c, int i) { return LEFT(&c->coats[i]) * 1000 + PART(&c->coats); }
static struct shelf mine = { 2, 0, { 7, 8 } };
long own(int held) { mine.held = held; return ask(mine.books) * 1000 + PART(mine.books); }
