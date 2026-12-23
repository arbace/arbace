/* Compound literals of static storage in a function (C23's `(static T){..}`), beside c-static-literal.c's: two in one function
   beside a block static (the review of c2r-left-3's probe, rv3-cl.c: gcc 6 7 8), one holding pointers to others, the same address
   at every call, an array's too, and an automatic one beside them, new each time (doc/core/SPEC.md §15.26). gcc and ci:
   6 7 8 / 21303 31506 / 1 1 1 / 2 / 223 226 246 / 6 6 / 2 3. Control static-literal-auto (both raisers). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct n { int v; int *p; struct n *next; };
/* two literals in one function beside a block static (rv3-cl.c): gcc 6 7 8 */
static int f(void) { int *p = &(static int){5}; int *q = &(static int){6}; static int n = 0; (*p)++; n++; return *p + *q - 6 + n - n; }
/* a static literal holding a pointer to another, counting across calls */
static int chain(void)
{
  struct n *a = &(static struct n){1, &(static int){10}, &(static struct n){100, 0, 0}};
  a->v++; (*a->p) += 2; a->next->v += 3;
  return a->v * 10000 + *a->p * 100 + a->next->v;
}
/* the same address at every call, an array's too */
static int *addr(void) { return &(static int){0}; }
static int *row(void) { return (static int[]){1, 2, 3}; }
static int rows(int i) { int *r = row(); r[i] *= 2; return r[0] * 100 + r[1] * 10 + r[2]; }
/* an automatic literal beside, new each time */
static int fresh(void) { int *p = &(int){5}; return ++*p; }
/* the frame with room for one more int between c and l: static-literal-auto puts the literal there in cgo */
static int cstep(char *p) { return ++*p; }
static int lstep(long *p) { return ++*p; }
static int gap(void) { char c = 1; long l = 2; int r = cstep(&c) + lstep(&l) - 5; int *p = &(static int){1}; return r + ++*p; }
int main(void)
{
  int a = f(), b = f(); printf("%d %d %d\n", a, b, f());
  a = chain(); b = chain(); printf("%d %d\n", a, b);
  printf("%d %d %d\n", addr() == addr(), row() == row(), addr() != row());
  ++*addr(); ++*addr(); printf("%d\n", *addr());
  a = rows(0); b = rows(2); printf("%d %d %d\n", a, b, rows(1));
  a = fresh(); printf("%d %d\n", a, fresh());
  a = gap(); printf("%d %d\n", a, gap());
  return 0;
}
