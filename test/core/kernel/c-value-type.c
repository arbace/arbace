/* A value has its operation's type, not its operand's (c-real-1223): `!p + q`, where !p kept p's type and was taken for the
   pointer stepped (cgo: Go that does not type-check); a pointer through `?:`, `?:` without a middle, an assignment, a comma, a
   statement expression that ends in a variable (c2r: refused by name, an arrow of no pointer), a cast through void * and long,
   each then followed by `->`; `!` of each width under an operator. A program of bin/core-kernel cgo-sample (its fault
   operand-type breaks it) and c2r-sample (C2R_FAULT stmt-expr-arrow refuses it again). gcc 15.2.0, -O0 and -O2: the lines below.
   c2r-run: equal */
#include <stdio.h>
struct S { long a; int b; struct S *n; }; struct O { struct S s; struct S *n; int b; };
static int f1 (struct S *p, char *q) { return *(!p + q) + (!p)["xyz"] + *(q + !!p); }
static int f2 (int c, struct O *o) { return (c ? NULL : &o->s)->n->b + (c ? NULL : (struct S *) o)[c].b; }
static struct S *f3 (int c, struct O *o) { return c ? (void *) &o->s : (struct S *) o; }
static int f4 (int c, struct O *o) { return (c ? (void *) o : &o->s) == &o->s; }
static int f5 (struct O *o) { return (&o->s ?: (struct S *) 0)->n->b; }
static int f6 (struct O *o) { struct S *t; return (t = &o->s)->n->b + (t += 0)->n->b + (*&t)->n->b; }
static int f7 (struct O *o) { return ({ struct S *t = &o->s; t; })->n->b + (0, o->n, &o->s)->n->b; }
static int f8 (struct O *o) { return ((struct S *) (char *) o)->n->b + ((struct S *) (void *) &o->s)->n->b + ((struct S *) (long) o)->n->b; }
static long f9 (unsigned char x, long long y, float z) { return -!x + ~!y + (!z << 3) + sizeof (!y) + (!x - 2 < 0) + (!y - 2 < 0) * 10; }
static double g1 (unsigned u, int c) { return (c ? u : -1) + (c ? 1 : 2u) - 0.5; }
static int g2 (unsigned long u) { return !u - 3 > 0 ? 100 : 200; }

int main (void) {
  struct S i = {1, 2, 0}, j = {3, 40, 0}; struct O o = {{5, 6, &i}, &j, 700}; o.s.n = &i; char q[] = "abc";
  printf ("%d %d %d %d %d %d %d\n", f1 (&i, q), f1 (0, q), f2 (0, &o), f3 (1, &o)->n->b, f3 (0, &o)->n->b, f4 (1, &o), f4 (0, &o));
  printf ("%d %d %d %d\n", f5 (&o), f6 (&o), f7 (&o), f8 (&o));
  printf ("%ld %ld %g %g %d %d\n", f9 (0, 0, 0), f9 (1, 2, 3), g1 (7, 1), g1 (7, 0), g2 (0), g2 (9));
  printf ("%d %d %s\n", !i.a, !o.n, !o.n ? "n" : "y");
  return 0;
}
