// cpp-loud-1224: explicit object parameters by value, deduced and named, of members, operators and lambdas ([dcl.fct]/6, C++23)
extern "C" int printf(const char *, ...);
#define P(...) printf("%d %d %d %d\n", __VA_ARGS__)
namespace ka4 {
void run() { auto f = [](this auto &&self, int n) -> int { if (n < 1) return 5; return n + self(n - 1); }; P(f(3), 0, 0, 0); }
}
namespace ka5 {
void run() { int k = 2; auto f = [k](this auto self, int n) -> int { if (n < 1) return k; return n + self(n - 1); }; auto g = [&](this const auto &self, int n) -> int { if (n < 1) return k; return n + self(n - 1); }; P(f(3), g(2), 0, 0); }
}
namespace kb1 {
struct S { int v; int a(this S &s, int n) { return s.v + n; } int b(this S s) { s.v++; return s.v; } template <class T> int c(this T &&t) { return t.v + (int)sizeof(T) * 0 + (__is_same(T, S &) ? 100 : __is_same(T, const S &) ? 200 : 300); } int d(this const S &s); int e() { return a(1) + this->b() + c() + d(); } int f(this int k) { return k * 2; } operator int() const { return v + 7; } int operator()(this S s, int n) { return s.v * n; } int operator+(this const S &s, int n) { return s.v - n; } int operator[](this S &s, int i, int j) { return s.v + i * j; } }; int S::d(this const S &s) { return s.v * 2; } struct D : S { int w = 4; }; void run() { S s{3}; const S k{5}; D d{{8}}; P(s.a(1), s.b(), s.c(), k.c()); P(S{1}.c(), k.d(), s.e(), s.f()); P(s(4), k + 2, (s[2, 3]), d.a(1)); P(d.c(), d.b(), s.v, 0); }
}
namespace kb2 {
struct S { int v; int a(this S &s, int n) { return s.v + n; } int o(this S &) { return 1; } int o(this const S &) { return 2; } int o(this S &&) { return 3; } static int st(int x) { return x; } int q(this S s, int x = 6) { return x + s.v; } }; void run() { int (*p)(S &, int) = &S::a; auto q = &S::a; S s{2}; const S c{3}; P(p(s, 1), q(s, 2), s.o(), c.o()); P(S{1}.o(), s.q(), s.q(1), (&s)->a(4)); }
}
namespace kb3 {
struct Add { template <class Self> auto &&get(this Self &&self) { return self.x; } }; struct T : Add { int x = 5; }; template <class D> struct Cr { }; struct Base { int run(this auto &self) { return self.impl() + 1; } }; struct I1 : Base { int impl() { return 10; } }; struct I2 : Base { int impl() { return 20; } }; void run() { T t; t.get() = 9; I1 a; I2 b; P(t.x, a.run(), b.run(), __is_same(decltype(T{}.get()), int &&)); }
}
namespace kb4 {
void run() { int k = 2, m = 3; auto f = [k, &m](this auto &&self, int n) -> int { m++; if (n < 1) return k + m; return self(n - 1) + [&] { return k * n; }(); }; int r = f(2); P(r, m, 0, 0);  auto h = [z = 4](this auto &self, int d) -> int { z += d; return z; }; int a = h(1); int b = h(2); P(a, b, 0, 0); }
}
namespace kb6 {
template <class T> struct V { T t; T get(this V v) { return v.t; } template <class U> U cv(this const V &v, U u) { return u + v.t; } }; void run() { V<int> v{4}; P(v.get(), (int)v.cv(2L), sizeof(v.cv(2L)) == 8, 0); auto fib = [](this auto self, int n) -> int { return n < 2 ? n : self(n - 1) + self(n - 2); }; P(fib(10), fib(5), 0, 0); }
}
namespace kb8 {
template <class... F> struct ov : F... { using F::operator()...; }; template <class... F> ov(F...) -> ov<F...>; void run() { int k = 5; ov w{[k](this auto &&s, int x) { return x + k; }, [](const char *s) { return (int)s[0]; }}; P(w(1), w("a"), 0, 0); }
}
int main() { ka4::run(); ka5::run(); kb1::run(); kb2::run(); kb3::run(); kb4::run(); kb6::run(); kb8::run(); }
