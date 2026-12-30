/* object-static-again.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
int turned(unsigned); long wound(long);
int main(void) {
  for (unsigned i = 0; i < 6; i++) printf("%d ", turned(i));
  for (int i = 0; i < 5; i++) printf("%ld ", wound(i * 3));
  printf("\n");
  return 0;
}
