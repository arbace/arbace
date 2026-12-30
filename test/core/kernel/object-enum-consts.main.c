#include <stdio.h>
unsigned long drop(unsigned long, int), drop_small(unsigned long), neg(void), shl(int); int below(int), below_small(int), act(int), sizes(void);
int main(void) {
  printf("%lx %lx %lx\n", drop(~0ul, 1), drop(~0ul, 0), drop_small(~0ul));
  printf("%d %d %d %d\n", below(-1), below(1), below_small(-1), below_small(1));
  printf("%d %d %d %d %lx %lx\n", act(-1), act(-2), act(0), sizes(), neg(), shl(33));
  return 0;
}
