/* object-asm.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct cell { long pad; int count; };
int bits_of(unsigned);
int locked(struct cell *, int, int);
unsigned turn_five(unsigned), turn(unsigned, int);
int round_up(struct cell *, int);
int added_twice(struct cell *, int);
int negated(const volatile struct cell *);
int top(struct cell *);
int ones_in(struct cell *);
int main(void) {
  struct cell c = { 9, 40 };
  printf("%d %d\n", bits_of(0xf0f1u), bits_of(0));
  printf("%d\n", locked(&c, 2, 3));
  printf("%d\n", locked(&c, 5, 1));
  printf("%ld %d\n", c.pad, c.count);
  printf("%x\n", turn_five(0x90000001u));
  printf("%d\n", round_up(&c, 32));
  printf("%d\n", c.count);
  printf("%d\n", added_twice(&c, 3));
  printf("%d\n", c.count);
  printf("%d %x\n", negated(&c), top(&c));
  printf("%d\n", ones_in(&c));
  printf("%x %x\n", turn(0x80000001u, 4), turn(6, 31));
  return 0;
}
