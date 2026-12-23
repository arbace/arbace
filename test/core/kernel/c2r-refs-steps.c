// A chain through a parameter, `n->next->v`, is ONE place.arrow of two steps: every step is printed, not its last alone
// (SPEC.md §15.7.2; mutant last-step). By arrow, then by dot, then an index; each read, stored to and under `&`; last a ring.
// c2r-ref: getnv.n ref
// c2r-ref: getin.n ref
// c2r-ref: geta.n ref
// c2r-ref: far.n ref
// c2r-ref: up.n ref
// c2r-ref: setnv.n ref
// c2r-ref: setin.n ref
// c2r-ref: seta.n ref
// c2r-ref: pv.n ref
// c2r-ref: py.n ref
// c2r-ref: pa.n ref
// c2r-ref: ring.n - borrow address-kept
#include <stdio.h>
struct at { int x, y; };
struct node { long v; struct at in; int a[3]; struct node *next; union { int i; struct node *up; }; };
static long getnv(struct node *n) { return n->next->v * 10 + n->v; }
static int getin(struct node *n) { return n->next->in.y * 10 + n->in.y; }
static int geta(struct node *n, int i) { return n->next->a[i] * 10 + n->a[i]; }
static long far(const struct node *n) { return n->next->next->next->v * 10 + n->next->next->a[1]; }
static long up(const struct node *n) { return n->up->next->v * 10 + n->up->v; }
static void setnv(struct node *n, long k) { n->next->v = k; n->next->v += n->v; }
static void setin(struct node *n, int k) { n->next->in.y = k; n->next->in.x += n->in.x; }
static void seta(struct node *n, int i, int k) { n->next->a[i] = k; n->next->a[i + 1]++; }
static long *pv(struct node *n) { return &n->next->v; }
static int *py(struct node *n) { return &n->next->in.y; }
static int *pa(struct node *n, int i) { return &n->next->a[i]; }
static long ring(struct node *n, long k) { long t = n->v; n->next->v = k; return t * 100 + n->v; }
#define SHOW(o) printf("%ld %d %d %d %d %d\n", o.v, o.in.x, o.in.y, o.a[0], o.a[1], o.a[2])
static long rung(void) { struct node r = {9, {1, 2}, {3, 4, 5}, 0, {0}}; r.next = &r; return ring(&r, 8); }
int main(void) {
  struct node c = {3, {31, 32}, {33, 34, 35}, 0, {0}}, b = {20, {21, 22}, {23, 24, 25}, &c, {0}}, d = {4, {41, 42}, {43, 44, 45}, 0, {0}};
  // a head for the reads, the stores and the addresses each: one group's parameters declined leave the others references
  struct node a = {9, {11, 12}, {13, 14, 15}, &b, {0}}, s = a, p = a;
  c.next = &d; a.up = &b;
  printf("%ld %d %d %ld %ld\n", getnv(&a), getin(&a), geta(&a, 1), far(&a), up(&a));
  setnv(&s, 100); setin(&s, 200); seta(&s, 1, 300);
  SHOW(s); SHOW(b); SHOW(c);
  *pv(&p) += 1; *py(&p) += 2; *pa(&p, 2) += 3;
  SHOW(p); SHOW(b); SHOW(c);
  printf("%ld\n", rung());
  return 0;
}
