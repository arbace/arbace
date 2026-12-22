/* object-asm.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct cell { long pad; int count; };
int bits_of(unsigned);
int locked(struct cell *, int, int);
int main(void) {
  struct cell c = { 9, 40 };
  printf("%d %d\n", bits_of(0xf0f1u), bits_of(0));
  printf("%d\n", locked(&c, 2, 3));
  printf("%d\n", locked(&c, 5, 1));
  printf("%ld %d\n", c.pad, c.count);
  return 0;
}
