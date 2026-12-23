// cgo's reference rungs (doc/core/SPEC.md §15.7.3): a pointer loaded on the way to the object given (&p->next->v, &p->a->b), the
// form cfacts read as a member of *p (its re-check, 2026-12-22). cgo prints a Go pointer only to a Go variable, so such an
// argument, an object in crt's memory, declines the parameter whatever cfacts answers (ref-address); a parameter given a local
// alone is printed only where it reads no member through a loaded pointer: n->next->v, one operation of two steps, leaves its
// function machine (it had printed n.v: getnv), and so does its kin, an arrow then a dot into an embedded structure (getin),
// a step into an array member indexed (getai), the chain as a store's place (setnv) and under & (bumpnext); getv's n->v prints.
#include <stdio.h>

struct node { struct node *next; int v; };
struct pair { struct node *a; int k; };
struct in { int b; };
struct out { struct in *a; };
static struct in gi = { 1 };

// cfacts' re-check's form: the first argument names gi.b through a pointer loaded on the way, the second gi.b itself (C: 5)
static int f(const int *x, int *y) { *y = 5; return *x; }

static void set(int *o, int x) { *o = x; }
static void addto(int *o, int d) { *o += d; }
static int getnv(const struct node *n) { return n->next->v * 10 + n->v; }
static void swapv(int *x, int *y) { int t = *x; *x = *y; *y = t; }
struct in2 { int b, c; };
struct node2 { struct node2 *next; struct in2 in; };
struct arrn { struct arrn *next; int a[3]; };
static int getin(const struct node2 *n) { return n->next->in.c * 10 + n->in.b; }
static int getai(const struct arrn *n, int i) { return n->next->a[i] * 10 + n->a[i]; }
static void setnv(struct node *n, int x) { n->next->v = x; }
static void bumpnext(struct node *n) { addto(&n->next->v, 3); }
static int getv(const struct node *n) { return n->v; }

int main(void) {
  struct node c = { 0, 3 }, b = { &c, 2 }, a = { &b, 1 }, d = { &c, 9 };
  struct node *p = &a;
  struct pair pr = { &b, 4 };
  set(&p->next->v, 20);
  addto(&p->next->next->v, 5);
  swapv(&pr.a->next->v, &pr.a->v);
  struct out o = { &gi }, *po = &o;
  int fv = f(&po->a->b, &gi.b);
  struct node e = { 0, 30 }, d3 = { &e, 31 }, d4 = { &e, 32 }, d5 = { 0, 33 };
  struct node2 x2 = { 0, { 4, 5 } }, n2 = { &x2, { 6, 7 } };
  struct arrn x3 = { 0, { 1, 2, 3 } }, n3 = { &x3, { 7, 8, 9 } };
  setnv(&d3, 40);
  bumpnext(&d4);
  int gi2 = getin(&n2), ga = getai(&n3, 2), gv = getv(&d5);
  int loc = 1;
  set(&loc, 7);
  addto(&loc, 2);
  for (struct node *q = &a; q; q = q->next) printf("%d ", q->v);
  printf("%d %d %d %d\n", loc, getnv(&d), fv, gi.b);
  printf("%d %d %d %d %d\n", e.v, gi2, ga, gv, d3.v + d4.v);
  return 0;
}
