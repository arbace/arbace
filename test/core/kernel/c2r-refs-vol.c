// A volatile access through a parameter stays one: neither a volatile target nor a member read or written as volatile becomes a
// plain access through a reference (SPEC.md §15.7.2).
// c2r-ref: poll.p - declined an object holding a volatile one
// c2r-ref: twice.d - declined an object holding a volatile one
// c2r-ref: both.a - declined an object holding a volatile one
// c2r-ref: plain.d - declined an object holding a volatile one
// c2r-ref: other.p ref-mut
#include <stdio.h>
struct dev { volatile int reg; int n; };
static int poll(volatile int *p) { *p = 1; *p = 2; return *p; }
static int twice(struct dev *d) { d->reg = 1; d->reg = 2; d->n++; return d->reg + d->reg; }
static int both(struct dev *a, const struct dev *b) { int r = b->reg; a->n = b->n + 1; return r + b->n; }
static void plain(struct dev *d) { d->n += 4; }
struct pdev { volatile int *reg; int n; };
static int other(struct pdev *p) { *p->reg = 6; p->n++; return *p->reg + p->n; }
int main(void) {
  volatile int v = 0;
  struct dev d = {0, 1}, e = {3, 5}, f = {7, 0};
  plain(&f);
  printf("%d %d %d\n", poll(&v), twice(&d), poll(&d.reg));
  struct pdev o = {&v, 1};
  printf("%d %d %d %d\n", both(&e, &e), d.n, f.n, other(&o));
  return 0;
}
