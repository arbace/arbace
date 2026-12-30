/* object-static-folded.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern unsigned seal; extern long ounces[2]; extern _Bool full, over; extern unsigned char low;
unsigned long mark_of(unsigned), sum_of(unsigned);
int main(void) {
  for (unsigned i = 0; i < 4; i++) printf("%lx %lx\n", mark_of(i), sum_of(i));
  printf("%x %ld %ld %d %d %x\n", seal, ounces[0], ounces[1], full, over, low);
  return 0;
}
