// cpp-diff-1223: C++20's reversed candidates of == and <=> ranked with the others; a defaulted <=> of a named category beside its ==
#include <compare>
#include <cstdio>
namespace rv1 {
extern "C" int printf(const char *, ...);
struct S { int x; bool operator==(const S &o) const { printf("S==S\n"); return x == o.x; } std::strong_ordering operator<=>(const S &o) const { printf("S<=>S\n"); return x <=> o.x; } };
struct T { int y; operator S() const { printf("T->S\n"); return S{y}; } bool operator==(const S &s) const { printf("T==S\n"); return y == s.x; } std::strong_ordering operator<=>(const S &s) const { printf("T<=>S\n"); return y <=> s.x; } };
int run() { S s{1}; T t{2}; printf("%d\n", s == t); printf("%d\n", s != t); printf("%d\n", s < t); printf("%d\n", (s <=> t) < 0); printf("%d\n", t == s); printf("%d\n", t > s); return 0; }
}
namespace rv2 {
extern "C" int printf(const char *, ...);
struct N { int a; double b; std::partial_ordering operator<=>(const N &) const = default; bool operator==(const N &) const = default; std::strong_ordering operator<=>(int k) const { printf("int\n"); return a <=> k; } bool operator==(int k) const { return a == k; } };
int run() { N n{5, 1}, m{5, 2}; printf("%d %d\n", 5 >= n, 1000 <= n); printf("%d %d %d\n", 5 == n, n < m, m != n); return 0; }
}
namespace rv3 {
extern "C" int printf(const char *, ...);
struct S { int x; S(int a) : x(a) {} bool operator==(const S &o) const { printf("S==S\n"); return x == o.x; } };
struct T : S { T(int a) : S(a) {} bool operator==(const S &o) const { printf("T==S\n"); return x == o.x + 1; } };
int run() { S s(1); T t(2); printf("%d\n", s == t); printf("%d\n", t == s); printf("%d\n", 1 == s); return 0; }
}
namespace rv4 {
extern "C" int printf(const char *, ...);
struct N { int a; double b; std::partial_ordering operator<=>(const N &) const = default; };
int run() { N n{5, 1}, m{5, 2}; printf("%d %d %d\n", n < m, m != n, n >= m); return 0; }
}
namespace rv5 {
extern "C" int printf(const char *, ...);
struct S { int x; bool operator==(const S &o) const { return x == o.x; } }; struct T { int y; operator S() const { return S{y + 1}; } bool operator==(const S &s) const { return y == s.x; } bool operator!=(const S &s) const { return y != s.x; } };
bool operator!=(int, S) { return false; }
struct U { int y; operator S() const { return S{y + 1}; } bool operator==(const S &s) const { return y == s.x; } };
int run() { S s{1}; T t{1}; U u{1}; printf("%d %d\n", s == t, s == u); printf("%d\n", s != u); return 0; }
}
namespace rv6 {
extern "C" int printf(const char *, ...);
struct N { int a; std::strong_ordering operator<=>(int k) const { return a <=> k; } bool operator==(int k) const { return a == k; } };
int run() { N n{5}; printf("%d %d %d %d\n", (7 <=> n) > 0, 5 >= n, 7 < n, 5 == n); long l = 9; printf("%d %d\n", l > n, l != n); return 0; }
}
namespace op3 {
extern "C" int printf(const char *, ...);
struct N { int a; std::strong_ordering operator<=>(const N &) const = default; std::strong_ordering operator<=>(int k) const { return a <=> k; } };
int run() { N n{5}; printf("%d\n", (7 <=> n) > 0); printf("%d\n", (n <=> 7) > 0); return 0; }
}
int main() {
  try { printf("rv1\n"); rv1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("rv2\n"); rv2::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("rv3\n"); rv3::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("rv4\n"); rv4::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("rv5\n"); rv5::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("rv6\n"); rv6::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("op3\n"); op3::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
