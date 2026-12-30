/* object-static-swapped.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
int noon(unsigned); unsigned long shadow(unsigned long, int); long struck(int);
int main(void) {
  static const unsigned minutes[] = { 720, 0x08070000, 719, 0xd0020000, 0 };
  for (int k = 0; k < 5; k++) printf("%d ", noon(minutes[k]));
  printf("\n");
  for (int k = 0; k < 9; k++) printf("%lx%c", shadow(1000003UL * k, k), k % 3 < 2 ? ' ' : '\n');
  struck(3); struck(-1);
  printf("%ld\n", struck(0));
  return 0;
}
