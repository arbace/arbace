// cgo's reference rungs (doc/core/SPEC.md §15.7.3): the rounds' order. g reads a chain through its printed parameter (machine,
// so declined); f, whose own parameter is printable, is left machine in the first round only by its call of g, and is printed
// again (f.p); h is called by main beside f (the review rv-refs-go-2's rv-order.c, L1).
#include <stdio.h>
struct node { struct node *next; int v; };
static int g(const struct node *n) { return n->next->v; }
static int f(const struct node *p) { struct node loc = { p->next, 1 }; return p->v * 100 + g(&loc); }
static int h(const struct node *q) { return q->v + 1; }
int main(void) {
  struct node z = { 0, 5 }, a = { &z, 7 }, b = { 0, 9 };
  printf("%d %d\n", f(&a), h(&b));
  return 0;
}
