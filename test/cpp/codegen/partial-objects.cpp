// cpp-diff-1223: what is constructed when a later part throws is destroyed (arrays, aggregates, new T[n], array members, a list's array, a delegating constructor's object); a constructor's function-try-block covers its initializers
#include <initializer_list>
#include <cstdio>
namespace ex1 {
extern "C" int printf(const char *, ...);
static int fuse; struct C { int g; C(int a) : g(a) { if (--fuse == 0) throw a; printf("+%d ", g); } C(const C &o) : g(o.g + 100) { if (--fuse == 0) throw g; printf("+%d ", g); } ~C() { printf("~%d ", g); } };
#define T(n, ...) for (int i = 1; i <= n; i++) { fuse = i; try { __VA_ARGS__ } catch (int e) { printf("catch %d", e); } printf("\n"); }
 struct Q { C d[2]; C e; Q() : d{C(1), C(2)}, e(3) { fuse == 1 ? throw 9 : 0; } };
int run() { T(5, Q q;) return 0; }
#undef T
}
namespace ex2 {
extern "C" int printf(const char *, ...);
static int fuse; struct C { int g; C(int a) : g(a) { if (--fuse == 0) throw a; printf("+%d ", g); } C(const C &o) : g(o.g + 100) { if (--fuse == 0) throw g; printf("+%d ", g); } ~C() { printf("~%d ", g); } };
#define T(n, ...) for (int i = 1; i <= n; i++) { fuse = i; try { __VA_ARGS__ } catch (int e) { printf("catch %d", e); } printf("\n"); }
 int run() { T(4, C a[3] = {1, 2, 3}; printf("| ");) T(4, C a[] = {C(1), C(2)}; printf("| ");) return 0; }
#undef T
}
namespace ex3 {
extern "C" int printf(const char *, ...);
static int fuse; struct C { int g; C(int a) : g(a) { if (--fuse == 0) throw a; printf("+%d ", g); } C(const C &o) : g(o.g + 100) { if (--fuse == 0) throw g; printf("+%d ", g); } ~C() { printf("~%d ", g); } };
#define T(n, ...) for (int i = 1; i <= n; i++) { fuse = i; try { __VA_ARGS__ } catch (int e) { printf("catch %d", e); } printf("\n"); }
 struct A { int x; C a; C b; C c[2]; }; int run() { T(5, A a{1, 2, 3, {4, 5}}; printf("| ");) T(5, A a = {1, 2, 3, {4, 5}}; printf("| ");) return 0; }
#undef T
}
namespace ex4 {
extern "C" int printf(const char *, ...);
static int fuse; struct C { int g; C(int a) : g(a) { if (--fuse == 0) throw a; printf("+%d ", g); } C(const C &o) : g(o.g + 100) { if (--fuse == 0) throw g; printf("+%d ", g); } ~C() { printf("~%d ", g); } };
#define T(n, ...) for (int i = 1; i <= n; i++) { fuse = i; try { __VA_ARGS__ } catch (int e) { printf("catch %d", e); } printf("\n"); }
 struct D { C a; D(int x, int y) : a(x) { printf("D "); } D(int x) : D(x, 1) { printf("body "); throw 7; } ~D() { printf("~D "); } }; int run() { T(2, D d(1);) return 0; }
#undef T
}
namespace ex5 {
extern "C" int printf(const char *, ...);
static int fuse; struct C { int g; C(int a) : g(a) { if (--fuse == 0) throw a; printf("+%d ", g); } C(const C &o) : g(o.g + 100) { if (--fuse == 0) throw g; printf("+%d ", g); } ~C() { printf("~%d ", g); } };
#define T(n, ...) for (int i = 1; i <= n; i++) { fuse = i; try { __VA_ARGS__ } catch (int e) { printf("catch %d", e); } printf("\n"); }
 int run() { T(4, C *p = new C[3]{1, 2, 3}; delete[] p;) T(3, C *p = new C(C(1)); delete p;) return 0; }
#undef T
}
namespace ex7 {
extern "C" int printf(const char *, ...);
static int fuse; struct C { int g; C(int a) : g(a) { if (--fuse == 0) throw a; printf("+%d ", g); } C(const C &o) : g(o.g + 100) { if (--fuse == 0) throw g; printf("+%d ", g); } ~C() { printf("~%d ", g); } };
#define T(n, ...) for (int i = 1; i <= n; i++) { fuse = i; try { __VA_ARGS__ } catch (int e) { printf("catch %d", e); } printf("\n"); }
 struct L { int n; L(std::initializer_list<C> l) : n(l.size()) { printf("L%d ", n); if (fuse == 1) throw 5; } ~L() { printf("~L "); } }; int run() { T(5, L l{1, 2, 3};) T(4, L l = {C(1), C(2)}; printf("| ");) return 0; }
#undef T
}
namespace ex9 {
extern "C" int printf(const char *, ...);
static int fuse; struct C { int g; C(int a) : g(a) { if (--fuse == 0) throw a; printf("+%d ", g); } C(const C &o) : g(o.g + 100) { if (--fuse == 0) throw g; printf("+%d ", g); } ~C() { printf("~%d ", g); } };
#define T(n, ...) for (int i = 1; i <= n; i++) { fuse = i; try { __VA_ARGS__ } catch (int e) { printf("catch %d", e); } printf("\n"); }
 struct E { C d[2]; E() : d{1, 2} {} }; struct F : E { C z; int k; F() try : z(3), k(1) { printf("F "); throw 4; } catch (int e) { printf("h%d ", e); } ~F() { printf("~F "); } }; int run() { T(4, F f;) return 0; }
#undef T
}
int main() {
  try { printf("ex1\n"); ex1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("ex2\n"); ex2::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("ex3\n"); ex3::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("ex4\n"); ex4::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("ex5\n"); ex5::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("ex7\n"); ex7::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("ex9\n"); ex9::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
