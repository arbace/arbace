// cpp-diff-1223: a lambda written in a macro's argument or body: its captures and mutable read from its tokens
#include <cstdio>
namespace ex6 {
extern "C" int printf(const char *, ...);
static int fuse; struct C { int g; C(int a) : g(a) { if (--fuse == 0) throw a; printf("+%d ", g); } C(const C &o) : g(o.g + 100) { if (--fuse == 0) throw g; printf("+%d ", g); } ~C() { printf("~%d ", g); } };
#define T(n, ...) for (int i = 1; i <= n; i++) { fuse = i; try { __VA_ARGS__ } catch (int e) { printf("catch %d", e); } printf("\n"); }
 static void f(const C &a, const C &b, C c) { printf("f "); } int run() { T(5, C x(1); C y(2); auto l = [x, y, z = C(3)] { return x.g; }; l();) T(3, const C &r = C(5); C q(6);) return 0; }
#undef T
}
namespace lm1 {
extern "C" int printf(const char *, ...);
#define M(x) x
int run() { int a = 1, b = 2; M(auto f = [a] { return a; };) M(auto g = [&] { return a + b; };) printf("%d %d\n", f(), g()); return 0; }
#undef M
}
namespace lm2 {
extern "C" int printf(const char *, ...);
#define M(...) __VA_ARGS__
int run() { int a = 1, b = 2; M(auto f = [a, b] { return a + b; };) M(auto g = [a, c = b + 1] { return a + c; };) printf("%d %d\n", f(), g()); return 0; }
#undef M
}
namespace lm3 {
extern "C" int printf(const char *, ...);
#define L [a, &b, c = a + 1](int x) { b += x; return a + c; }
int run() { int a = 1, b = 2; auto f = L; printf("%d ", f(3)); printf("%d\n", b); return 0; }
#undef L
}
int main() {
  try { printf("ex6\n"); ex6::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("lm1\n"); lm1::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("lm2\n"); lm2::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
  try { printf("lm3\n"); lm3::run(); printf("\n"); } catch (...) { printf("escaped\n"); }
}
