// constants evaluated in their own types (fault-classes-1223): a floating operand is no integer, a NaN is unordered, a conversion rounds
// once and from the unsigned value, a const variable holds its type's value, and a template argument's text computes in the operands' types
#include <cstdio>
constexpr double h = 0.5, q = 0.75, nan_ = __builtin_nan("");
constexpr bool lt = h < q, eq = h == q, ne = nan_ != nan_, le = nan_ <= 1.0;
constexpr int sum = (int)(h + q);
enum { E1 = (h < q) ? 3 : 4, E2 = (int)(h + q) };
constexpr double umax = 18446744073709551615ULL;
constexpr float once = 9007199791611905LL;
constexpr long double ld = 9007199254740993LL, tenth = 0.1L;
long double third = tenth + 0.2L;
const unsigned char uc = 300; const unsigned um = -1;
constexpr long wide = um;
int guc = uc;
static const int trunc = 5.9;
template<bool B> struct T { static constexpr int v = B ? 1 : 2; };
template<char C> struct S { static constexpr int v = C; };
template<int N> struct I { static constexpr int v = N; };
template<unsigned long N> struct U { static constexpr int v = T<(N - 8 > 0)>::v; };
template<unsigned N> struct V { using X = I<(N - 8) / 2 == 2147483644u>; };
template<class X> struct L { static constexpr X lo = -1.5, hi = 1.5; static constexpr bool ok = lo < hi; };
struct BF { unsigned a : 3; int b : 3; constexpr BF(int x) : a(x), b(x) { a += 7; } };
constexpr BF bf(5); constexpr int bits = bf.a * 10 + bf.b;
constexpr long comp = ~0u; constexpr unsigned neg = -7u / 2; enum { E3 = -1u >> 28 };
constexpr unsigned half(signed char c) { unsigned u = 1; u += c; c /= 2u; return u * 1000 + (unsigned char)c; }
constexpr unsigned hv = half(-1);
constexpr double fd = 0.1f; constexpr bool fe = 0.1f + 0.2f == 0.3f;
int main() {
  printf("%d %d %d %d %d %d %d\n", lt, eq, ne, le, sum, E1, E2);
  printf("%.17g %.9g %.20Lg %.20Lg\n", umax, once, ld, third);
  printf("%d %ld %d %d\n", guc, wide, I<trunc>::v, I<L<double>::ok ? 3 : 4>::v);
  printf("%d %d %d %d\n", T<(0.1f + 0.2f == 0.3f)>::v, T<(~0u > 0)>::v, T<(4000000000u + 4000000000u > 5000000000)>::v, T<(-1 < 1u)>::v);
  printf("%d %d %d %d\n", T<((0u - 1) / 2 == 2147483647u)>::v, T<(sizeof(int) - 8 > 0)>::v, U<4>::v, V<0>::X::v);
  printf("%d %d %d\n", S<'\n'>::v, I<u8'a'>::v, T<('\0' == 0)>::v);
  printf("%d %ld %u %d %u %d\n", bits, comp, neg, E3, hv, T<((1 >> 0) >= 1)>::v);
  printf("%.17g %d\n", fd, fe);
}
