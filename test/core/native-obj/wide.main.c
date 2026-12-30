/* Our own writing. */
#include <stdio.h>
typedef unsigned long long u64;
u64 high(u64, u64); int product(u64, unsigned, u64 *); int sum(long, long, long *); u64 scaled(u64, unsigned, unsigned); long mixed(long, long); int digits(const char *);
int main(void) {
  u64 v[] = { 0, 1, 10, 0xffffffffull, 0x100000001ull, 0x1999999999999999ull, 0x199999999999999aull, 0x7fffffffffffffffull, ~0ull };
  for (int i = 0; i < 9; i++) for (int j = 0; j < 9; j++) {
    u64 p = 77; long s = 78; int a = product(v[i], (unsigned)v[j], &p), b = sum((long)v[i], (long)v[j], &s);
    printf("%llx %d %llx %d %lx %llx %lx\n", high(v[i], v[j]), a, p, b, s, scaled(v[i], (unsigned)v[j], (unsigned)(i * 7 + j)), mixed((long)v[i], (long)v[j]));
  }
  printf("%d %d %d\n", digits("4071/2"), digits("55"), digits(":"));
  return 0;
}
