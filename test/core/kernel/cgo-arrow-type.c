/* The address of a member at its object's own address (&u->cl.l, &n->a.l), then an arrow from it, taken plain (c-real-1223), a
   program of bin/core-kernel cgo-sample: each run must equal ci's. The pointer is the member's, not the object's: where both
   have a member of the name, the raiser took the object's (a silent wrong load, found in Lua 5.4.4's clLvalue(o)->p, whose
   union GCUnion has a p of its own). The raiser's fault operand-type breaks it (cgo-controls). gcc 15.2.0, -O0 and -O2: the lines
   below. */
#include <stdarg.h>
#include <stdio.h>

struct P { long next; unsigned char tt, va; int size; };
struct L { long next; unsigned char tt; struct P *p; };
struct C { long next; unsigned char tt; long k; int (*f)(int); };
union U { struct C c; struct { struct C c; struct P *p; } q; union { struct C c; struct L l; } cl; struct { long a, b, d; struct P *p; }; };
struct V { union { union U *gc; double n; } value; unsigned char tt; };
struct N { struct { struct L l; } a; struct P *p; };

#define CLOSURE(o) ((void)0, &(((union U *)(o)->value.gc)->cl.l))

static int va(struct V *o) { return CLOSURE(o)->p->va * 10 + CLOSURE(o)->p->size; }
static int nest(struct N *n) { return (&n->a.l)->p->size * 100 + (&n->a.l)->p->tt * 10 + n->p->tt; }
static int elem(struct N (*n)[2]) { return (&(*n)[1].a.l)->p->size * 100 + (&(*n)->a.l)->p->tt; }
static struct P *self(struct N *n) { return (*&n->a.l).p; }
static void set(struct N *n, struct P *p) { (&n->a.l)->p = p; (&n->a.l)->p->size++; }

/* a va_list, a structure's first member of a structure's first member */
struct W { struct { va_list ap; int p; } in; long p; };
static int sum(int n, ...) {
  struct W v, *w = &v; int t = 0;
  va_start(w->in.ap, n);
  while (n-- > 0) t = t * 10 + va_arg(w->in.ap, int);
  va_end(w->in.ap);
  return t;
}

int main(void) {
  struct P one = {0, 1, 2, 3}, two = {0, 4, 5, 6};
  union U u = {.cl.l = {0, 7, &one}};
  u.p = &two;
  struct V v = {{&u}, 0};
  struct N n[2] = {{{{0, 0, &one}}, &two}, {{{0, 0, &two}}, &one}};
  printf("%d %d %d %d\n", va(&v), nest(n), elem(&n), self(n)->va);
  set(n, &two);
  printf("%d %d %d\n", one.size, two.size, nest(n));
  printf("%d\n", sum(8, 1, 2, 3, 4, 5, 6, 7, 8));
  return 0;
}
