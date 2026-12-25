/* ci-run verdict: exit 0. The order of a declarator's variable sizes: an array's elements' before its own (c-order-rest-1224, doc/c/SPEC.md §13.3).
   gcc 15.2's lines, -O0 and -O2 alike. */
#include <stdio.h>
static int g; static int f (int k) { g = g * 10 + k; return k; }
static void say (void) { printf ("%d\n", g); g = 0; }
static void p1 (int n, int a[f (2)][f (3)][f (4)]) { say (); }
static void p2 (int a[f (2)][f (3)], int b[f (4)][f (5)]) { say (); }
static void p3 (int (*(*a)[f (2)])[f (3)]) { say (); }
int main (void) {
  int a[f (2)][f (3)][f (4)]; say ();
  int b[f (2)][3][f (4)]; say ();
  int *c[f (2)]; int (*d[f (2)])[f (3)]; say ();
  int (*(*e)[f (2)])[f (3)]; say ();
  int h[f (2)][f (3)], i[f (4)][f (5)]; say ();
  typedef int T[f (2)][f (3)]; T k[f (4)][f (5)]; say ();
  (void) sizeof (int[f (2)][f (3)]); say ();
  (void) sizeof (int (*[f (2)])[f (3)]); say ();
  (void) (int (*)[f (2)][f (3)]) 0; say ();
  typeof (int[f (2)][f (3)]) l; say ();
  typeof (int[f (2)]) m[f (3)], o[f (4)]; say ();
  typeof (*(f (2), a)) *pa, *pb; say (); typeof (int[f (2)]) *pc, *pd; pc = pd = 0; printf ("%d %d\n", (int) sizeof *pd, (int) sizeof *pb);
  struct s { int q[f (2)][f (3)]; int r[f (4)]; } s; say ();
  (void) sizeof (struct { int q[f (2)][f (3)]; int r[f (4)]; }); say ();
  p1 (1, 0); p2 (0, 0); p3 (0);
  void *q = (int (*)[f (2)][f (3)]) (f (4), 0); say ();
  int u[f (2)][f (3)] = {}; say ();
  __auto_type y = (int (*)[f (2)][f (3)]) 0; say ();
  const int v[f (2)][f (3)]; say ();
  int j[({ f (2); 1; })][f (3)]; say ();
  /* typeof of an expression is evaluated for each declarator, of a type once */
  { typeof (*(f (2), a)) x; say (); }
  { typeof (*(f (2), a)) *x; say (); }
  { typeof (*(f (2), a)) *x, *y; say (); }
  { typeof ((f (2), a)) x; say (); }
  { typeof ((f (2), a)) x, y, z; say (); }
  { typeof (a[f (1)]) x; say (); }
  { typeof (a[f (1)]) x, y, z[f (4)]; say (); }
  { typeof (&a[f (1)]) x, y; say (); }
  { typeof (&a[f (1)]) x[f (4)]; say (); }
  { typeof (*&a[f (1)]) x; say (); }
  { typeof (*(f (2), &a[0])) x; say (); }
  { typeof (*(a + f (1))) x; say (); }
  { typeof (*(&a[0] + f (1))) x; say (); }
  (void) sizeof (*(f (2), a)); say ();
  { typeof (int[f (2)]) x, *y, z[f (4)]; say (); }
}
