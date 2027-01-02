/* Our own writing: the caller of hosted-limbs.c. */
#include <stdio.h>
typedef unsigned long long u64; typedef long long s64; typedef unsigned __int128 u128; typedef __int128 s128;
void times(u64 *, const u64 *, const u64 *), columns(u128 *, const u64 *, const u64 *); u128 whole(u128, u128), lefts(u128), rights(u128), by_count(u128, int); s128 whole_signed(s128, s128), rights_signed(s128), by_count_signed(s128, int), mixed(s64, u64, int);
void gathered(u64 *, const u128 *); u64 in_part(u128, u128), handed(u128, u128), from_end(u64, int), kept_apart(u64), reckoned(u128); void bump(u128 *p) { *p = *p * 3 + 1; }
u64 carried(u64 *, const u64 *, u64); int order(u128, u128, s128, s128);
static void show(u128 x) { printf("%016llx%016llx ", (u64) (x >> 64), (u64) x); }
int main(void) {
  static const u64 a[6] = {~0ull, 0x0123456789abcdefull, 1ull << 63, 3, ~0ull - 5, 0xfedcba9876543210ull}, b[4] = {~0ull, ~0ull, 0x8000000000000001ull, 0xdeadbeefull}; u64 r[8]; u128 c[4];
  times(r, a, b); for (int i = 0; i < 8; i++) printf("%llx ", r[i]); puts("");
  columns(c, a, b); for (int i = 0; i < 4; i++) show(c[i]); puts("");
  u128 x = (u128) a[1] << 64 | a[5], y = (u128) b[2] << 64 | a[4];
  show(whole(x, y)); show(whole(y, 3)); show(whole_signed(-(s128) x, y)); show(lefts(x)); show(lefts(y)); puts("");
  show(rights(x)); show(rights(y)); show(rights_signed(x)); show(rights_signed(y)); puts("");
  for (int n = 0; n < 128; n += 21) show(by_count(y, n)), show(by_count_signed(y, n)); show(by_count(x, 64)); show(by_count_signed(y, 64)); puts("");
  printf("%llx ", carried(r, a, 12345)); for (int i = 0; i < 6; i++) printf("%llx ", r[i]); puts("");
  printf("%d %d %d ", order(x, y, x, y), order(y, x, y, x), order(x, x, y, y)); show(mixed(-123456789012345ll, a[1], -7)); show(mixed(99, 5, 3)); puts("");
  u128 in[5] = {x, y, x * 5, y * 7, x ^ y}; gathered(r, in); for (int i = 0; i < 5; i++) printf("%llx ", r[i]);
  printf("%llx %llx %llx %llx %llx ", reckoned(x), in_part(x, y), in_part(y, x), handed(x, y), kept_apart(5)); for (int n = 0; n < 4; n++) printf("%llx ", from_end(a[1], n)); puts("");
}
