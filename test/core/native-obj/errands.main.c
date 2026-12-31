/* Our own writing (common-type-1231): errands.c's other side */
#include <stdio.h>
typedef unsigned long u64;
u64 sum (u64, u64 *), other (u64, u64 *), after (u64 *), handed (u64 *), *place (u64 *), asked (u64 *);
int main (void) {
  u64 x[3] = { 7, 3, 90 };
  for (int i = 0; i < 4; i++) {
    u64 a = sum (i, x), b = other (i, x), c = after (x), d = handed (x), e = place (x) - x, f = asked (x);
    printf ("%lu %lu %lu %lu %lu %lu: %lu %lu %lu\n", a, b, c, d, e, f, x[0], x[1], x[2]);
  }
  return 0;
}
