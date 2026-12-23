// cpp-diff-1223: an array of class type is copied, moved, assigned, captured and bound element by element
#include <cstdio>
namespace ar1 {
extern "C" int printf(const char *, ...);
struct C { int g; C(int a) : g(a) {} C(const C &o) : g(o.g + 1) {} C(C &&o) : g(o.g + 100) {} C &operator=(const C &o) { g = o.g + 10; return *this; } ~C() { printf("~%d ", g); } }; struct Q { C d[2]; int e; };
int run() { Q q{{C(2), C(3)}, 1}; Q r = q; printf("%d %d\n", r.d[0].g, r.d[1].g); Q s = static_cast<Q &&>(q); printf("%d %d\n", s.d[0].g, s.d[1].g); r = s; printf("%d %d\n", r.d[0].g, r.d[1].g); return 0; }
}
namespace ar2 {
extern "C" int printf(const char *, ...);
struct C { int g; C(int a) : g(a) {} C(const C &o) : g(o.g + 1) {} C(C &&o) : g(o.g + 100) {} C &operator=(const C &o) { g = o.g + 10; return *this; } ~C() { printf("~%d ", g); } }; struct Q { C c; C d[2]; };
int run() { Q q{C(1), {C(2), C(3)}}; auto [c, d] = q; printf("%d %d\n", c.g, d[1].g); return 0; }
}
namespace ar3 {
extern "C" int printf(const char *, ...);
struct C { int g; C(int a) : g(a) {} C(const C &o) : g(o.g + 1) {} C(C &&o) : g(o.g + 100) {} C &operator=(const C &o) { g = o.g + 10; return *this; } ~C() { printf("~%d ", g); } }; int run() { C a[2] = {C(1), C(2)}; auto f = [a](int i) { return a[i].g; }; printf("%d %d\n", f(0), f(1)); auto g = f; printf("%d %d\n", g(0), g(1)); return 0; }
}
namespace bi1 {
extern "C" int printf(const char *, ...);
int run() { int q[2][3] = {{1, 2, 3}, {4, 5, 6}}; auto [a, b] = q; auto [c, d, e] = b; auto &[f, g] = q; f[1] = 77; printf("%d %d %d %d %d\n", a[1], c, d, e, q[0][1]); return 0; }
}
namespace bi2 {
extern "C" int printf(const char *, ...);
struct P { int a; short b[2]; }; struct C { int g; C(int a) : g(a) {} C(const C &o) : g(o.g + 1) {} }; struct Q { C c; C d[2]; };
int run() { P p{1, {2, 3}}; auto [a, b] = p; a = 4; printf("%d %d %d %d\n", a, b[1], p.a, (int)sizeof b); Q q{C(1), {C(2), C(3)}}; auto [c, d] = q; printf("%d %d\n", c.g, d[1].g); return 0; }
}
namespace ex8 {
extern "C" int printf(const char *, ...);
static int fuse; struct C { int g; C(int a) : g(a) { if (--fuse == 0) throw a; printf("+%d ", g); } C(const C &o) : g(o.g + 100) { if (--fuse == 0) throw g; printf("+%d ", g); } ~C() { printf("~%d ", g); } };
#define T(n, ...) for (int i = 1; i <= n; i++) { fuse = i; try { __VA_ARGS__ } catch (int e) { printf("catch %d", e); } printf("\n"); }
 struct Q { C d[2]; int e; }; struct R { Q a; C b; }; int run() { fuse = 0; Q q{{1, 2}, 3}; R r{q, 4}; printf("\n"); T(3, Q x = q;) T(4, R x = r;) T(3, r.a = q;) return 0; }
#undef T
}
int main() {
  try { printf("ar1\n"); ar1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("ar2\n"); ar2::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("ar3\n"); ar3::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("bi1\n"); bi1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("bi2\n"); bi2::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("ex8\n"); ex8::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
