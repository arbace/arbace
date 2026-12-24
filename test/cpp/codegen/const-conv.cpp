// The types a constant converts through: a character literal's sign, a cast to a type's name, a bit-field's promotion.
// (g++ 15.2 and clang++ print the same.)
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
typedef unsigned char uchar;
namespace ns { typedef signed char T; }
template <long N> struct I { static constexpr long v = N; };
long g = '\xff';
const unsigned long u = '\xff';
const double d = '\xff';
constexpr long s = '\xff' + 1L;
constexpr long id(long x) { return x; }
constexpr long k = id('\xff');
long w = L'\xffffffff', m = 'ab', u8c = u8'\xff', u16 = u'\xffff', u32 = U'\xffffffff';
struct B { unsigned a : 4; unsigned long b : 5; unsigned c : 31; unsigned long e : 32; long f : 40; unsigned full : 32; };
constexpr B b = {7, 7, 7, 7, 7, 7};
constexpr bool c1 = b.a - 8 < 0, c2 = b.b - 8 < 0, c3 = b.c - 8 < 0, c4 = b.e - 8 < 0, c5 = b.f - 8 < 0, c6 = b.full - 8 < 0;
int va(int n, ...) { va_list ap; va_start(ap, n); int r = va_arg(ap, int); va_end(ap); return r; }
static unsigned fb(float f) { unsigned x; memcpy(&x, &f, 4); return x; }
int main() {
  B r = {7, 7, 7, 7, 7, 7};
  printf("%ld %lu %.0f %ld %ld\n", g, u, d, s, k);
  printf("%ld %ld %ld %ld %ld\n", w, m, u8c, u16, u32);
  printf("%ld %ld %ld\n", I<(static_cast<uchar>(300) + 1)>::v, I<(static_cast<ns::T>(200))>::v, I<(static_cast<unsigned char>(300))>::v);
  printf("%d %d %d %d %d %d\n", c1, c2, c3, c4, c5, c6);
  printf("%d %d %d %d %d %d\n", r.a - 8 < 0, r.b - 8 < 0, r.c - 8 < 0, r.e - 8 < 0, r.f - 8 < 0, r.full - 8 < 0);
  printf("%d %d %d\n", -r.a < 0, ~r.b < 0, (r.a << 1) - 15 < 0);
  r.a /= -1; r.b %= -4;
  printf("%d %d %zu %zu %d\n", (int)r.a, (int)r.b, sizeof(+r.b), sizeof(+r.e), va(1, r.a));
  switch (r.c) { case 7: puts("seven"); }
  // a float literal below the least normal one is rounded once, in the bits it has there
  printf("%08x %08x %08x %08x %08x\n", fb(1.17549429e-38f), fb(1e-45f), fb(7.0064923216240854e-46f), fb(5.877472454760670e-39f), fb(-3.4e-41f));
  return 0;
}
