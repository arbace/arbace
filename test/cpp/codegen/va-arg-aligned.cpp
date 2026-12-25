// cpp-loud-1224: va_arg of classes aligned to 16, 32 and 64 bytes and of __int128 (x86-64 psABI 3.5.7)
#include <stdarg.h>
extern "C" int printf(const char *, ...);
#define P(...) printf("%d %d %d %d\n", __VA_ARGS__)
namespace va1 {
struct alignas(32) A { int x; long y; }; struct alignas(64) B { char c[70]; }; int f(int n, ...) { va_list l; va_start(l, n); int r = 0; for (int i = 0; i < n; i++) { A a = va_arg(l, A); r = r * 10 + a.x + (int)a.y; r += ((unsigned long)&a % 32) != 0; } int k = va_arg(l, int); B b = va_arg(l, B); va_end(l); return r * 100 + k * 10 + b.c[69]; } void run() { A a{1, 2}, b{3, 1}; B c{}; c.c[69] = 5; P(f(2, a, b, 6, c), f(1, b, 2, c), f(0, 7, c), 0); }
}
namespace va2 {
struct alignas(16) A { long x; }; struct alignas(16) F { double d; }; struct alignas(16) G { long a; double b; }; struct V { __int128 v; }; struct alignas(32) E { float f[2]; }; int f(int n, ...) { va_list l; va_start(l, n); int r = 0; for (int i = 0; i < n; i++) { A a = va_arg(l, A); G g = va_arg(l, G); F d = va_arg(l, F); V v = va_arg(l, V); E e = va_arg(l, E); int k = va_arg(l, int); r = r * 3 + a.x + g.a * 2 + (int)g.b * 3 + (int)d.d * 5 + (int)v.v * 7 + (int)e.f[1] * 11 + k; } va_end(l); return r; } void run() { A a{1}; G g{2, 3}; F d{4}; V v{5}; E e{{6, 7}}; P(f(1, a, g, d, v, e, 8), f(3, a, g, d, v, e, 8, a, g, d, v, e, 9, a, g, d, v, e, 10), 0, 0); }
}
int main() { va1::run(); va2::run(); }
