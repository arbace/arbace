/* Our own writing. */
#include <stdio.h>
typedef unsigned long u64; typedef unsigned u32;
u32 purls(u64, u32), felted(u32, int); int slipped(const u64 *, int), gauge(u32, u32, int); u64 turned(u64, int), mended(u64, int);
int main(void) {
  u64 rows[8]; for (int i = 0; i < 8; i++) rows[i] = 0x9e3779b97f4a7c15ul << (i * 7);
  for (int n = 0; n < 9; n++) printf("%u %d %lx %x %d %lx\n", purls(0x123456789abcdefu + n, n), slipped(rows, n), turned(n * 99991ul, n), felted(0xcafe01u * n, n), gauge(n * 1234567u, n * 89u, n), mended(6ul + n, n));
  return 0;
}
