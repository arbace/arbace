// cpp-diff-1223: a copy from, or a reference to, a derived class's object takes its base subobject, at an offset or virtual
#include <cstdio>
namespace sl1 {
extern "C" int printf(const char *, ...);
struct X { long p = 77; }; struct A { int v = 5; int w = 6; }; struct D : X, A { int d = 9; }; struct E { int v; E(int a) : v(a) {} E(const E &) = default; E(E &&) = default; E &operator=(const E &) = default; }; struct F : X, E { F(int a) : E(a) {} };
static int fa(A a) { return a.v * 10 + a.w; } static int fe(E e) { return e.v; } static A ra(D &d) { return d; }
struct G { A a; E e; G(D &d, F &f) : a(d), e(f) {} }; struct H { A a; E e; };
int run() { D d; F f(8); A a(d); A b = d; A c{d}; E e(f), e2 = f, e3{static_cast<F &&>(f)}; a.v = 0; a = d; e = f; G g(d, f); H h{d, f}; A s[2] = {d, a}; A *n = new A(d); auto l = [q = A(d)] { return q.v; }; const A &r = A(d); try { throw A(d); } catch (A x) { printf("%d ", x.v); }
 printf("%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n", fa(d), fe(f), a.v, b.v, c.v, e.v, e2.v, e3.v, ra(d).v, g.a.v, g.e.v, h.a.v, h.e.v, s[0].v, n->v, l(), r.v); return 0; }
}
namespace sl2 {
extern "C" int printf(const char *, ...);
struct X { long p = 77; }; struct A { int v = 5; int w = 6; }; struct D : X, A { int d = 9; }; struct H { A a; int e; };
int run() { D d; d.v = 8; A c{d}; H h{d, 4}; printf("%d %d %d\n", c.v, h.a.v, h.e); return 0; }
}
namespace sl3 {
extern "C" int printf(const char *, ...);
struct X { long p = 77; }; struct A { int v = 5; int w = 6; }; struct D : X, A { int d = 9; };
int run() { D d; d.v = 8; A s[2] = {d, A{3, 4}}; A *n = new A(d); auto l = [q = A(d)] { return q.v; }; printf("%d %d %d %d\n", s[0].v, s[1].v, n->v, l()); return 0; }
}
namespace vb1 {
extern "C" int printf(const char *, ...);
struct A { int v; int m[2]; A(int a) : v(a), m{a, a + 1} {} A(const A &o) = default; ~A() { printf("~A%d.%d ", v, m[1]); } };
struct B : virtual A { int b; A k[2]; B(int a) : A(a), b(a + 1), k{A(a + 5), A(a + 6)} {} B(const B &o) : A(o), b(o.b), k{o.k[0], o.k[1]} {} };
struct C : B { int c; C(int a) : A(a * 3), B(a * 5), c(a) {} C(const C &o) : A(o), B(o), c(o.c) {} C(C &&o) : A(static_cast<A &&>(o)), B(static_cast<B &&>(o)), c(o.c) {} };
int run() { { C x(1); C y(x); printf("%d %d %d ", y.v, y.b, y.c); C z(static_cast<C &&>(y)); printf("%d\n", z.v); B b(x); A a(x); printf("%d %d\n", b.v, a.v); const A &r = x; A c(r); printf("%d\n", c.v); } printf("\n"); return 0; }
}
namespace vt1 {
extern "C" int printf(const char *, ...);
struct A { int a; A(int x) : a(x) {} ~A() { printf("~A%d ", a); } }; struct B : virtual A { int b; B(int x) : A(x * 2), b(x) {} }; struct P { long p = 9; }; struct C : P, A { C(int x) : A(x) {} };
static int f(const A &a) { return a.a; } static int g(A &&a) { return a.a; }
int run() { const A &r = B(4); A &&q = B(5); const A &s = C(6); printf("%d %d %d ", r.a, q.a, s.a); printf("%d ", f(B(7))); printf("%d ", g(B(8))); printf("%d\n", f(C(9))); decltype(nullptr) n = nullptr; printf("%d %d %d\n", n == 0, n == nullptr, 0 != n); return 0; }
}
int main() {
  try { printf("sl1\n"); sl1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("sl2\n"); sl2::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("sl3\n"); sl3::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("vb1\n"); vb1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("vt1\n"); vt1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
