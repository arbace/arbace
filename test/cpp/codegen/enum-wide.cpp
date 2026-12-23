// Enumerations without a fixed underlying type whose values int does not hold ([dcl.enum]/5, /7): the type their constants compute in,
// in a template's arguments and outside them, their sizes and what they store. (g++ 15.2 and clang++ print the same.)
#include <stdio.h>
enum E { big = 5000000000 };
enum { e2 = 1ull << 40 };
enum UB { ub1 = 0x7fffffff, ub2 = 0x80000000 };
enum { eu = 0xffffffffu };
enum EL { el = -1, el2 = 0x100000000 };
enum Next { n1 = 0x100000000, n2 = n1 + 1, n3 };
enum Small { s1 = 1, s2 = -2 };
enum U64 { u64 = 0xffffffffffffffffu };
template <long N> struct I { static constexpr long v = N; };
template <bool B> struct T { static constexpr int v = B; };
template <E M> struct P { static constexpr long v = I<(M + 1)>::v; };
enum { chr = '\xff' };
enum UL { ul1 = ~0ul, ul2 = 1 };
template <class X> struct SM { enum M { a = sizeof(X), b = (X)-1 }; };
enum Sh : short { sh = 1 };
int f(short) { return 1; }
int f(int) { return 2; }
constexpr long outside = big + 1;
static E stored = big;
int main() {
  printf("%ld %ld %ld %ld\n", I<(big + 1)>::v, I<(big / 2)>::v, I<(1 ? big : 0)>::v, P<big>::v);
  printf("%ld %ld %d %ld\n", I<(e2 / 2)>::v, I<(eu / 2)>::v, T<(ub2 > 0)>::v, I<(ub1 + 1)>::v);
  printf("%d %d %ld %d\n", T<(el < 0u)>::v, T<(s2 < 0u)>::v, I<(s2 / 2)>::v, T<(u64 > 0)>::v);
  printf("%ld %lld %lld %lld\n", outside, (long long)stored, (long long)n2, (long long)n3);
  printf("%zu %zu %zu %zu %zu %zu\n", sizeof(E), sizeof(UB), sizeof(EL), sizeof(Next), sizeof(Small), sizeof(U64));
  printf("%d %d %lu %d %zu\n", chr + 0 < 0, ul1 > 0, (unsigned long)(ul1 / 2), ul2 > -1, sizeof(UL));
  printf("%zu %zu %d %d\n", sizeof(SM<unsigned long>::M), sizeof(SM<int>::M), f(sh), f(s1));
  return 0;
}
