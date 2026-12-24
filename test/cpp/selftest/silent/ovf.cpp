#include <stdio.h>
int main() {
  int r; unsigned u; long long q;
  int a = __builtin_add_overflow(2147483647, 1, &r);
  int b = __builtin_mul_overflow(65536u, 65536u, &u);
  int c = __builtin_sub_overflow(0, 1, &u);
  int d = __builtin_add_overflow(1, 2, &q);
  printf("%d %d %d %u %d %d %lld\n", a, r, b, u, c, d, q);
  return 0;
}
