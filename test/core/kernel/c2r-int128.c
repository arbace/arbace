/* K2's c2r, the 128-bit integers Rust has (queue 799, doc/core/SPEC.md §15.3): __int128 and unsigned __int128 as i128 and
   u128, and gcc's overflow builtins storing into one: the exact result of operands of 64 bits or less in i128 (u128 for two
   unsigned 64-bit factors), its overflow a negative value into unsigned __int128, a value above __int128's maximum into
   __int128, none in its own type (pr84169's shape: an unsigned char times -16 into unsigned __int128); their arithmetic,
   shifts, division and conversions beside them. Arbace's own, EPL-1.0. */
#include <stdio.h>

typedef unsigned __int128 u128;
typedef __int128 i128;

static void put(const char *s, u128 v) {
  printf("%s %llx %016llx\n", s, (unsigned long long) (v >> 64), (unsigned long long) v);
}

int main(void) {
  u128 h = 4;
  int o1 = __builtin_mul_overflow((unsigned char) h, -16, &h);
  put("h", h);
  i128 s;
  int o2 = __builtin_mul_overflow(-3LL, 0x7fffffffffffffffLL, &s);
  put("s", (u128) s);
  u128 u;
  int o3 = __builtin_mul_overflow(0xffffffffffffffffULL, 0xffffffffffffffffULL, &u);
  put("u", u);
  i128 t;
  int o4 = __builtin_mul_overflow(0xffffffffffffffffULL, 0xffffffffffffffffULL, &t);
  put("t", (u128) t);
  i128 a;
  int o5 = __builtin_add_overflow(0x7fffffffffffffffLL, 1, &a);
  u128 b;
  int o6 = __builtin_sub_overflow(1u, 2u, &b);
  put("b", b);
  printf("o %d %d %d %d %d %d\n", o1, o2, o3, o4, o5, o6);
  i128 x = (i128) 0x123456789abcdefLL * 0x1000000000LL - 77;
  u128 y = (u128) x * 3 + ((u128) 1 << 100);
  put("x", (u128) x);
  put("y", y);
  put("q", y / 7);
  put("r", y % 1000003);
  put("n", (u128) (-x / 5));
  put("sh", (y >> 37) ^ (u128) (x << 3));
  printf("d %.1f %d\n", (double) (x >> 20), (int) (y > (u128) x));
  return 0;
}
