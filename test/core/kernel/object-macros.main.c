/* object-macros.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
void trace(int v) { printf(" %d", v); }
int settings = 41;
int given(int), first_over(int, int), tries(int, int), try_lock(int *), flagged(int, int), configured(void), configure(int);
unsigned long room(unsigned long), pick(int);
unsigned mask(int), low(int);
int main(void) {
  int lock = 0;
  for (int i = 0; i < 7; i++) printf(" = %d\n", given(i));
  for (int i = 0; i < 6; i++) printf("%d ", first_over(i, 2));
  printf(" = %d\n", tries(2, 9));
  printf(" = %d\n", tries(5, 3));
  printf(" = %d\n", tries(3, 4));
  printf("%d %d\n", try_lock(&lock), try_lock(&lock));
  for (int a = 0; a < 9; a++) printf("%d ", flagged(a, a & 3));
  printf("\n%d %d\n", configured(), configure(1));
  printf("%lu %lu %lu %lu\n", room(3), pick(0), pick(1), pick(10));
  printf("%u %u %u %u\n", mask(0), mask(1), low(0), low(1));
  return 0;
}
