/* ci-run verdict: exit 0. A vector comparison's lanes are signed integers of the operands' lanes' size, 0 or -1, whatever the operands
   (gcc's opaque vector; c-front-silent-1224, aa3f's reading): of unsigned lanes ci kept the operands' type, so a lane read into a wider
   type was 4294967295 for -1 and a shift, a quotient or a second comparison of the result was the unsigned one; and a vector of
   __int128 could not be compared at all. The numbers and the types are gcc 15.2's. Checks itself. */
#include <stdio.h>
#include <stdlib.h>
typedef unsigned u4 __attribute__((vector_size(16)));
typedef int i4 __attribute__((vector_size(16)));
typedef unsigned char u8 __attribute__((vector_size(16)));
typedef unsigned short u16 __attribute__((vector_size(16)));
typedef unsigned long u64 __attribute__((vector_size(16)));
typedef unsigned __int128 u128 __attribute__((vector_size(32)));
typedef float f4 __attribute__((vector_size(16)));

static int n;
#define IS(e, v) do { __int128 got_ = (e); if (got_ != (v)) { printf("%s: %lld, not %lld\n", #e, (long long)got_, (long long)(v)); n++; } } while (0)
#define TYPE(e, t) _Static_assert(_Generic((e)[0], t: 1, default: 0), #e)

static u4 unsigned_of(i4 a, i4 b) { return a == b; }
static i4 signed_of(u4 a, u4 b) { return a > b; }

int main(void) {
  volatile u4 va = {1, 2, 3, 0x80000000u};
  u4 a = va, b = {2, 1, 4, 3};
  u8 c = {3}, d = {4};
  u16 e = {1}, f = {2};
  u64 g = {1}, h = {2};
  u128 q = {1, 5}, r = {2, 4};
  f4 x = {1}, y = {2};
  IS((a < b)[0], -1); IS((a < b)[1], 0); IS((a > b)[3], -1);
  IS((c < d)[0], -1); IS((e < f)[0], -1); IS((g < h)[0], -1); IS((q < r)[0], -1); IS((q < r)[1], 0); IS((x < y)[0], -1);
  IS(((a < b) >> 31)[0], -1); IS(((a < b) < 0)[0], -1); IS(((a < b) / 2)[0], 0); IS(((a < b) == (a < b))[1], -1);
  IS((a & (a < b))[2], 3); IS(((a < b) & a)[2], 3); IS((~(a < b))[1], -1); IS((-(a < b))[0], 1);
  IS(unsigned_of((i4){1, 2}, (i4){1, 3})[0], 4294967295); IS(signed_of(b, a)[0], -1); IS(((i4)(a < b))[2], -1);
  double z = (a < b)[0];
  IS(z == -1.0, 1);
  TYPE(a < b, int); TYPE(c < d, signed char); TYPE(e < f, short); TYPE(g < h, long); TYPE(q < r, __int128); TYPE(x < y, int);
  TYPE((a < b) & a, int); TYPE(a & (a < b), unsigned); TYPE((a < b) >> 1, int); TYPE(~(a < b), int); TYPE((a < b) & 1u, int);
  /* __builtin_shufflevector counts the second vector's lanes from the end of the first's, which may have fewer */
  typedef int i2 __attribute__((vector_size(8)));
  typedef int i8 __attribute__((vector_size(32)));
  i2 s = {1, 2};
  i8 l = {10, 11, 12, 13, 14, 15, 16, 17};
  IS(__builtin_shufflevector(s, l, 0, 9)[1], 17); IS(__builtin_shufflevector(s, l, 2, 1)[0], 10); IS(__builtin_shufflevector(l, s, 8, 9)[1], 2);
  if (n) abort();
  return 0;
}
