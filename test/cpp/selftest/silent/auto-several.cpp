// cpp-part-address-1225: right declarations of several declarators, two of a macro at one place among them
extern "C" int printf(const char *, ...);
#include <stdio.h>
#define TWO(a, b) auto a(1); auto b(2.5);
template <class T> int f(T x) { auto a(x), b(x), *p(&b), &q = a; const auto c = x, d(x); for (auto i = x, j = x; i < j; i++) {} auto k = x; { auto k = 2.5, l = 3.5; (void)k; } return sizeof(a) + sizeof(c) + sizeof(k); } auto ga = 1, *gb = &ga; const auto gc = 2.0, gd = 3.0; TWO(ge, gf) struct S { static constexpr auto a = 1, b = 2; static inline auto c = 1.0f, d = 2.0f; };
int main() { TWO(a, b) TWO(c, d) auto l = [](auto x) { auto a = x, b = x; return sizeof(a) + sizeof b; }; printf("%d %d %zu %zu %zu\n", f(1), f(2.0), sizeof a + sizeof b, l('a'), l(2.0)); auto e = "a", g = "abc"; auto h = 1, i = 2; auto j = 2.0, m = 3.0; printf("%s%s %zu %d %g\n", e, g, sizeof(gf) + sizeof j, h + i, m + S::c + S::a); }
