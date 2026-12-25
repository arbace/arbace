// cpp-words-2-1224 (ab0c's j5): `if consteval` in a header of the program's own: its constexpr locals the constant evaluation's
// (cf1e2e309f: 1 -2 3 for 101 2 103, own-only leaving out every header); g++'s and clang++'s output
#include "words-consteval-own-header.hpp"
extern "C" int printf(const char *, ...);
int main() { constexpr Big b = pick(3); constexpr Nd n(5); constexpr int s[3] = {pick(1), pick2(2), pick(3)}; static const int k = pick(4); const int m = pick2(6); int r = pick(7); printf("%g %d %d %d %d %d %d %d %d\n", b.d[2], b.n, n.v, s[0], s[1], s[2], k, m, r); }
