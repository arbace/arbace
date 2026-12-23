// cpp-diff-1223: a lambda captures *this, structured bindings and parameter packs; one returned by a function whose type is deduced
#include <cstdio>
namespace st9 {
extern "C" int printf(const char *, ...);
struct B { virtual int id() const { return 1; } int z = 9; }; struct M { int m; M(int a) : m(a) {} M(const M &o) : m(o.m + 100) { printf("Mc "); } ~M() { printf("~M%d ", m); } };
struct S : B { int a = 3; M o{7}; int arr[2] = {4, 5}; int id() const override { return 2; }
 auto by() const { return [*this](int x) { return a * 10 + x + o.m + arr[1] + id() + z; }; }
 auto mu() { return [*this](int x) mutable { a += x; o.m++; this->z++; return a + o.m + z; }; }
 auto ge() { return [*this, k = a * 2](auto x) { return a + (int)x + k + this->o.m; }; }
 auto ne() { return [=, *this] { return [this](int q) { return a + q; }(2) + [*this] { return o.m; }(); }; }
 int rf() { auto f = [&, *this] { return a; }; auto g = [&] { return a; }; a = 50; return f() * 1000 + g(); } };
int run() { S s; auto f = s.by(); auto m = s.mu(); auto g = s.ge(); auto n = s.ne(); s.a = 70; s.o.m = 80; printf("\n%d %d %d %d\n", f(1), g(2.5), g('a'), n()); int r1 = m(1), r2 = m(2); printf("%d %d %d\n", r1, r2, s.a); auto m2 = m; r1 = m2(1); r2 = m(1); printf("%d %d\n", r1, r2); printf("%d %d\n", s.rf(), (int)(sizeof f == sizeof s)); return 0; }
}
namespace bc9 {
extern "C" int printf(const char *, ...);
struct P { int a; double b; int c[2]; }; struct C { int v; C(int x) : v(x) {} C(const C &o) : v(o.v + 1) {} }; struct Q { C c; int n; };
int run() { P p{1, 2.5, {3, 4}}; auto [a, b, c] = p; auto &[d, e, f] = p; Q q{C(5), 6}; auto &[x, n] = q; int ar[2] = {7, 8}; auto [u, w] = ar;
 auto l = [a, b, c, &d, x, n](int k) mutable { a += k; d += k; c[1]++; return a + (int)b + c[1] + d + x.v + n; }; auto m = [=] { return a + d + x.v + u; }; auto g = [&] { w++; e = 9; return n + w; };
 p.a = 40; int r = l(2); printf("%d ", r); r = l(3); printf("%d ", r); printf("%d ", m()); r = g(); printf("%d %d %d %d\n", r, p.a, (int)p.b, w); return 0; }
}
namespace pk9 {
extern "C" int printf(const char *, ...);
struct C { int v; C(int x) : v(x) {} C(const C &o) : v(o.v + 1) {} };
static int val(const C &c) { return c.v; } static int val(int x) { return x; }
template <class... T> static int f(T... x) { auto l = [x...](int k) { return (k + ... + val(x)); }; auto r = [&x...] { ((x = x), ...); return (0 + ... + val(x)); }; auto a = [=] { return (1 + ... + val(x)); }; auto s = [&, x...]() mutable { return sizeof...(x) + sizeof...(T); }; auto h = [k = 3, x...](auto g) { return (k + ... + g(val(x))); }; return l(1) * 1000 + r() * 100 + a() * 10 + s() + h([](int q) { return q * 2; }); }
int run() { printf("%d %d %d\n", f(), f(1, C(2)), f(3, 4, C(5))); return 0; }
}
namespace la4 {
extern "C" int printf(const char *, ...);
static auto cu(int a) { return [a](int b) { return [a, b](auto c) { return a * 3 + b * 5 + c; }; }; }
int run() { printf("%d\n", cu(1)(2)(3)); return 0; }
}
int main() {
  try { printf("st9\n"); st9::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("bc9\n"); bc9::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("pk9\n"); pk9::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("la4\n"); la4::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
