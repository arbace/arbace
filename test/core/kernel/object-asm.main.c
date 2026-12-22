/* object-asm.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct cell { long pad; int count; };
int bits_of(unsigned);
int locked(struct cell *, int, int);
int size_class(int);
int take(struct cell *, int);
int added_twice(struct cell *, int);
int fetch(struct cell *);
int top(struct cell *);
int swap_in(struct cell *, int);
int size_small(int);
int main(void) {
  struct cell c = { 9, 40 };
  printf("%d %d\n", bits_of(0xf0f1u), bits_of(0));
  printf("%d\n", locked(&c, 2, 3));
  printf("%d\n", locked(&c, 5, 1));
  printf("%ld %d\n", c.pad, c.count);
  printf("%d\n", size_class(80));
  printf("%d %d\n", take(&c, 77), c.count);
  printf("%d\n", added_twice(&c, 3));
  printf("%d\n", c.count);
  printf("%d %x\n", fetch(&c), top(&c));
  printf("%d\n", swap_in(&c, 9));
  printf("%d\n", c.count);
  printf("%d %d\n", size_small(5), size_small(9));
  return 0;
}
