/* Our own writing: leading.c's other side. */
#include <stdio.h>
static long all; void tally(int n) { all += n; } int empty_front(unsigned long), empty_back(unsigned long), half(unsigned);
int main(void) {
  unsigned long v[] = { 0, 1, 40, 1ul << 63, 0xf0f000ul, ~0ul };
  for (int i = 0; i < 6; i++) printf("%d %d %d ", empty_front(v[i]), empty_back(v[i]), half((unsigned) v[i]));
  printf("%ld\n", all); return 0;
}
