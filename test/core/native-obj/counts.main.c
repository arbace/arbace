/* Our own writing. */
#include <stdio.h>
typedef unsigned int u32; typedef unsigned long u64;
#define D(n, t) int n##_i(t), n##_l(u64), n##_ll(u64);
D(ffs, int) D(clrsb, int) D(popcount, u32) D(parity, u32) D(clz, u32) D(ctz, u32)
u32 turned2(u32), turned4(u64); u64 turned8(u64); int each(u32, int *); long mixed(short, signed char, u64);
int main(void) {
  static const u64 v[] = { 0, 1, 2, 3, 0x80, 0x7fffffff, 0x80000000, 0xffffffff, 0x100000000, 0x8000000100000000, 0x7fffffffffffffff, 0x8000000000000000, ~0ul, 0xfffffffffffffffe, 0x0123456789abcdef, 0xffff00000000, 0xc000000040000000 };
  int to[32];
  for (unsigned i = 0; i < sizeof v / sizeof *v; i++) {
    u64 x = v[i]; u32 y = x;
    printf("%lx: %d %d %d, %d %d %d", x, ffs_i(y), ffs_l(x), ffs_ll(x), clrsb_i(y), clrsb_l(x), clrsb_ll(x));
    printf(", %d %d %d, %d %d %d", popcount_i(y), popcount_l(x), popcount_ll(x), parity_i(y), parity_l(x), parity_ll(x));
    if (y) printf(", %d %d", clz_i(y), ctz_i(y)); if (x) printf(", %d %d %d %d", clz_l(x), clz_ll(x), ctz_l(x), ctz_ll(x));
    printf(", %x %x %lx, %ld:", turned2(y), turned4(x), turned8(x), mixed(x, x, x)); int n = each(y, to); for (int k = 0; k < n; k++) printf(" %d", to[k]); printf("\n"); }
  return 0;
}
