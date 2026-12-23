/* Compound literals at file scope (C23 6.5.2.5p5): each of static storage, one object set before the program starts, a static's
   initializer taking its address (doc/core/SPEC.md §15.26). c2r refused them ("a compound literal outside a block"); it prints each
   as the module's static c2r_literal_OBJECT. cgo reads ci's objects. A constant address moved by a constant (`(int[]){..} + 1`,
   `a3 + 1`) is an address constant too (C23 6.6p9): c2r refused it, "not constant". gcc and ci: 2 3 12 6 / 7 41 10 9 / 3 4 1 /
   21 30 10 2 3 1. Controls literal-shared, literal-zero, caddr-offset (c2r's). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct s { int a; int *q; };
static int v = 3;
static struct s *p = &(struct s){1, &v};
int *ap = (int[]){1, 2, 3};
/* nested: a literal holding a pointer to another, a pointer to a pointer literal */
static struct s *pq = &(struct s){7, &(int){40}};
static struct s **pp = &(struct s *){&(struct s){5, 0}};
/* two literals of one value: two objects */
static int *one = &(int){9}, *two = &(int){9};
/* an address constant moved by a constant (C23 6.6p9), a literal's and a named array's */
static int *rp = (int[]){10, 20, 30} + 1;
static int a3[3] = {1, 2, 3};
static int *ap3 = a3 + 1, *bp3 = a3 + 3 - 1;
static int bump(void) { return ++p->a; }
int main(void)
{
  p->a++; ap[1] += 10; (*pp)->a++; ++*pq->q; ++*one;
  printf("%d %d %d %d\n", p->a, *p->q, ap[1], (*pp)->a);
  printf("%d %d %d %d\n", pq->a, *pq->q, *one, *two);
  int b = bump(); printf("%d %d %d\n", b, bump(), one != two);
  ++*rp; printf("%d %d %d %d %d %d\n", *rp, rp[1], rp[-1], *ap3, *bp3, (int)(bp3 - ap3));
  return 0;
}
