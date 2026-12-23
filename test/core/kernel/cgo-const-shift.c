/* A shift of a constant by a constant, folded as C's type wraps it: Go refuses `uint32(2653923498) << 5` and
   `uint64(int64(-3) >> 41)` as constants out of range (core-diff-1223, SPEC §50). */
#include <stdio.h>
static unsigned long id(unsigned long x) { return x; }

int main(void) {
  int n = 5;
  printf("%lx %lx %lx\n", id(-3l >> 41), id(2653923498u << n / 1 << 0), id((2653923498u << 5) - 1));
  printf("%lx %lx %lx\n", id(18446744073709551514ul << 3), id(5 - (16303157438338409578ul << 6)), id(-6 >> 9));
  printf("%d %u %lx\n", (signed char)(~(13 << 3) ^ 8175ul), (unsigned)(-1 >> 6), id(16303157438338409578ul >> 63));
  return 0;
}
