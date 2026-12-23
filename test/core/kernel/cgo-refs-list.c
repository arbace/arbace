// cgo's reference rungs (doc/core/SPEC.md §15.7.2): a pointer loaded on the way to the object given (&p->next->v, &p->a->b), the
// form cfacts read as a member of *p (its re-check, 2026-12-22). cgo prints a Go pointer only to a Go variable, so such an
// argument, an object in crt's memory, declines the parameter whatever cfacts answers (ref-address); a parameter given a local
// alone (getnv's) is printed, and what it reads through a loaded pointer stays crt's.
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

int main(void) {
  struct node c = { 0, 3 }, b = { &c, 2 }, a = { &b, 1 }, d = { &c, 9 };
  struct node *p = &a;
  struct pair pr = { &b, 4 };
  set(&p->next->v, 20);
  addto(&p->next->next->v, 5);
  swapv(&pr.a->next->v, &pr.a->v);
  struct out o = { &gi }, *po = &o;
  int fv = f(&po->a->b, &gi.b);
  int loc = 1;
  set(&loc, 7);
  addto(&loc, 2);
  for (struct node *q = &a; q; q = q->next) printf("%d ", q->v);
  printf("%d %d %d %d\n", loc, getnv(&d), fv, gi.b);
  return 0;
}
