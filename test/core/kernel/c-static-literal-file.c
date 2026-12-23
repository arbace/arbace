/* Compound literals at file scope (C23 6.5.2.5p5): each of static storage, one object set before the program starts, a static's
   initializer taking its address (doc/core/SPEC.md §15.26). c2r refused them ("a compound literal outside a block"); it prints each
   as the module's static c2r_literal_OBJECT. cgo reads ci's objects. gcc and ci: 2 3 12 6 / 7 41 10 9 / 3 4 1. Controls
   literal-shared, literal-zero (c2r's). Arbace's own, EPL-1.0. */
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
static int bump(void) { return ++p->a; }
int main(void)
{
  p->a++; ap[1] += 10; (*pp)->a++; ++*pq->q; ++*one;
  printf("%d %d %d %d\n", p->a, *p->q, ap[1], (*pp)->a);
  printf("%d %d %d %d\n", pq->a, *pq->q, *one, *two);
  int b = bump(); printf("%d %d %d\n", b, bump(), one != two);
  return 0;
}
