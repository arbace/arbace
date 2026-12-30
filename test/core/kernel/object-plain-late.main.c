/* object-plain-late.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int plain(int), branch(int), looped(int), address(int), inner(int), own(int), over(int), whole(int), dated(int); struct pair { int a, b; }; int member(struct pair *), asks(struct pair *);
int main(void) {
  for (int i = 0; i < 9; i++) printf("%d %d %d %d %d %d %d %d %d\n", plain(i), branch(i), looped(i), address(i), inner(i), own(i), over(i), whole(i), dated(i));
  struct pair p = { 6, 1 };
  printf("%d %d %d %d\n", member(&p), p.b, asks(&p), asks(0));
  return 0;
}
