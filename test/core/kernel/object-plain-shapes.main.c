/* object-plain-shapes.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int once(int), consts(int), typed(int), chain(int), again(int), nested(int); extern int steps;
int main(void) {
  for (int i = 0; i < 8; i++) printf("%d %d %d %d %d %d %d\n", once(i), consts(i), typed(i), chain(i), again(i), nested(i), steps);
  return 0;
}
