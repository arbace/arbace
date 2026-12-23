// cpp-diff-1223: a class from an object converting to it or to a reference to it, copy-initialization without the explicit constructors, ref-qualified conversion functions
#include <cstdio>
namespace cv2 {
extern "C" int printf(const char *, ...);
struct S { int v; S(int i) : v(i) {} S(const S &o) : v(o.v + 10) {} S(S &&o) : v(o.v + 100) {} };
struct X { S s{1}; operator S &() { return s; } }; struct Z { S s{3}; operator S &&() { return static_cast<S &&>(s); } }; struct Y { operator S() const { return S(2); } }; struct W { S s{4}; operator const S &() const { return s; } };
struct M { S s; }; int by(S s) { return s.v; } S ret(X &x) { return x; } S rz(Z &z) { return z; }
int run() {
  X x; Z z; Y y; W w;
  { S a = x, b(x), c{x}; printf("%d %d %d\n", a.v, b.v, c.v); }
  { S a = z, b(z), c{z}; printf("%d %d %d\n", a.v, b.v, c.v); }
  { S a = y, b(y), c{y}; printf("%d %d %d\n", a.v, b.v, c.v); }
  { S a = w, b(w), c{w}; printf("%d %d %d\n", a.v, b.v, c.v); }
  { M a{x}, b{z}, c{y}, d{w}; printf("%d %d %d %d\n", a.s.v, b.s.v, c.s.v, d.s.v); }
  { S a[] = {x, z, y, w}; printf("%d %d %d %d\n", a[0].v, a[1].v, a[2].v, a[3].v); }
  printf("%d %d %d %d\n", by(x), by(z), by(y), by(w)); printf("%d %d\n", ret(x).v, rz(z).v);
  { S *p = new S(x); printf("%d\n", p->v); delete p; } printf("%d %d\n", static_cast<S>(x).v, S(z).v); return 0; }
}
namespace cv3 {
extern "C" int printf(const char *, ...);
struct X { int k; explicit X(int) : k(1) {} X(double) : k(2) {} }; int f(X x) { return x.k; } X g() { return 1; } struct M { X x; };
struct R { operator int() & { return 1; } operator int() && { return 2; } operator int() const & { return 3; } };
struct Q { explicit operator int() const { return 1; } operator long() const { return 2; } };
int run() {
  X a = 1; X b(1); X c{1}; const X &d = 1; M m = {1}; X e[2] = {1, 2.0}; printf("%d %d %d %d %d %d %d %d %d\n", a.k, b.k, c.k, d.k, m.x.k, e[0].k, e[1].k, f(1), g().k);
  R r; const R k; int i = R(), j = r, l = k, n(static_cast<R &&>(r)); printf("%d %d %d %d %d %d\n", i, j, l, n, (int)R(), 0 + R()); long z = R(); int s = 0; switch (R()) { case 2: s = 2; } printf("%ld %d\n", z, s);
  Q q; int o = q; int p(q); int u = (int)q; printf("%d %d %d\n", o, p, u); return 0; }
}
int main() {
  try { printf("cv2\n"); cv2::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("cv3\n"); cv3::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
