/* gcc 15's __builtin_counted_by_ref (doc/c/SPEC.md §5.8): the address of the member that counts a flexible array member's elements
   (GNU's counted_by), of that member's own type; a null pointer constant of type void * for any other array, its argument not
   evaluated. Checks itself; the values by hand from extend.texi and gcc-15.2.0's c-parser.cc and c-typeck.cc.
   Arbace's own, EPL-1.0. */
typedef __SIZE_TYPE__ size_t;
#define REF(a) __builtin_counted_by_ref(a)
/* the counter written by the function its type chooses: none where there is no counter */
static void in_none(void *at, size_t n) { }
static void in_unsigned(unsigned *at, size_t n) { *at = n; }
static void in_byte(signed char *at, size_t n) { *at = n; }
static void in_char(char *at, size_t n) { *at = n; }
#define COUNT(a, n) _Generic(REF(a), char *: in_char, signed char *: in_byte, unsigned *: in_unsigned, void *: in_none)(REF(a), n)
#define IS(a, b) do { if ((a) != (b)) return __LINE__; } while (0)
struct counted { short tag; unsigned nr; long v[] __attribute__((__counted_by__(nr))); };
struct plain { unsigned nr; long v[]; };
struct fixed { unsigned nr; long v[4]; };
struct deep { struct { union { signed char n; float f; }; int k; }; int v[] __attribute__((counted_by(n))); };
enum week { mon, tue };
struct kinds { enum week e; int v[] __attribute__((counted_by(e))) __attribute__((counted_by(e))); };
struct outer { int z; struct counted *in; struct counted last; };
struct arrow { int z; struct { char c; long v[] __attribute__((counted_by(c))); } in; };
union room { long all[8]; struct counted c; struct plain p; struct deep d; struct kinds k; struct outer o; struct arrow a; } r1, r2;
int calls;
struct counted *next(struct counted *c) { calls++; return c; }
struct plain *next_plain(struct plain *c) { calls++; return c; }
static struct counted held = { 1, 2 };
static unsigned *const where = REF(held.v);
static void *const none = REF(((struct plain *)0)->v);
int main(void) {
  struct counted *c = &r1.c;
  c->nr = 7; COUNT(c->v, 9); IS(c->nr, 9); IS(c->tag, 0);
  COUNT((c->v), 0x100000005); IS(c->nr, 5);
  r2.p.nr = 7; COUNT(r2.p.v, 9); IS(r2.p.nr, 7);
  IS(REF(c->v), &c->nr); IS(REF((*c).v), &c->nr); IS(REF(r2.p.v), (void *)0); IS(REF(((struct fixed *)c)->v), (void *)0);
  /* the counter's type, with the object's qualifiers */
  IS(_Generic(REF(c->v), unsigned *: 1, void *: 2, default: 3), 1);
  IS(_Generic(REF(((const struct counted *)c)->v), const unsigned *: 1, default: 3), 1);
  IS(_Generic(REF(((volatile struct counted *)c)->v), volatile unsigned *: 1, default: 3), 1);
  IS(_Generic(REF(r2.p.v), void *: 2, default: 3), 2);
  IS(sizeof REF(c->v), 8); IS(sizeof *REF(c->v), 4); IS(sizeof *REF(r2.d.v), 1);
  __typeof__(*REF(r2.d.v)) small = 300; IS(small, 44);
  __auto_type at = REF(c->v); *at += 5; IS(c->nr, 10);
  /* a counter in anonymous members, one named twice, one through another pointer, one of a member */
  r2.all[0] = -1; COUNT(r2.d.v, 3); IS(r2.d.n, 3); IS(((unsigned char *)&r2)[1], 255);
  COUNT(r2.k.v, tue); IS(r2.k.e, tue);
  r2.o.in = c; COUNT(r2.o.in->v, 21); IS(c->nr, 21); COUNT(r2.o.last.v, 22); IS(r2.o.last.nr, 22);
  struct arrow *a = &r1.a; COUNT(a->in.v, 6); IS(a->in.c, 6); IS((void *)REF(a->in.v), (void *)&r1.all[1]);
  /* the base evaluated once; not at all where the array has no counter, or under sizeof */
  c->nr = 0; *REF(next(c)->v) = 4; IS(calls, 1); IS(c->nr, 4);
  IS(REF(next_plain(&r2.p)->v), (void *)0); IS(calls, 1);
  IS(sizeof REF(next(c)->v), 8); IS(calls, 1);
  /* a constant address, a null pointer constant */
  IS(where, &held.nr); IS(none, (void *)0); IS(_Generic(1 ? REF(r2.p.v) : at, unsigned *: 1, void *: 2), 1);
  return 0;
}
