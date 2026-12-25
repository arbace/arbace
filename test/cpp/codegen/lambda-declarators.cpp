// cpp-loud-1224: lambdas: default arguments, static and mutable without parameters, `x(e)` and `x{e}`, names a nested lambda captures, `->` inside an introducer, in unevaluated operands
extern "C" int printf(const char *, ...);
#define P(...) printf("%d %d %d %d\n", __VA_ARGS__)
namespace id6 {
struct S { int m; int f() { return (int)sizeof([=] { return this; }) * 100 + (int)sizeof([*this] { return m; }); } }; void run() { int v = 3; long w = 4; P((int)sizeof([=] { return v; }), (int)sizeof([&] { return v + w; }), (int)sizeof([v, w] { }), (int)sizeof([=](auto x) { return w; })); P(S{1}.f(), (int)sizeof(decltype([=] { return v; })), 0, 0); }
}
namespace ie3 {
void run() { int v = 3; long w = 4; auto o = [=] { return sizeof([=] { return v; }); }; auto p = [=] { return w + sizeof([=] { return v; }); }; auto q = [=](auto x) { return sizeof([=] { return v; }); }; decltype([x = v] { return x; }) *n = nullptr; P((int)sizeof o, (int)sizeof p, (int)sizeof q, (int)sizeof *n); P((int)o(), (int)p(), (int)q(1), noexcept([=] { return v; }())); }
}
namespace kc3 {
void run() { auto f = [](int a, int b = 37) static -> int { return a + b; }; auto g = [](int a = 7) static -> int { return a; }; P(f(1), g(), f(1, 2), g(1)); }
}
namespace kd1 {
struct S { int a = 3; int m() { auto f = [this, g = this->a * 2](int x) mutable -> int { g += x; return g; }; auto h = [q = (this->a)](auto x, int y = 5) mutable -> long { return q + x + y; }; int r = f(1); P(r, f(1), (int)h(1), (int)h(1, 2)); return 0; } }; void run() { S().m(); }
}
namespace kd2 {
int a1() { auto g = [] static { return 4; }; int (*q)() = g; return g() * 10 + q() + 100 * __is_same(decltype(&decltype(g)::operator()), int (*)()); } int a2() { auto h = [](auto x) static { return x + 1; }; int (*p)(int) = h; return h(4) * 10 + p(1); } void run() { int k = 3; auto f = [k] mutable { return ++k; }; int a = f(); int b = f(); P(a, b, a1(), a2()); }
}
namespace kd3 {
int gl = 2; static int s = 5; void run() { auto f = [](int a, int b = gl * 3, int c = s) { return a + b + c; }; int r = f(1); gl = 4; P(r, f(1), f(1, 1), f(1, 1, 1)); auto g = [](int a, int b = [](int z = 8) { return z; }()) noexcept -> int { return a * b; }; P(g(2), g(2, 3), noexcept(g(1)), 0); }
}
namespace ke1 {
void run() { int g = 3, h = 4; auto f = [=](auto z) mutable { auto a = [=, &g](int q) { g += q; return g; }; auto b = [h, &g] { return h + g; }; int r = a(z); return r * 100 + b(); }; P(f(1), g, 0, 0); }
}
namespace ke2 {
template <class... A> int k(A... a) { auto f = [=](auto z) { return [a..., z] { return (0 + ... + a) + z; }(); }; auto h = [&](auto z) { return [&a..., z] { return (0 + ... + a) * z; }(); }; return f(1) * 100 + h(2); } void run() { P(k(1, 2), k(), k(3), 0); }
}
namespace ke3 {
void run() { int k = 3; auto f = [x(k + 1), y{k}, &z(k)](int q) { z += q; return x * 10 + y; }; auto g = [x(k)](auto q) { return x + q; }; int r = f(4); P(r, k, g(1), 0); }
}
namespace ke6 {
struct S { int a = 3; int m() { auto f = [x = this->a, y = ',', s = "],[", z = 1 < 2, u = (a > 2, 5)](int q) { return x + y + s[1] + z + u + q; }; auto g = [x = a >= 3, /* ], */ y = 1 << 2](auto q) { return x * 100 + y + q; }; P(f(1), g(1), 0, 0); return 0; } }; void run() { S().m(); }
}
namespace kg3 {
void run() { const int k = 3; auto f = [](int q) static { return q + k; }; auto g = [](auto q) static { return q * k; }; P(f(1), g(2), 0, 0); }
}
int main() { id6::run(); ie3::run(); kc3::run(); kd1::run(); kd2::run(); kd3::run(); ke1::run(); ke2::run(); ke3::run(); ke6::run(); kg3::run(); }
