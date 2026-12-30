/* object-plain-names.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int state(int), run(int), hooked(int), turn(int), kept(int), alone(int), lent(int); void set_hook(int);
int main(void) {
  for (int i = 0; i < 6; i++) { set_hook(i & 3); printf("%d %d %d\n", state(i), run(i), hooked(i)); }
  for (int i = 0; i < 4; i++) printf("%d %d %d %d ", turn(i), kept(i), alone(i), lent(i));
  printf("\n");
  return 0;
}
