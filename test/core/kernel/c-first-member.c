/* The first member's address is its object's own (c-real-1223; the class of cgo-arrow-type.c): a member at offset 0 reached
   through a struct, a union, an unnamed struct and union, an array's first element, a cast, a comma, `?:` and a statement
   expression, and then all that goes by the pointer's type: an arrow of two steps read and written, a difference, a step, an
   index, a copy, an atomic's width. Every outer type has a `p` of its own where the inner one has another. A program of
   bin/core-kernel cgo-sample (the fault operand-type breaks it) and c2r-sample. gcc 15.2.0, -O0 and -O2: the lines below. */
#include <stdio.h>

struct P { long next; unsigned char tt, va; int size; };
struct __attribute__((may_alias)) L { long next; unsigned char tt; struct P *p; }; /* 24 bytes, p at 16 */
struct __attribute__((may_alias)) A { struct L l; struct P *p; long pad[3]; };                /* a struct's */
union B { struct L l; struct { long a, b, c; struct P *p; }; long pad[9]; };
struct C { struct { struct L l; }; struct P *p; long pad; };      /* an unnamed struct's */
struct D { union { struct L l; long w[3]; }; struct P *p; int pad; }; /* an unnamed union's */
struct E { struct L l[2]; struct P *p; };                         /* an array's first element */
struct F { long next; unsigned char tt; struct P *p; int more[4]; };  /* the same beginning, by a cast */
struct G { struct { struct { struct A a; } y[2]; } x; struct P *p; }; /* several at once */

#define WAYS(X) X (st, struct A, &o->l) X (un, union B, &o->l) X (us, struct C, &o->l) X (uu, struct D, &o->l) \
  X (ar, struct E, &o->l[0]) X (dc, struct E, o->l) X (ca, struct F, (struct L *) o) X (de, struct G, &(&o->x.y[0].a)->l) \
  X (co, struct A, (o->pad[0]++, &o->l)) X (te, struct A, o->pad[0] ? &o->l : (struct L *) 0) X (se, struct A, ({ &o->l; }))
#define WAY(n, S, at) \
  static int read_##n (S *o) { return (at)->p->size * 10 + (at)->p->tt; } \
  static void write_##n (S *o, struct P *p) { (at)->p = p; (at)->p->size += 100; (at)->p->va++; --(at)->p->tt; } \
  static long diff_##n (S *o, S *u) { struct L *b; { S *t = o; o = u; b = (at); o = t; } return (at) - b; } \
  static long bytes_##n (S *o) { return (char *) ((at) + 1) - (char *) o; } \
  static struct L copy_##n (S *o) { return *(at); } \
  static int index_##n (S *o) { return (at)[0].p->size + (*(at)).p->va + (int) sizeof *(at); } \
  static void run_##n (void) { \
    struct P one = {0, 1, 2, 3}, two = {0, 40, 50, 60}; S a[24]; __builtin_memset (a, 0, sizeof a); \
    a[0].p = &two; ((struct L *) &a[0])->p = &one; ((struct A *) &a[0])->pad[0] = ((struct A *) &a[3])->pad[0] = 1; \
    printf (#n " %d", read_##n (a)); write_##n (a, &two); \
    printf (" %d %d %d %d %ld %ld %d %d\n", two.size, two.va, two.tt, one.size, diff_##n (a + 3, a), \
            bytes_##n (a), copy_##n (a).p == &two, index_##n (a)); }
WAYS (WAY)

struct n1 { signed char c; long p; }; struct n2 { short s; long p; }; union n4 { int i; long p; }; struct n8 { struct { long l; } in; int p; };
static void atomics (void) {
  struct n1 a = {127, 5}; struct n2 b = {-1, 6}; union n4 c = {.p = 0x1ffffffffL}; struct n8 d = {{1L << 40}, 7};
  int r = __atomic_fetch_add (&a.c, 1, 5), s = __atomic_add_fetch (&(&b)->s, 2, 5);
  struct n1 *pa = &a; struct n2 *pb = &b; union n4 *pc = &c; struct n8 *pd = &d;
  r += __atomic_exchange_n (&pa->c, 3, 5); s += __sync_fetch_and_or (&pb->s, 64);
  int i = __atomic_fetch_add (&pc->i, 2, 5); long l = __atomic_sub_fetch (&pd->in.l, 1, 5);
  short want = 65; _Bool ok = __atomic_compare_exchange_n (&pb->s, &want, 9, 0, 5, 5);
  __atomic_store_n (&pa->c, -7, 5);
  printf ("atomics %d %d %d %ld %d | %d %ld %d %ld %lx %d\n", r, s, i, l, ok, a.c, a.p, b.s, b.p, c.p, d.p);
}

int main (void) {
#define RUN(n, S, at) run_##n ();
  WAYS (RUN)
  atomics ();
  return 0;
}
